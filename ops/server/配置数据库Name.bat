@echo off
setlocal enabledelayedexpansion
Rem ========== 配置config\serverconfig\commonconfig.xml的数据库名 ======
xcopy /y  ".\server_config\origin\config\commonconfig.xml" ".\server_origin\config\serverconfig"
xcopy /y  ".\server_config\cross\config\commonconfig.xml" ".\server_cross\config\serverconfig"

set /p param1=enter origin server name:
set /p param2=enter cross server name:
set /p param3=enter server port:
echo your enter origin server is: %param1%
echo your enter cross server is: %param2%
echo your enter server port is: %param3%

set file=.\server_origin\config\serverconfig\commonconfig.xml
set replaced=ug05_cn
set replaced_line=181

for /f "delims=" %%i in ('type "%file%"') do (
    set str=%%i
    set "str=!str:%replaced%=%param1%!"
    if "!lines!"=="%replaced_line%" (echo ^<Port^>%param1%^</Port^> >> tmp.xml) else (echo !str!>>tmp.xml)
)
move tmp.xml "%file%"

set file=.\server_cross\config\serverconfig\commonconfig.xml
set replaced=ug05_cn_cross

for /f "delims=" %%i in ('type "%file%"') do (
    set str=%%i
    set "str=!str:%replaced%=%param2%!"
    echo !str!>> tmp.xml
)
move tmp.xml "%file%"

pause
