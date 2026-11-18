title "UG05" 
@echo off

cd server_origin/debug

set cur_path=%cd%
cd ..\..\

TortoiseProc.exe /closeonend:2 /command:update /path:%cd%

cd %cur_path%

rd /S /Q status\

start /B EXEdataaccess_debug.exe
:WaitDAStart
TIMEOUT /T 1 > NULL
if not exist "status\db.start" GOTO:WaitDAStart
echo.
echo dataaccess
echo.
TIMEOUT /T 1 > NULL

start /B EXEloginserver_debug.exe
:WaitLGStart
TIMEOUT /T 1 > NULL
if not exist "status\login.start" GOTO:WaitLGStart
echo.
echo loginserver启动完毕
echo.
TIMEOUT /T 1 > NULL

start /B EXEgateway_debug.exe serverconfig.xml 1
:WaitGWStart
TIMEOUT /T 1 > NULL
if not exist "status\gate.start" GOTO:WaitGWStart
echo.
echo gateway启动完毕
echo.
TIMEOUT /T 1 > NULL

start /B EXEgameworld_debug.exe serverconfig.xml 1 0
:WaitGSStart
TIMEOUT /T 1 > NULL
if not exist "status\game.start" GOTO:WaitGSStart
echo.
echo gameworld启动完毕
echo.
TIMEOUT /T 1 > NULL
 