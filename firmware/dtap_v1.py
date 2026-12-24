# dtap_v1.py - KEY0 double-tap exit, timed properly: a
# single tap must NOT exit troubleshooting; a double-tap
# (down edges ~250 ms apart) must. Raw sends, minimal gaps.
import socket, time

IP = '192.168.100.245'
LOG = open(r'C:\dev\ptz-deck-touch\dtap-v1.log', 'w', encoding='utf-8')
s = socket.create_connection((IP, 2323), timeout=10)
s.settimeout(0.3)
rxbuf = bytearray()

def drain(seconds, tag):
    end = time.time() + seconds
    while time.time() < end:
        try:
            d = s.recv(65536)
            if d:
                rxbuf.extend(d)
        except socket.timeout:
            pass
        while b'\n' in rxbuf:
            idx = rxbuf.index(b'\n')
            line = bytes(rxbuf[:idx])
            del rxbuf[:idx + 1]
            LOG.write(line.decode(errors='replace') + '\n')
            LOG.flush()
    LOG.write('--- end drain %s ---\n' % tag)
    LOG.flush()

def send(c):
    LOG.write('\n>>> %s\n' % c)
    LOG.flush()
    s.sendall((c + '\r\n').encode())

send('relay')
drain(2, 'enter-relay')
# Single tap: down, up, then ask.
send('inject scr-key0 down')
time.sleep(0.15)
send('inject scr-key0 up')
drain(1.2, 'single-tap')
send('mode')
drain(1.5, 'mode-single')
# Double tap: down edges ~300 ms apart.
send('inject scr-key0 down')
time.sleep(0.15)
send('inject scr-key0 up')
time.sleep(0.15)
send('inject scr-key0 down')
time.sleep(0.15)
send('inject scr-key0 up')
drain(1.5, 'double-tap')
send('mode')
drain(1.5, 'mode-double')
s.close()
LOG.close()
open(r'C:\dev\ptz-deck-touch\dtap_v1.done', 'w').write('done')
print('dtap_v1 done')
