echo Creating directories
mkdir C:\MPCV140
mkdir C:\MPCV140\Examples
mkdir C:\MPCV140\Include
mkdir C:\MPCV140\Lib
echo Copying program files to %1
echo Copying program files to %1
rem xcopy a:\*.* %1 /v > nul
xcopy *.* C:\MPCV140 /v > nul
