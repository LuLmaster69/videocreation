@echo off
setlocal
cd /d "%~dp0"
set "out=Coach-17-Street-Level-1080p.mp4"
if exist "%out%" goto exists
if exist "%out%.joining" goto exists
copy /b parts\part01+parts\part02+parts\part03+parts\part04+parts\part05+parts\part06+parts\part07+parts\part08+parts\part09+parts\part10+parts\part11+parts\part12+parts\part13+parts\part14+parts\part15+parts\part16+parts\part17+parts\part18+parts\part19+parts\part20+parts\part21+parts\part22+parts\part23+parts\part24+parts\part25+parts\part26+parts\part27+parts\part28+parts\part29+parts\part30+parts\part31+parts\part32+parts\part33+parts\part34+parts\part35+parts\part36+parts\part37+parts\part38+parts\part39+parts\part40 "%out%.joining" >nul
if errorlevel 1 goto fail
powershell.exe -NoProfile -NonInteractive -Command "if ((Get-FileHash -Algorithm SHA256 -LiteralPath 'Coach-17-Street-Level-1080p.mp4.joining').Hash -ne '033e9b7ff6b96cf8c2ec2bf141e88a5b6c85f6bbce034bff258cf0d917ed17be') {exit 1}"
if errorlevel 1 goto fail
ren "%out%.joining" "%out%"
if errorlevel 1 goto fail
echo Verified %out%
pause
exit /b 0
:exists
echo A video or partial output already exists. No files were changed.
pause
exit /b 1
:fail
echo Could not create and verify the video. Check all 40 parts before retrying.
if exist "%out%.joining" del "%out%.joining"
pause
exit /b 1
