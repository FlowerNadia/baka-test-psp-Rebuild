@echo off
pushd "%~dp0"
py -3.10 -X utf8 Insert.py
set "build_exit=%errorlevel%"
popd
exit /b %build_exit%
