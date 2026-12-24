# drive_v1.py - PTZ Deck Touch v1.0.0 console verification.
# Same skeleton as drive_s6.py: serial capture on COM7 in a
# thread, one TCP console session in the main thread. The
# assertions live in the greps run afterwards, not here.
import serial, socket, threading, time

BASE = r'C:\dev\ptz-deck-touch'
ser_log = open(BASE + r'\serial-v1-boot.log', 'w', encoding='utf-8', errors='replace')
tcp_log = open(BASE + r'\tcp-v1.log', 'w', encoding='utf-8', errors='replace')
stop = threading.Event()

ser = serial.Serial('COM7', 115200, timeout=0.25)

def serial_reader():
    buf = b''
    while not stop.is_set():
        data = ser.read(4096)
        if data:
            buf += data
            while b'\n' in buf:
                line, buf = buf.split(b'\n', 1)
                ser_log.write(line.decode(errors='replace') + '\n')
                ser_log.flush()
    if buf:
        ser_log.write(buf.decode(errors='replace'))
        ser_log.flush()

rt = threading.Thread(target=serial_reader, daemon=True)
rt.start()

# Clean full boot in the serial log.
time.sleep(4)
ser.write(b'reboot\r\n')
time.sleep(22)

s = socket.create_connection(('192.168.100.245', 2323), timeout=10)
s.settimeout(0.4)
rxbuf = bytearray()

def drain(seconds, tag):
    end = time.time() + seconds
    while time.time() < end:
        try:
            data = s.recv(65536)
            if data:
                rxbuf.extend(data)
        except socket.timeout:
            pass
        except Exception:
            break
        while b'\n' in rxbuf:
            idx = rxbuf.index(b'\n')
            line = bytes(rxbuf[:idx])
            del rxbuf[:idx + 1]
            tcp_log.write(line.decode(errors='replace') + '\n')
            tcp_log.flush()
    tcp_log.write('--- end drain %s ---\n' % tag)
    tcp_log.flush()

def cmd(c, wait, tag):
    tcp_log.write('\n>>> %s\n' % c)
    tcp_log.flush()
    s.sendall((c + '\r\n').encode())
    drain(wait, tag)

drain(3, 'banner')
cmd('mode', 2, 'mode-boot')
cmd('assign', 2, 'assign-list')
# EVT v1 regression: hello + stick-at-rest exactly as stage 6.
cmd('link on', 3, 'link-on')
# v2: assign dpad-up, inject edges, expect v=2 action lines.
cmd('assign dpad-up preset-recall-1', 1.5, 'assign-dpad')
cmd('inject dpad-up down', 1.2, 'inject-v2-down')
cmd('inject dpad-up up', 1.2, 'inject-v2-up')
# v1 again once unassigned.
cmd('assign dpad-up none', 1.5, 'unassign-dpad')
cmd('inject dpad-up down', 1.2, 'inject-v1-down')
cmd('inject dpad-up up', 1.2, 'inject-v1-up')
cmd('link off', 2, 'link-off')
# Troubleshooting mode by console command.
cmd('relay', 2, 'enter-relay')
cmd('mode', 1.5, 'mode-relay')
# Stage-4 controller regression in troubleshooting mode.
cmd('ctl off', 2, 'ctl-off')
cmd('ctl on', 12, 'ctl-on')
# KEY0 double-tap exit, exercised through inject (the physical
# double-tap is Vaughn's bench step).
cmd('inject scr-key0 down', 0.4, 'k0-1-down')
cmd('inject scr-key0 up', 0.4, 'k0-1-up')
cmd('inject scr-key0 down', 0.4, 'k0-2-down')
cmd('inject scr-key0 up', 1.2, 'k0-2-up')
cmd('mode', 1.5, 'mode-after-dtap')
# Settings commands + restore to defaults.
cmd('bright 80', 1.2, 'bright-80')
cmd('bright 100', 1.2, 'bright-100')
cmd('dz 90', 1.2, 'dz-90')
cmd('dz 60', 1.2, 'dz-60')
cmd('status', 3, 'status-final')
try:
    s.close()
except Exception:
    pass
tcp_log.write('\n--- tcp session closed ---\n')
tcp_log.flush()

time.sleep(6)
stop.set()
time.sleep(0.6)
ser.close()
ser_log.close()
tcp_log.close()
open(BASE + r'\drive_v1.done', 'w').write('done')
print('drive_v1 done')
