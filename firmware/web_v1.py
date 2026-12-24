# web_v1.py - PTZ Deck Touch v1.0.0 web UI verification from
# the bench PC (on-LAN): real HTTP GET/POST, a TCP console
# cross-check, a reboot, and an NVS persistence read-back.
# Restores factory state at the end (all unassigned, dz 60,
# bright 100, camera 1, link off).
import socket, time, urllib.request, urllib.parse

IP = '192.168.100.245'
LOG = open(r'C:\dev\ptz-deck-touch\web-v1.log', 'w', encoding='utf-8')

def log(*a):
    print(*a)
    LOG.write(' '.join(str(x) for x in a) + '\n')
    LOG.flush()

def http(method, path, fields=None):
    data = None
    if fields is not None:
        data = urllib.parse.urlencode(fields).encode()
    req = urllib.request.Request('http://%s%s' % (IP, path),
                                 data=data, method=method)
    with urllib.request.urlopen(req, timeout=10) as r:
        return r.status, r.read().decode(errors='replace')

def tcp_cmd(c, wait=2.0):
    s = socket.create_connection((IP, 2323), timeout=10)
    s.settimeout(0.4)
    s.sendall((c + '\r\n').encode())
    out = bytearray()
    end = time.time() + wait
    while time.time() < end:
        try:
            d = s.recv(65536)
            if d:
                out.extend(d)
        except socket.timeout:
            pass
    s.close()
    return out.decode(errors='replace')

fails = []
def check(name, ok, evidence=''):
    log(('PASS ' if ok else 'FAIL ') + name + (' | ' + str(evidence) if evidence else ''))
    if not ok:
        fails.append(name)

st, root = http('GET', '/')
check('GET / 200', st == 200, 'status %d' % st)
check('GET / shows TOUCH mode', 'TOUCH' in root)
check('GET / shows a camera label', 'Camera ' in root)

st, buttons = http('GET', '/buttons')
check('GET /buttons 200', st == 200, 'status %d' % st)
check('buttons lists deck-1a', "name='deck-1a'" in buttons)
check('buttons lists scr-key0', "name='scr-key0'" in buttons)
check('buttons offers preset-recall-1', "value='preset-recall-1'" in buttons)
check('buttons offers link-toggle', "value='link-toggle'" in buttons)

st, resp = http('POST', '/buttons', {'deck-2a': 'zoom-in'})
check('POST /buttons saved', st == 200 and 'Saved' in resp)
st, buttons = http('GET', '/buttons')
i = buttons.find("name='deck-2a'")
seg = buttons[i:i + 4000] if i >= 0 else ''
check('deck-2a now zoom-in selected',
      "value='zoom-in' selected" in seg)

st, resp = http('POST', '/settings',
                {'orient': 'touch', 'link': 'off', 'bright': '90',
                 'dz': '123', 'cam': '2'})
check('POST /settings saved', st == 200 and 'Saved' in resp)
mode = tcp_cmd('mode')
check('console mode shows dz 123 + camera 2',
      'dead zone 123' in mode and 'camera 2' in mode,
      [l for l in mode.splitlines() if '[touch] mode' in l][:1])

log('rebooting for the NVS persistence check...')
tcp_cmd('reboot', 1.0)
time.sleep(25)
st, buttons = http('GET', '/buttons')
i = buttons.find("name='deck-2a'")
seg = buttons[i:i + 4000] if i >= 0 else ''
check('after reboot deck-2a still zoom-in (NVS)',
      "value='zoom-in' selected" in seg)
st, root = http('GET', '/')
check('after reboot root shows dz 123 + Camera 2',
      '123' in root and 'Camera 2' in root)

# Restore factory state.
http('POST', '/buttons', {'deck-2a': 'none'})
http('POST', '/settings',
     {'orient': 'touch', 'link': 'off', 'bright': '100',
      'dz': '60', 'cam': '1'})
mode = tcp_cmd('mode')
check('restored: dz 60, camera 1',
      'dead zone 60' in mode and 'camera 1' in mode,
      [l for l in mode.splitlines() if '[touch] mode' in l][:1])

log('FAILS: %s' % (fails if fails else 'none'))
LOG.close()
open(r'C:\dev\ptz-deck-touch\web_v1.done', 'w').write('done')
print('web_v1 done, fails:', fails)
