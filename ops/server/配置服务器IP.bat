@echo off
setlocal enabledelayedexpansion
Rem ========== 配置debug\commonconfig.xml的IP地址 ======
set /p param1=enter server ip:
echo your enter server ip is: %param1%

set file1=.\server_origin\debug\commonconfig.xml
set file2=.\server_cross\debug\commonconfig.xml
set replaced_line=42

set lines=1
for /f "delims=" %%i in ('type "%file1%"') do (
    set str=%%i
    if "!lines!"=="%replaced_line%" (echo ^<LocalIP^>%param1%^</LocalIP^> >> config_tmp.xml) else (echo !str!>>config_tmp.xml)
    set /A lines=!lines!+1
)
move config_tmp.xml "%file1%"

set lines=1
for /f "delims=" %%i in ('type "%file2%"') do (
    set str=%%i
    if "!lines!"=="%replaced_line%" (echo ^<LocalIP^>%param1%^</LocalIP^> >> config_tmp.xml) else (echo !str!>>config_tmp.xml)
    set /A lines=!lines!+1
)
move config_tmp.xml "%file2%"

pause
