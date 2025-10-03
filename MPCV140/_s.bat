@echo off
echo.
if %1xxx==xxx goto :message
echo Installing MPC Code Development System
echo.
if not exist %1\MPC.EXE goto :create
echo     MPC is already installed in %1.
echo.
echo         Y  Overwrite the old MPC
echo         N  Tell me how to install MPC in a new location (eg: C:\MPCV140)
echo.
choice /c:YN Do you want to overwrite MPC 
if errorlevel 2 goto :instruct
goto :create
:instruct
echo.
echo.
echo From DOS:      Type  A:SETUP C:\MPCV140
echo.
echo From Windows:  Click the Start Menu button, choose the Run command and type
echo                      A:SETUP C:\MPCV140
echo.
goto :end
:create
echo Creating directories
mkdir %1
mkdir %1\Examples
mkdir %1\Include
mkdir %1\Lib
echo Copying program files to %1
xcopy a:\*.* %1 /v > nul
echo.
echo Insert Disk #2
pause
echo Copying example files to %1\Examples
xcopy a:\examples %1\examples /v /s > nul
echo.
echo Copying processor header files to %1\Include
xcopy a:\Include %1\Include /v > nul
echo.
echo Copying library files to %1\Lib
xcopy a:\Lib %1\Lib /v > nul
echo.
REM IF YOU CHANGE THE PATHS HERE, CHANGE THEM IN _U.BAT!
%1\addpath %1;%1\Include;%1\Lib

REM Create REMOVE.DAT
echo MPC Code Development System >%1\remove.dat
echo MPC.EXE >>%1\remove.dat 
echo _U.BAT >>%1\remove.dat
echo %1 >>%1\remove.dat

echo.
echo Setup Complete.
echo You must restart your computer for the new path to take effect.
echo.
goto :end
:message
echo Run SETUP.BAT to install MPC Code Development System.
:end
pause
