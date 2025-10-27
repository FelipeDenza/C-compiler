@echo off
setlocal enabledelayedexpansion

set CC=gcc
set CFLAGS=-std=gnu11 -Wall -Wpedantic -g3 -O0
set SRCDIR=src
set BUILDDIR=build
set OBJDIR=%BUILDDIR%\obj
set BINDIR=%BUILDDIR%\bin
set EXE=%BINDIR%\tp3.exe

if not exist %BUILDDIR% mkdir %BUILDDIR%
if not exist %OBJDIR% mkdir %OBJDIR%
if not exist %BINDIR% mkdir %BINDIR%

echo === Generando parser con bison ===
bison -d -o %SRCDIR%\parser.tab.c %SRCDIR%\parser.y
if errorlevel 1 exit /b 1

echo === Generando scanner con flex ===
flex -o %SRCDIR%\scanner.lex.yy.c %SRCDIR%\scanner.l
if errorlevel 1 exit /b 1

echo === Compilando fuentes ===
for %%f in (%SRCDIR%\*.c) do (
    echo Compilando %%~nxf
    %CC% %CFLAGS% -c %%f -o %OBJDIR%\%%~nf.o
    if errorlevel 1 exit /b 1
)

echo === Enlazando ejecutable ===
%CC% %CFLAGS% %OBJDIR%\*.o -o %EXE% -lm
if errorlevel 1 exit /b 1

echo.
echo === Compilacion exitosa ===
echo Ejecutable generado: %EXE%
echo.

endlocal
pause
