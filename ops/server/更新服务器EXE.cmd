TortoiseProc.exe /closeonend:4 /command:update /path:".*debug"

xcopy /y .\debug\*.exe .\server_origin\debug
xcopy /y .\debug\*.exe .\server_cross\debug

pause