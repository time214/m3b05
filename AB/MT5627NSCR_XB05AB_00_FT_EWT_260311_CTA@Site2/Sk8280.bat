@echo off
cd /d %~dp0
del *.ilk
IF EXIST "source"	(
cd source
)
IF EXIST "debug"	(
cd debug
echo.y | del /A:H *.*
echo.y | del *.*
cd ..
rd debug
)
IF EXIST "ipch"	(
cd ipch
echo.y | del /A:H *.*
echo.y | del *.*
cd ..
rd ipch
)

del *.pdb
del *.db
del *.ilk
del /s *.ipch
del /s *.tlog
cd ..
@echo on