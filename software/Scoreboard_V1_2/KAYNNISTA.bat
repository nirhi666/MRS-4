@echo off
cd /d "%~dp0"
where py >nul 2>nul
if errorlevel 1 goto python
py -3 MRS4_Tulosnaytto_V1_2.py
goto done
:python
python MRS4_Tulosnaytto_V1_2.py
:done
if errorlevel 1 pause
