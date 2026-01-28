# Greenhouse Effect Simulation

## Description
A C++ OpenGL 3D visualization using GLUT library. An interactive 3D demonstration of Earth's greenhouse effect where users adjust solar intensity and greenhouse gas concentration to observe real-time atmospheric changes and temperature fluctuations.

## Features
- **Interactive 3D Earth Model** - Detailed visualization with 7 continents, oceans, polar ice caps, and water waves
- **Dynamic Atmosphere** - Color-changing atmospheric layers that respond to greenhouse gas intensity
- **Particle System** - 200-500 animated gas particles that increase with greenhouse effect intensity
- **Solar Visualization** - Sun with dynamic rays and glow effects controlled by solar intensity
- **Real-time Data Display** - Live greenhouse gas concentration (200-700 ppm), temperature, and sun intensity readings
- **Smooth Interactive Controls** - Keyboard and mouse controls for parameter adjustment and camera rotation

## Controls
- **↑ Arrow Key** - Increase greenhouse gas intensity
- **↓ Arrow Key** - Decrease greenhouse gas intensity
- **→ Arrow Key** - Increase sun intensity
- **← Arrow Key** - Decrease sun intensity
- **Mouse Drag (Left Button)** - Rotate camera around Earth
- **R Key** - Reset simulation to default values
- **ESC Key** - Exit application

## Technologies Used
- **Language:** C++
- **Graphics Library:** OpenGL (GLUT)
- **Additional Libraries:** cmath, iostream, string, sstream, iomanip

## Simulation Parameters
- **Greenhouse Gas:** 200-700 ppm (controlled by intensity slider)
- **Temperature:** Base 15°C + modifiers from greenhouse intensity and solar intensity
- **Sun Intensity:** 0-100% (adjustable via arrow keys)

## Building & Running

### Requirements
- C++ compiler (g++, MSVC, etc.)
- OpenGL and GLUT libraries installed
- Code::Blocks IDE (optional, project file included)

### Compilation
```bash
g++ -o greenhouse main.cpp -lglut -lGL -lGLU -lm
```

### Execution
```bash
./greenhouse
```

## Project Structure
```
Green_House_Effects/
├── main.cpp                 # Main program file
├── FinalGraphicsProject.cbp # Code::Blocks project file
├── FinalGraphicsProject.depend
├── FinalGraphicsProject.layout
├── README.md               # This file
├── bin/                    # Compiled binaries
│   └── Debug/
└── obj/                    # Object files
    └── Debug/
```

## How It Works
The simulation demonstrates the greenhouse effect by:
1. **Visual Feedback** - Atmosphere color changes from blue to orange-red as greenhouse intensity increases
2. **Particle Density** - More gas particles appear around Earth as intensity rises
3. **Temperature Correlation** - Temperature increases with both greenhouse gas levels and solar radiation
4. **Interactive Learning** - Users can manipulate parameters to understand the relationship between these factors

## Author
Computer Graphics Project - 12_22203098

## License
Educational Project
