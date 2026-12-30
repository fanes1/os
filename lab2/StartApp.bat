@echo off
rem ============================================================
rem  StartApp.bat
rem  Models the behavior of parent startApp.exe (see StartApp.cpp).
rem  Placed in folder: slnStartApp
rem ============================================================

TITLE Script for starting Main.exe (models startApp.exe)

setlocal

rem ---------- Paths (match StartApp.cpp) ----------
set "WBase=%~dp0"
if "%WBase:~-1%"=="\" set "WBase=%WBase:~0,-1%"
set "WDebug=%WBase%\Debug"
set "WAppMain=%WDebug%\Main.exe"
set "WMainCurrDir=%WBase%\Main"
set "WDLLSource=%WDebug%\A.dll"
set "WDLLTarget=C:\Users\User\A.dll"
set "WPathPrefix=C:\Users\User"

echo === Variable values (prefix W) ===
set W
echo.
pause

rem ============================================================
rem 1) CopyFile: Debug\A.dll  ->  C:\Users\User\A.dll
rem    C++: CopyFile(src, dst, TRUE)  ==> bFailIfExists = TRUE
rem    => if destination exists, do NOT overwrite
rem ============================================================
echo === Step 1: copy A.dll ===
if exist "%WDLLTarget%" (
    echo Target already exists, copy skipped: %WDLLTarget%
) else (
    copy /B /Y "%WDLLSource%" "%WDLLTarget%"
)
dir "%WDLLTarget%"
pause

rem ============================================================
rem 2) DeleteFile: Debug\A.dll
rem    C++: DeleteFile(src)
rem ============================================================
echo === Step 2: delete source A.dll ===
if exist "%WDLLSource%" del /F /Q "%WDLLSource%"
dir "%WDebug%"
pause

rem ============================================================
rem 3) Env var mydir: read + print + delete
rem    C++: GetEnvironmentVariable("mydir"); SetEnvironmentVariable("mydir", NULL)
rem ============================================================
echo === Step 3: env var mydir ===
if defined mydir (
    echo Value of var mydir:
    echo %mydir%
    rem SetEnvironmentVariable("mydir", NULL) — delete variable
    set "mydir="
    echo mydir deleted.
) else (
    echo Environment variable does not exist.
)
pause

rem ============================================================
rem 4) PATH: prepend C:\Users\User
rem    C++: PATH = "C:\Users\User;" + PATH
rem ============================================================
echo === Step 4: modify PATH ===
echo Old PATH:
echo %PATH%
set "PATH=%WPathPrefix%;%PATH%"
echo New PATH:
echo %PATH%
pause

rem ============================================================
rem 5) CreateProcess  (via CMD `start`)
rem
rem    C++ call:
rem      CreateProcess(
rem          NULL,
rem          "C:\OS264\slnStartApp\Debug\Main.exe C:\Users\User",
rem          ..., TRUE,
rem          CREATE_NEW_CONSOLE | BELOW_NORMAL_PRIORITY_CLASS,
rem          NULL,                       // inherit parent's environment
rem          "C:\OS264\slnStartApp\Main",// lpCurrentDirectory
rem          ...);
rem      WaitForSingleObject(pi.hProcess, INFINITE);
rem
rem    Mapping to start switches:
rem      "/D <dir>"     -> lpCurrentDirectory
rem      "/BELOWNORMAL" -> BELOW_NORMAL_PRIORITY_CLASS
rem      (no /B)        -> CREATE_NEW_CONSOLE  (start by default creates a new console)
rem      "/WAIT"        -> WaitForSingleObject(INFINITE)
rem      first quoted   -> window title ("Main App")
rem      env inherited  -> because we did setlocal + set PATH=...,
rem                        child gets the modified PATH automatically
rem ============================================================
echo === Step 5: CreateProcess via start ===
start "Main App" /D "%WMainCurrDir%" /BELOWNORMAL /WAIT "%WAppMain%" "%WPathPrefix%"

echo Finishing StartApp...
pause

endlocal
exit /B 0