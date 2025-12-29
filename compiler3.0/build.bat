@echo off
echo ========================================
echo SIMPLE COMPILER BUILD
echo ========================================

echo Cleaning...
del *.exe 2>nul
del *.o 2>nul
del lex.yy.c 2>nul
del compiler.tab.c 2>nul
del compiler.tab.h 2>nul

echo Step 1: Running Flex...
flex compiler.l
if errorlevel 1 (
    echo ERROR: Flex failed!
    pause
    exit /b 1
)

echo Step 2: Running Bison...
bison -d compiler.y
if errorlevel 1 (
    echo ERROR: Bison failed!
    pause
    exit /b 1
)

echo Step 3: Compiling with minimal dependencies...
g++ -c main.cpp -std=c++11 -I. -o main.o
g++ -c ast.cpp -std=c++11 -I. -o ast.o
g++ -c symbol.cpp -std=c++11 -I. -o symbol.o
g++ -c quads.cpp -std=c++11 -I. -o quads.o
g++ -c lex.yy.c -std=c++11 -I. -o lex.yy.o
g++ -c compiler.tab.c -std=c++11 -I. -o compiler.tab.o

echo Step 4: Linking...
g++ -o compiler.exe main.o ast.o symbol.o quads.o lex.yy.o compiler.tab.o

if errorlevel 1 (
    echo ERROR: Linking failed!
    pause
    exit /b 1
)

echo.
echo ========================================
echo BUILD SUCCESSFUL!
echo ========================================
echo.
echo To test the compiler:
echo   compiler.exe test.c
echo.
pause