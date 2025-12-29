@echo off
echo Building compiler...
del *.exe 2>nul
del lex.yy.c 2>nul
del compiler.tab.c 2>nul
del compiler.tab.h 2>nul

echo Running Flex...
flex compiler.l
if errorlevel 1 goto error

echo Running Bison...
bison -d compiler.y
if errorlevel 1 goto error

echo Compiling...
g++ -o compiler.exe compiler.cpp ast.cpp symbol.cpp quads.cpp lex.yy.c compiler.tab.c -std=c++11 -I. -fpermissive
if errorlevel 1 goto error

echo.
echo Build successful!
echo.
echo To test: compiler.exe test.c
pause
exit /b 0

:error
echo.
echo Build failed!
pause
exit /b 1
