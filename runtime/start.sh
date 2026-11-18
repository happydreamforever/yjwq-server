#!/bin/bash
# YJWQ (ug14) local server launcher - release binaries built from source 2026-11-17
# Usage: ./start.sh [serverconfig.xml]
# Requires: MariaDB/MySQL running locally per doc/server/使用说明.docx
#           (DBs ug05_cn + ug05_cn_cross, MySQL user 'server'@'127.0.0.1')
set -u
cd "$(dirname "$0")"

CONF="${1:-server/serverconfig.xml}"
export LD_LIBRARY_PATH="$(realpath lib/engine):$(realpath lib/mysql)"

check_ready() {  # wait until the process writes its status file
	local want=$1
	for _ in $(seq 1 60); do
		[ -f "status/$want" ] && return 0
		sleep 1
	done
	echo "TIMEOUT waiting for $want" >&2
	return 1
}

mkdir -p status pid runlog errlog
rm -f status/*.start pidbackup/*.pid 2>/dev/null

nohup ./server/EXEdataaccess_release "$CONF" 1 60 >>runlog/dataaccess_runlog 2>>errlog &
check_ready db.start && echo $! > pid/dataaccess.pid && echo "dataaccess started"

nohup ./server/EXEloginserver_release 1 >>runlog/loginserver_runlog 2>>errlog &
check_ready login.start && echo $! > pid/loginserver.pid && echo "loginserver started"

nohup ./server/EXEgateway_release "$CONF" 1 1 >>runlog/gateway1_runlog 2>>errlog &
check_ready gate.start && echo $! > pid/gateway.pid && echo "gateway started"

nohup ./server/EXEgameworld_release "$CONF" 1 0 >>runlog/gameworld1_runlog 2>>errlog &
check_ready game.start && echo $! > pid/gameworld.pid && echo "gameworld started"

# cross-server (needs hidden_server / ug05_cn_cross DB; enable when configured)
# nohup ./server/EXEcrossserver_release >>runlog/cross_runlog 2>>errlog &
# check_ready cross.start && echo $! > pid/cross.pid && echo "crossserver started"

echo "done. tail -f runlog/*.runlog errlog to watch"
