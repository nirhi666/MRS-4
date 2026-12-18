@echo off
setlocal
cd /d "%~dp0"
echo MRS-4 Scoreboard V1.2 - Windows build
echo PySerial and PyInstaller will be installed in a local virtual environment.
if not exist ".build-env\Scripts\python.exe" (
  where py >nul 2>nul
  if errorlevel 1 (
    python -m venv .build-env
  ) else (
    py -3 -m venv .build-env
  )
)
if not exist ".build-env\Scripts\python.exe" goto failed
".build-env\Scripts\python.exe" -m pip install pyserial pyinstaller
if errorlevel 1 goto failed
".build-env\Scripts\python.exe" -m PyInstaller --noconfirm --clean --windowed --onefile --name "MRS-4_Scoreboard" --icon "MRS4.ico" --add-data "MRS4.ico;." MRS4_Tulosnaytto_V1_2.py
if errorlevel 1 goto failed
if not exist "dist\MRS-4_Scoreboard.exe" goto failed
if not exist "dist\MRS4_Scoreboard.json" if exist "MRS4_Scoreboard.json" copy /y "MRS4_Scoreboard.json" "dist\MRS4_Scoreboard.json" >nul
set "MRS_EXE=%CD%\dist\MRS-4_Scoreboard.exe"
powershell -NoProfile -Command "$ErrorActionPreference='Stop'; $w=New-Object -ComObject WScript.Shell; $p=Join-Path ($w.SpecialFolders.Item('Desktop')) 'MRS-4 Scoreboard.lnk'; $s=$w.CreateShortcut($p); $s.TargetPath=$env:MRS_EXE; $s.WorkingDirectory=Split-Path $env:MRS_EXE; $s.IconLocation=$env:MRS_EXE+',0'; $s.Description='MRS-4 PC Scoreboard V1.2'; $s.Save()"
if errorlevel 1 goto shortcut_failed
echo.
echo BUILD PASSED - dist\MRS-4_Scoreboard.exe
echo Desktop shortcut created: MRS-4 Scoreboard
pause
exit /b 0
:shortcut_failed
echo EXE BUILT. Desktop shortcut could not be created.
echo Open dist\MRS-4_Scoreboard.exe manually.
pause
exit /b 1
:failed
echo BUILD FAILED. Review the error above.
pause
exit /b 1
