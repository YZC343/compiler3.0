@echo off
echo Creating clean test file...
echo // Clean test program > test_clean.c
echo int x; >> test_clean.c
echo int y; >> test_clean.c
echo int result; >> test_clean.c
echo. >> test_clean.c
echo x = 10; >> test_clean.c
echo y = 20; >> test_clean.c
echo result = x + y; >> test_clean.c
echo. >> test_clean.c
echo output(result); >> test_clean.c
echo. >> test_clean.c
echo if (x > y) { >> test_clean.c
echo     output(x); >> test_clean.c
echo } else { >> test_clean.c
echo     output(y); >> test_clean.c
echo } >> test_clean.c
echo. >> test_clean.c
echo while (x < 100) { >> test_clean.c
echo     x = x + 1; >> test_clean.c
echo } >> test_clean.c

echo.
echo Running compiler on clean test file...
compiler.exe test_clean.c

pause