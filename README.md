# yjwq-server — 御剑问情/一剑问情 (ug14) C++ MMO Server

Private reconstruction repository: the full leaked Linux server source of the
YJWQ xianxia MMO family (internal codename **ug05**, this tree the **ug14** build;
Nirvana framework, company "YouYan"; publicly published as 《一剑问情》 by YiWan/益玩,
dev Wuhu KuaiYou, launched Dec 2017). Provenance: RaGEZONE thread 1179676 leak.

## Layout

```
src/                 CMake root — patched for modern gcc (see SERVER_BUILD_NOTES.md)
├── gameworld/       main game logic (~2.2k files, 374MB EXE when built)
├── loginserver/ gateway/ dataaccess/ crossserver/ servercommon/
├── config/          29k XML game-data tables (xls→xml pipeline output)
├── scripts/         server-side lua
├── CMakeLists.txt   5 EXE targets; PrecompiledHeader.cmake (PCH include fix applied)
include/             engine module headers (inetworkmodule.h, iconfigmodule.h, …)
3rdpart/             mysqlconnector v64_linux (libmysql client), fastdb, lua
engine_lib_release/  prebuilt 2014 gcc-4 engine libs (libconfig/log/network/rmi.so
engine_lib_debug/    + libgameserver/common/utility/basicnetwork.a) + SONAME symlinks
lib/                 Windows import libs (.lib) for MSVC builds
sql_change/ tabledefcreateor/ scripts (inside src/), ug11 merge note
runtime/             ready-to-run layout: start.sh / stop.sh / serverconfig.xml
ops/                 使用说明.docx setup guide, ug11_cn.sql + sql_change.sql schemas,
                     server .bat/.cmd ops scripts (installers excluded)
tools/               (kept in leak tree; workbench PHP admin + xls2xml pipeline)
```

## Build (Linux)

```
cd src && mkdir -p linuxproject && cd linuxproject
cmake -DCMAKE_BUILD_TYPE=Release .. && make -j6
# produces src/<target>/EXE<target>_release
```

Requires the `engine_lib_release` dir one level above `src/` (already here) with
SONAME symlinks (committed). Three patches vs. the leak, documented in
`SERVER_BUILD_NOTES.md`: PCH response-file fix, `-D_GLIBCXX_USE_CXX11_ABI=0`
(2014 gcc-4 engine libs predate the dual ABI), `-no-pie` (non-PIC archives vs
Ubuntu PIE default). Build with gcc-13/cmake-3.28 verified 2026-11-17.

## Run

See `runtime/start.sh` (dataaccess → loginserver → gateway → gameworld; crossserver
optional) and `ops/使用说明.docx` for the MySQL side: databases `ug05_cn` +
`ug05_cn_cross`, user `server`@`127.0.0.1`, schema `ops/ug11_cn.sql`.

## Client

Matching Unity client: private repo `happydreamforever/yjwq-unity2017`.
