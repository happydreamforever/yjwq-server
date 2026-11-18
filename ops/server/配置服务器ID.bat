@echo off
setlocal enabledelayedexpansion
Rem ========== 配置config\local.xml的服务器id ======
set /p param1=enter server id:
echo your enter server id is: %param1%

set file=.\server_origin\config\local.xml
set replaced_line=8

set lines=1
for /f "delims=" %%i in ('type "%file%"') do (
    set str=%%i
    if "!lines!"=="%replaced_line%" (echo ^<server_id^>%param1%^</server_id^> >> config_tmp.xml) else (echo !str!>>config_tmp.xml)
    set /A lines=!lines!+1
)
move config_tmp.xml "%file%"

pause
