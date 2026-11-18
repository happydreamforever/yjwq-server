# YJWQ (ug14) — Linux Server Build Notes (verified working 2026-11-17)

From-source build of all 5 server EXEs on Ubuntu 24.04, gcc 13.3, cmake 3.28.

## Layout assembled

```
yjwq/
├── client/                     ← original archives
├── server/                     ← original archives
├── extracted/                  ← full extractions (one dir per archive)
│   ├── server_src/server/
│   │   ├── engine_lib_release  → symlink into server_build/ug14_cn/workspace/engine_lib_release
│   │   ├── engine_lib_debug    → symlink (same)
│   │   └── server/server/
│   │       ├── src/            ← CMake root (CMakeLists.txt, cbuild.sh, config/, gameworld/…)
│   │       ├── include/        ← engine headers
│   │       └── 3rdpart/mysqlconnector/v64_linux/lib/
│   └── server_build/ug14_cn/   ← deploy tree (nginx/php htdocs, workspace/{server,config,…})
└── runtime/                    ← ready-to-run layout (symlinks to built EXEs + libs + config)
    ├── start.sh / stop.sh
    ├── lib/{engine,mysql}      ← engine_lib_release + mysqlconnector (with SONAME symlinks)
    ├── config → extracted server_build workspace/config (29k XMLs)
    └── server/{EXE*_release, serverconfig.xml}
```

## Build steps

```bash
cd extracted/server_src/server/server/src
mkdir -p linuxproject && cd linuxproject
cmake -DCMAKE_BUILD_TYPE=Release ..
make -j6            # produces src/<target>/EXE<target>_release
```

Targets: `EXEgameworld_release` (~374 MB, -O0 -g), `EXEdataaccess_release`,
`EXEcrossserver_release`, `EXEloginserver_release`, `EXEgateway_release`.

## Patches applied vs. leak as-shipped

1. **`PrecompiledHeader.cmake`** (line ~179): the leaker's patched C++ PCH command used
   `$(CXX_DEFINES) $(CXX_FLAGS)` which expand to *nothing* for a custom command under the
   Makefile generator → PCH compiled with no `-I` paths → `common/platform/file64.h not found`.
   Changed to use the generated `@compile_flags.rsp` (`${_compiler_FLAGS}`), same as the
   C-header command.
2. **`CMakeLists.txt`** non-MSVC flags: added `-D_GLIBCXX_USE_CXX11_ABI=0` — engine
   `lib{config,log,network,rmi}.so` + `lib{gameserver,common,utility,basicnetwork}.a` are
   gcc-4-era (2014) static/shared libs built before the dual ABI; without this you get
   undefined `std::__cxx11::` symbols.
3. **`CMakeLists.txt`**: added `-no-pie` to `CMAKE_EXE_LINKER_FLAGS` — engine archives are
   non-PIC; Ubuntu gcc links PIE by default → `relocation R_X86_64_32 … can not be used when
   making a PIE object`.
4. **Runtime SONAME symlinks** (lost because the archive was built on Windows, which has no
   symlinks): `libconfig.so.0`, `liblog.so.0`, `libnetwork.so.0`, `librmi.so.0` → the `.so`
   files in `engine_lib_release`; `libmysql.so.16` → `libmysql.so` in the mysqlconnector dir.

Note: `LINK_DIRECTORIES` in CMakeLists only points at `engine_lib_debug`, so both release and
debug builds link the debug engine libs (their bug, kept). Runtime here uses the release `.so`s
via `LD_LIBRARY_PATH` — verified compatible.

## Smoke test

`EXEloginserver_release` boots: RMI Start → `ServerConfigPool::Init Success` →
`LocalConfig::Init Success` → `Connect Accounter DBLayer[127.0.0.1:21001] Fail!` (expected:
no DB running) → calls `pause` (Windows-ism, harmless). No ABI/linkage crashes.

## To actually run

- MariaDB/MySQL on 127.0.0.1, DBs `ug05_cn` + `ug05_cn_cross`, user `server`@`127.0.0.1`
  (per `doc/server/使用说明.docx`), schema from `doc/server/ug11_cn.sql` (+`sql_change.sql`).
- `runtime/start.sh` then `runtime/stop.sh`. Ports in `runtime/server/serverconfig.xml`
  (GameServer 11404 etc.); client server-list comes from the login/gateway chain configured
  there; hidden cross-server (11319) is optional (`hidden_server/` in the build archive).
- Alternative: `extracted/server_build/ug14_cn/workspace/publish_release/` ships the studio's
  own prebuilt Linux binaries + ops scripts (start/stop/status/monitor) — reference or fallback.
