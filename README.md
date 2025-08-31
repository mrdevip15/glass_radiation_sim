# Glass Radiation Simulation

This Geant4 simulation models radiation interaction with a glass material composed of:
- SiO2: 72%
- Al2O3: 14% 
- K2O: 4%
- Na2O: 4%
- CaO: 2%
- Fe2O3: 2%
- MgO: 1%
- TiO2: 1%

The simulation supports gamma radiation with energy range from 0.015 to 15 MeV.

## Prerequisites

- Geant4 11.3 (installed in `C:\Program Files\Geant4-11.3`)
- CMake (version 3.16 or later)
- Visual Studio Build Tools or Visual Studio Community
- OpenGL drivers for visualization

## Building the Simulation

1. **Open Developer Command Prompt for Visual Studio**
   - Search for "Developer Command Prompt" in Windows Start menu
   - Run as Administrator if needed

2. **Navigate to the project directory:**
   ```cmd
   cd C:\Users\astrea\glass_radiation_sim
   ```

3. **Set up Geant4 environment:**
   ```cmd
   call "C:\Program Files\Geant4-11.3\bin\geant4.bat"
   ```

4. **Create build directory and build:**
   ```cmd
   mkdir build
   cd build
   cmake -G "Visual Studio 17 2022" -A x64 ..
   cmake --build . --config Release
   ```

   Or for Visual Studio 2019:
   ```cmd
   cmake -G "Visual Studio 16 2019" -A x64 ..
   cmake --build . --config Release
   ```

## Running the Simulation

### Interactive Mode (with GUI)

```cmd
cd C:\Users\astrea\glass_radiation_sim\build\Release
glass_radiation_sim.exe
```

This will open the Geant4 GUI where you can:
- Visualize the glass target geometry
- Manually run events
- Adjust particle parameters

### Batch Mode

```cmd
cd C:\Users\astrea\glass_radiation_sim\build\Release
glass_radiation_sim.exe -m run.mac
```

This runs 1000 gamma events automatically with energies between 0.015-15 MeV.

### Custom Energy Range

You can modify the energy range by editing `run.mac`:

```
# For different energy range, modify these lines:
/gps/ene/min 0.010 MeV    # Minimum energy
/gps/ene/max 20.0 MeV     # Maximum energy
```

### Different Particle Types

To simulate other radiation types, modify `run.mac`:

```
# For electrons:
/gps/particle e-

# For protons:
/gps/particle proton

# For neutrons:
/gps/particle neutron
```

## Simulation Features

1. **Material Definition**: Accurate glass composition with proper elemental ratios
2. **Physics**: Comprehensive physics list including:
   - Electromagnetic processes
   - Radioactive decay
   - Ion physics
   - Hadron physics

3. **Energy Range**: Optimized for 0.015-15 MeV radiation
4. **Visualization**: OpenGL-based 3D visualization
5. **Data Collection**: Energy deposition tracking

## Output

The simulation provides:
- Total energy deposited in the glass target
- Statistical analysis of energy deposition
- Trajectory visualization (in interactive mode)
- Event-by-event tracking

## Troubleshooting

### Common Issues:

1. **"Geant4 not found" error:**
   - Ensure Geant4 environment is set: `call "C:\Program Files\Geant4-11.3\bin\geant4.bat"`

2. **Visual Studio not found:**
   - Install Visual Studio Build Tools or Community Edition
   - Use the correct Developer Command Prompt

3. **OpenGL visualization issues:**
   - Update graphics drivers
   - Try different visualization drivers in `vis.mac`

4. **Permission denied:**
   - Run Developer Command Prompt as Administrator
   - Ensure write permissions in project directory

### Advanced Configuration

Edit the source files to customize:
- `DetectorConstruction.cc`: Modify geometry or materials
- `PhysicsList.cc`: Change physics processes
- `PrimaryGeneratorAction.cc`: Modify particle generation
- `run.mac`: Adjust simulation parameters

## File Structure

```
glass_radiation_sim/
├── CMakeLists.txt              # Build configuration
├── glass_radiation_sim.cc      # Main application
├── include/                    # Header files
│   ├── DetectorConstruction.hh
│   ├── PhysicsList.hh
│   ├── PrimaryGeneratorAction.hh
│   └── RunAction.hh
├── src/                        # Source files
│   ├── DetectorConstruction.cc
│   ├── PhysicsList.cc
│   ├── PrimaryGeneratorAction.cc
│   └── RunAction.cc
├── *.mac                       # Macro files for configuration
└── README.md                   # This file
```
