@echo off
setlocal enabledelayedexpansion

Rem /*========check out logical config files=========*/
if not exist "./server_origin/config" TortoiseProc.exe /command:checkout /path:"./server_origin/config" /url:"svn://svn6.devel.youyantech.com:3694/ug14_cn/server/server/src/config" /closeonend:2
if not exist "./server_cross/config" TortoiseProc.exe /command:checkout /path:"./server_cross/config" /url:"svn://svn6.devel.youyantech.com:3694/ug14_cn/server/server/src/config" /closeonend:2

Rem /*=======copy EXE and server config files=========*/
Rem /*TortoiseProc.exe /closeonend:4 /command:update /path:"."*/
if not exist "./server_origin/debug" md "./server_origin/debug"
xcopy /y /e /h "./debug" "./server_origin/debug"
if not exist "./server_cross/debug" md "./server_cross/debug"
xcopy /y /e /h "./debug" "./server_cross/debug"

xcopy /y  ".\server_config\origin\debug\commonconfig.xml" ".\server_origin\debug\"
xcopy /y  ".\server_config\origin\config\cross.xml" ".\server_origin\config\"
xcopy /y  ".\server_config\origin\config\local.xml" ".\server_origin\config\"
xcopy /y  ".\server_config\origin\config\commonconfig.xml" ".\server_origin\config\serverconfig"

xcopy /y  ".\server_config\cross\debug\commonconfig.xml" ".\server_cross\debug\"
xcopy /y  ".\server_config\cross\config\cross.xml" ".\server_cross\config\"
xcopy /y  ".\server_config\cross\config\local.xml" ".\server_cross\config\"
xcopy /y  ".\server_config\cross\config\commonconfig.xml" ".\server_cross\config\serverconfig"

Rem /*=========set file path==========*/
set origin_serverconfig_common=.\server_origin\config\serverconfig\commonconfig.xml
set origin_common=.\server_origin\debug\commonconfig.xml
set origin_local=.\server_origin\config\local.xml

set cross_serverconfig_common=.\server_cross\config\serverconfig\commonconfig.xml
set cross_common=.\server_cross\debug\commonconfig.xml

Rem /*=========get enter server config==========*/
set /p origin_server_name=enter origin server db name:
set /p cross_server_name=enter cross server db name:
set /p server_ip=enter server ip:
set /p server_id=enter server id:
set /p server_port=enter server port:
echo origin_server_name is: %origin_server_name%,cross_server_name is: %cross_server_name%
echo server_ip is: %server_ip%,server id is: %server_id%,server port is: %server_port%

Rem /*=========set replace param==========*/
set replaced_origin_name=ug01_cn
set replaced_cross_name=ug01_cn_cross
set replaced_port_line=182
set replaced_ip_line=42
set replaced_id_line=8

Rem /*=========replace server name and server port==========*/
set origin_serverconfig_common_lines=1
for /f "delims=" %%i in ('type "%origin_serverconfig_common%"') do (
    set str=%%i
    set "str=!str:%replaced_origin_name%=%origin_server_name%!"
    if "!origin_serverconfig_common_lines!"=="%replaced_port_line%" (echo ^<Port^>%server_port%^</Port^> >> tmp.xml) else (echo !str!>>tmp.xml)
    set /A origin_serverconfig_common_lines=!origin_serverconfig_common_lines!+1
)
move tmp.xml "%origin_serverconfig_common%"

for /f "delims=" %%i in ('type "%cross_serverconfig_common%"') do (
    set str=%%i
    set "str=!str:%replaced_cross_name%=%cross_server_name%!"
    echo !str!>> tmp.xml
)
move tmp.xml "%cross_serverconfig_common%"

Rem /*=========replace server ip==========*/
set origin_common_line=1
for /f "delims=" %%i in ('type "%origin_common%"') do (
    set str=%%i
    if "!origin_common_line!"=="%replaced_ip_line%" (echo ^<LocalIP^>%server_ip%^</LocalIP^> >> tmp.xml) else (echo !str!>>tmp.xml)
    set /A origin_common_line=!origin_common_line!+1
)
move tmp.xml "%origin_common%"

set cross_common_lines=1
for /f "delims=" %%i in ('type "%cross_common%"') do (
    set str=%%i
    if "!cross_common_lines!"=="%replaced_ip_line%" (echo ^<LocalIP^>%server_ip%^</LocalIP^> >> tmp.xml) else (echo !str!>>tmp.xml)
    set /A cross_common_lines=!cross_common_lines!+1
)
move tmp.xml "%cross_common%"

Rem /*=========replace server id==========*/
set origin_local_lines=1
for /f "delims=" %%i in ('type "%origin_local%"') do (
    set str=%%i
    if "!origin_local_lines!"=="%replaced_id_line%" (echo ^<server_id^>%server_id%^</server_id^> >> tmp.xml) else (echo !str!>>tmp.xml)
    set /A origin_local_lines=!origin_local_lines!+1
)
move tmp.xml "%origin_local%"

echo 环境部署完毕！
pause
