#!/bin/sh
# Start the game: serve pc_port/build-wasm on a local port and open it in the
# default browser. Usage: pc_port/run.sh [port] [-- game arguments]
#   pc_port/run.sh
#   pc_port/run.sh 8766 -- -warp s01a
# Build first (see README) and put your own disc image at
# pc_port/build-wasm/disc/mgs1.bin (and, optionally, disc 2 as mgs2.bin).
set -e
dir=$(cd "$(dirname "$0")" && pwd)/build-wasm
port=8766
case "$1" in ''|--) ;; *) port=$1; shift ;; esac
[ "$1" = "--" ] && shift
args=$(printf '%s' "$*" | sed 's/ /%20/g')

[ -f "$dir/mgs.html" ] || { echo "not built yet: $dir/mgs.html is missing (see README)" >&2; exit 1; }
[ -e "$dir/disc/mgs1.bin" ] || echo "note: $dir/disc/mgs1.bin not found — the browser will prompt you to pick your disc image."

url="http://127.0.0.1:$port/mgs.html"
[ -n "$args" ] && url="$url?args=$args"

python3 -c '
import functools, http.server, sys
class H(http.server.SimpleHTTPRequestHandler):
    def end_headers(self):
        self.send_header("Cache-Control", "no-store, must-revalidate")
        super().end_headers()
    def log_message(self, *a): pass
http.server.ThreadingHTTPServer(("127.0.0.1", int(sys.argv[1])), functools.partial(H, directory=sys.argv[2])).serve_forever()
' "$port" "$dir" &
server=$!
trap 'kill $server 2>/dev/null' EXIT INT TERM
sleep 1
kill -0 $server 2>/dev/null || { echo "could not start a server on port $port (in use?)" >&2; exit 1; }

echo "Metal Gear Solid PC port: $url"
echo "Keys: arrows move, Enter Start, Space Select, V Circle, C Cross, X Square, Z Triangle, A/D L1/R1."
echo "Press Ctrl-C here to stop."
if command -v open >/dev/null 2>&1; then open "$url"
elif command -v xdg-open >/dev/null 2>&1; then xdg-open "$url"
else echo "open that address in a browser"; fi
wait $server
