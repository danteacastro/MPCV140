@echo off
echo.
if %1xxx==xxx goto :message
REM IF YOU CHANGE THE PATHS HERE, CHANGE THEM IN _S.BAT!
%1\delpath %1;%1\Include;%1\Lib
echo.
deltree %1
echo.
echo You must restart your computer for the new path to take effect.
echo.
goto :end
:message
echo Run UNINSTAL.EXE to delete MPC Code Development System.
:end
