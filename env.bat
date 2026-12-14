@echo off
REM Настройка путей для CMake и Qt. Вызывать в каждом новом окне cmd.
set "QTDIR=C:\Qt\6.8.3\msvc2022_64"
set "CMAKE_DIR=C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin"
set "PATH=%QTDIR%\bin;%CMAKE_DIR%;%PATH%"
echo Окружение настроено: QTDIR=%QTDIR%