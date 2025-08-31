@echo off
REM Build script for Glass Radiation Simulation without CMake
REM Run this from Developer Command Prompt for Visual Studio

echo Setting up Geant4 environment...
call "C:\Program Files\Geant4-11.3\bin\geant4.bat"

echo.
echo Compiling Glass Radiation Simulation...
echo.

REM Set compiler and include paths
set GEANT4_INCLUDE="C:\Program Files\Geant4-11.3\include\Geant4"
set GEANT4_LIB="C:\Program Files\Geant4-11.3\lib"
set PROJECT_INCLUDE="C:\Users\astrea\glass_radiation_sim\include"

REM Create output directory
if not exist Release mkdir Release

REM Compile all source files
cl /EHsc /MD /O2 ^
   /I%GEANT4_INCLUDE% ^
   /I%PROJECT_INCLUDE% ^
   /DWIN32 /D_WINDOWS /DG4INTY_USE_WIN32 /DG4UI_USE /DG4VIS_USE /DG4_STORE_TRAJECTORY ^
   glass_radiation_sim.cc ^
   src\DetectorConstruction.cc ^
   src\PhysicsList.cc ^
   src\PrimaryGeneratorAction.cc ^
   src\RunAction.cc ^
   /link ^
   /LIBPATH:%GEANT4_LIB% ^
   G4analysis.lib G4digits_hits.lib G4error_propagation.lib G4event.lib ^
   G4geometry.lib G4global.lib G4graphics_reps.lib G4intercoms.lib ^
   G4interfaces.lib G4materials.lib G4parmodels.lib G4particles.lib ^
   G4physicslists.lib G4processes.lib G4readout.lib G4run.lib ^
   G4track.lib G4tracking.lib G4vis_management.lib G4OpenGL.lib ^
   G4Tree.lib G4FR.lib G4RayTracer.lib G4VRML.lib ^
   opengl32.lib glu32.lib ^
   /OUT:Release\glass_radiation_sim.exe

if %ERRORLEVEL% EQU 0 (
    echo.
    echo Build successful! Executable created: Release\glass_radiation_sim.exe
    echo.
    echo To run:
    echo   cd Release
    echo   glass_radiation_sim.exe
    echo.
    echo Or with macro:
    echo   glass_radiation_sim.exe -m ..\run.mac
    echo.
) else (
    echo.
    echo Build failed! Check error messages above.
    echo.
)

pause

