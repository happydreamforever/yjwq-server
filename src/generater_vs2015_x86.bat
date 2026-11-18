@echo off
mkdir vsproject
cd vsproject
cmake .. -G "Visual Studio 14 2015" -DCMAKE_BUILD_TYPE=Debug

pause