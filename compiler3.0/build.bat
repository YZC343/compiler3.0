@echo off
echo ========================================
echo FINAL COMPILER BUILD SCRIPT - FIXED
echo ========================================

echo Step 1: Cleaning old files...
del *.exe 2>nul
del *.o 2>nul
del lex.yy.c 2>nul
del compiler.tab.c 2>nul
del compiler.tab.h 2>nul

echo Step 2: Running Flex to generate lexer...
flex compiler.l
if errorlevel 1 (
    echo ERROR: Flex failed!
    pause
    exit /b 1
)

echo Step 3: Running Bison to generate parser...
bison -d compiler.y
if errorlevel 1 (
    echo ERROR: Bison failed!
    pause
    exit /b 1
)

echo Step 4: Compiling all source files...
g++ -c main.cpp -std=c++11 -I. -o main.o
if errorlevel 1 goto :ERROR

g++ -c ast.cpp -std=c++11 -I. -o ast.o
if errorlevel 1 goto :ERROR

g++ -c symbol.cpp -std=c++11 -I. -o symbol.o
if errorlevel 1 goto :ERROR

g++ -c quads.cpp -std=c++11 -I. -o quads.o
if errorlevel 1 goto :ERROR

g++ -c lex.yy.c -std=c++11 -I. -o lex.yy.o
if errorlevel 1 goto :ERROR

g++ -c compiler.tab.c -std=c++11 -I. -o compiler.tab.o
if errorlevel 1 goto :ERROR

echo Step 5: Linking all object files...
g++ -o compiler.exe main.o ast.o symbol.o quads.o lex.yy.o compiler.tab.o
if errorlevel 1 goto :ERROR

echo.
echo ========================================
echo BUILD SUCCESSFUL!
echo ========================================
echo.
echo To test the compiler:
echo   compiler.exe test.c
echo.
pause
exit /b 0

:ERROR
echo ERROR: Compilation failed at step above!
pause
exit /b 1