TortoiseProc.exe /closeonend:4 /command:update /path:".*server_origin/config*server_cross/config"

xcopy /y .\debug\*.exe .\server_origin\debug
xcopy /y .\debug\*.exe .\server_cross\debug

pause