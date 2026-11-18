#!/bin/bash
# YJWQ (ug14) local server launcher — release binaries built from source
# Layout: runtime/server/ (EXEs, cwd for ../config resolution), runtime/config → src/config
# Usage: ./start.sh [serverconfig.xml]
# Requires: MariaDB/MySQL on 127.0.0.1 per ops/使用说明.docx
#           (DBs ug05_cn + ug05_cn_cross, MySQL user 'server'@'127.0.0.1')
set -u
BASE="$(cd "$(dirname "$0")" && pwd)"
EXEDIR="$BASE/server"
export LD_LIBRARY_PATH="$BASE/lib/engine:$BASE/lib/mysql"
CONF="${1:-$BASE/serverconfig.xml}"

check_ready() {  # wait until the process writes its status file
	local want=$1
	for _ in $(seq 1 60); do
		[ -f "$BASE/status/$want" ] && return 0
		sleep 1
	done
	echo "TIMEOUT waiting for $want" >&2
	return 1
}

mkdir -p "$BASE"/status "$BASE"/pid "$BASE"/runlog "$BASE"/errlog
rm -f "$BASE"/status/*.start "$BASE"/pidbackup/*.pid 2>/dev/null

nohup sh -c "cd '$EXEDIR' && exec ./EXEdataaccess_release '$CONF' 1 60" >>"$BASE/runlog/dataaccess_runlog" 2>>"$BASE/errlog" &
check_ready db.start && echo $! > "$BASE/pid/dataaccess.pid" && echo "dataaccess started"

nohup sh -c "cd '$EXEDIR' && exec ./EXEloginserver_release 1" >>"$BASE/runlog/loginserver_runlog" 2>>"$BASE/errlog" &
check_ready login.start && echo $! > "$BASE/pid/loginserver.pid" && echo "loginserver started"

nohup sh -c "cd '$EXEDIR' && exec ./EXEgateway_release '$CONF' 1 1" >>"$BASE/runlog/gateway1_runlog" 2>>"$BASE/errlog" &
check_ready gate.start && echo $! > "$BASE/pid/gateway.pid" && echo "gateway started"

nohup sh -c "cd '$EXEDIR' && exec ./EXEgameworld_release '$CONF' 1 0" >>"$BASE/runlog/gameworld1_runlog" 2>>"$BASE/errlog" &
check_ready game.start && echo $! > "$BASE/pid/gameworld.pid" && echo "gameworld started"

# cross-server (needs hidden_server / ug05_cn_cross DB; enable when configured)
# nohup sh -c "cd '$EXEDIR' && exec ./EXEcrossserver_release" >>"$BASE/runlog/cross_runlog" 2>>"$BASE/errlog" &

echo "done. tail -f $BASE/runlog/*.runlog $BASE/errlog to watch"
