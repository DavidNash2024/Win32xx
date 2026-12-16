REM Clean the project folders.
call "CleanSamples.bat"
call "CleanTutorials.bat"

REM Stagger these compilation scripts with timeouts to prevent a race condition.
start "Building samples with CodeBlocks" cmd /c "Compile samples with CodeBlocks.bat"
timeout /t 1 /nobreak >nul
start "Building samples with C++ Builder" cmd /c "Compile samples with C++ Builder.bat"
timeout /t 1 /nobreak >nul
start "Building samples with Visual Studio" cmd /c "Compile samples with Visual Studio.bat"