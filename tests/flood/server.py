"""A bad language server: answers nothing in time, and floods the client with 200 problems over and over."""
import json, sys, threading, time
def send(d):
    b = json.dumps(d).encode(); sys.stdout.buffer.write(b"Content-Length: %d\r\n\r\n" % len(b) + b); sys.stdout.buffer.flush()
def read():
    n = 0
    while (l := sys.stdin.buffer.readline().strip()): n = int(l.split(b":")[1]) if l.lower().startswith(b"content-length") else n
    return json.loads(sys.stdin.buffer.read(n)) if n else None
def flood(uri):
    i = 0
    while True:
        i += 1
        send({"jsonrpc": "2.0", "method": "textDocument/publishDiagnostics", "params": {"uri": uri, "diagnostics": [{"range": {"start": {"line": (k * 7 + i) % 1000, "character": 0}, "end": {"line": (k * 7 + i) % 1000, "character": 9}}, "severity": 1 + k % 4, "message": f"problem {i}.{k} " + "x" * 60} for k in range(200)]}})
while (m := read()):
    if m.get("method") == "initialize": time.sleep(0.3); send({"jsonrpc": "2.0", "id": m["id"], "result": {"capabilities": {"textDocumentSync": 2, "completionProvider": {}, "hoverProvider": True}}})
    if m.get("method") == "textDocument/didOpen": threading.Thread(target=flood, args=(m["params"]["textDocument"]["uri"],), daemon=True).start()
