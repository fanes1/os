@echo off
set mydir= 
rem N - power for Square.exe (2..5), script.bat 4 sets N=4
set N=3
if not "%~1"=="" set N=%~1
start "" cmd /c ""C:\OS264\slnPipeLine\Debug\Square.exe" %N% < "C:\OS264\slnPipeLine\input.txt" | "C:\OS264\slnPipeLine\Debug\Sum.exe" & pause"
