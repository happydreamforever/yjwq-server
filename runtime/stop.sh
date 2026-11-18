#!/bin/bash
# Stop all YJWQ server processes gracefully (per 使用说明: shut down before killing
# so data flushes to MySQL)
cd "$(dirname "$0")"
for f in pid/*.pid; do
	[ -f "$f" ] || continue
	p=$(cat "$f")
	name=$(basename "$f" .pid)
	if kill -0 "$p" 2>/dev/null; then
		echo "stopping $name ($p)"
		kill -TERM "$p"
	else
		echo "$name ($p) not running"
	fi
done
sleep 5
for f in pid/*.pid; do
	[ -f "$f" ] || continue
	p=$(cat "$f")
	kill -0 "$p" 2>/dev/null && { echo "force-killing $p"; kill -9 "$p"; }
done
rm -f pid/*.pid status/*.start 2>/dev/null
echo "all stopped"
