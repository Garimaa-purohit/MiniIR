@echo off
echo Building MiniIR Compiler...
g++ -o MiniIR.exe main.cpp lexer.cpp parser.cpp ir_generator.cpp optimizer.cpp
if %errorlevel% neq 0 (
    echo Build failed!
    exit /b %errorlevel%
)
echo Build successful! Run with: MiniIR.exe examples/input.txt
