@echo off
if not exist output mkdir output
if not exist ressources mkdir ressources

echo Creating resource files...

REM Create pat.rc
echo 1 ICON "pat.ico" > ressources/pat.rc

REM Create paty.rc
echo 1 ICON "paty.ico" > ressources/paty.rc

echo Building pattern_generator.exe...
windres ressources/pat.rc -o pat_icon.o -O coff
if %errorlevel% neq 0 (
    echo [WARNING] Icon resource failed, building without icon...
    g++ -O2 -pipe -s -fno-asynchronous-unwind-tables -fno-unwind-tables -fno-exceptions -fno-rtti -ffunction-sections -fdata-sections -Wl,--gc-sections -Wl,--strip-all -o output/pattern_generator.exe ressources/pattern_generator.cpp -static-libgcc -static-libstdc++
) else (
    g++ -O2 -pipe -s -fno-asynchronous-unwind-tables -fno-unwind-tables -fno-exceptions -fno-rtti -ffunction-sections -fdata-sections -Wl,--gc-sections -Wl,--strip-all -o output/pattern_generator.exe ressources/pattern_generator.cpp pat_icon.o -static-libgcc -static-libstdc++
    del pat_icon.o
)
if %errorlevel% neq 0 (
    echo [FAILED] pattern_generator.exe
    pause
    exit /b 1
)
echo [OK] pattern_generator.exe

echo Building auth_patcher.exe...
windres ressources/paty.rc -o paty_icon.o -O coff
if %errorlevel% neq 0 (
    echo [WARNING] Icon resource failed, building without icon...
    g++ -O2 -pipe -s -fno-asynchronous-unwind-tables -fno-unwind-tables -fno-exceptions -fno-rtti -ffunction-sections -fdata-sections -Wl,--gc-sections -Wl,--strip-all -Wl,--undefined=srungoat_signature_data -Wl,--undefined=srungoat_info -o output/auth_patcher.exe ressources/auth_patcher.cpp -static-libgcc -static-libstdc++
) else (
    g++ -O2 -pipe -s -fno-asynchronous-unwind-tables -fno-unwind-tables -fno-exceptions -fno-rtti -ffunction-sections -fdata-sections -Wl,--gc-sections -Wl,--strip-all -Wl,--undefined=srungoat_signature_data -Wl,--undefined=srungoat_info -o output/auth_patcher.exe ressources/auth_patcher.cpp paty_icon.o -static-libgcc -static-libstdc++
    del paty_icon.o
)
if %errorlevel% neq 0 (
    echo [FAILED] auth_patcher.exe
    pause
    exit /b 1
)
echo [OK] auth_patcher.exe

echo.
echo Build successful!
pause
