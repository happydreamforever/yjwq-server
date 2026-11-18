cd server_origin/debug
start /b EXEdataaccess_debug.exe commonconfig.xml 1 10
@ping 127.0.0.1 -t -n 3
start /b EXEloginserver_debug.exe
start /b EXEgateway_debug.exe commonconfig.xml 1
start /b EXEgameworld_debug.exe commonconfig.xml 1 0 


cd ../../server_cross\debug
start /b EXEdataaccess_debug.exe commonconfig.xml 1 10
@ping 127.0.0.1 -t -n 3
start /b EXEloginserver_debug.exe
start /b EXEgateway_debug.exe commonconfig.xml 1
start /b EXEgameworld_debug.exe commonconfig.xml 1 0 
start EXEcrossserver_debug.exe

