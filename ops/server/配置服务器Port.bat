@echo off
setlocal enabledelayedexpansion
Rem ========== 配置config\serverconfig\commonconfig.xml的用户端口 ======
set /p param1=enter server port:
echo your enter server port is: %param1%

set file=.\server_origin\config\serverconfig\commonconfig.xml
set replaced_line=181

set lines=1
for /f "delims=" %%i in ('type "%file%"') do (
    set str=%%i
    if "!lines!"=="%replaced_line%" (echo ^<Port^>%param1%^</Port^> >> config_tmp.xml) else (echo !str!>>config_tmp.xml)
    set /A lines=!lines!+1
)
move config_tmp.xml "%file%"

pause
