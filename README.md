# VR CAD Model Viewer

A C++ desktop application for importing and viewing STL CAD models, with an experimental virtual reality (VR) rendering mode.

## Overview

The application uses Qt Widgets for its desktop interface and the Visualization Toolkit (VTK) for 3D visualisation. Models can be loaded into a shared scene, organised through a model-part hierarchy and inspected in the desktop viewer. An additional VR mode uses VTK's OpenVR integration to render the scene through a compatible headset.

## Features

- Import multiple STL files into one scene.
- Organise loaded models in a hierarchical model-part tree.
- View and inspect model-part properties.
- Switch the desktop viewer background between light and dark.
- Render CAD models using VTK.
- Start and stop a separate VR rendering session.
- Use OpenVR controller binding profiles for supported controllers.

## Technology

| Technology | Purpose |
| --- | --- |
| C++17 | Application development |
| Qt Widgets | Desktop user interface |
| VTK | STL handling and 3D rendering |
| OpenVR | VR runtime and headset integration |
| CMake | Build configuration |
| Doxygen | API documentation |

## Repository structure

```text
.
├── .github/
│   └── workflows/
│       └── doxygen-deploy.yml  # Generate and publish API documentation
├── COMP2_Project/
│   ├── CMakeLists.txt          # CMake project configuration
│   ├── main.cpp
│   ├── mainwindow.*            # Main application window
│   ├── ModelPart.*             # Model-part representation
│   ├── ModelPartList.*         # Hierarchical model tree
│   ├── VRRenderThread.*        # VR rendering thread
│   ├── vtkvr.cpp
│   ├── Doxyfile                # Doxygen configuration
│   └── vrbindings/             # OpenVR controller binding profiles
└── README.md
```

## Requirements

- A C++17-compatible compiler.
- CMake 3.5 or later.
- Qt with the Widgets module.
- VTK built with the modules required by the project. OpenVR support is required for VR functionality.
- The OpenVR runtime and compatible VR hardware to use VR mode.

The project was originally configured on Windows. Its CMake configuration includes machine-specific paths in the installation section, which may need to be changed for another environment. Qt and VTK should be built with a compatible compiler and toolchain.

## Build

The CMake project is in `COMP2_Project/`. Configure it by setting `VTK_DIR` to the directory containing your VTK `VTKConfig.cmake` file:

```bash
cmake -S COMP2_Project -B build -DVTK_DIR="/path/to/vtk/lib/cmake/vtk"
cmake --build build --config Release
```

If Qt or VTK is installed in a non-standard location, you may also need to set `CMAKE_PREFIX_PATH` to the relevant package installation. On Windows, select a CMake generator and compiler that match your Qt and VTK builds (for example, a compatible Visual Studio/MSVC toolchain).

> **Build status:** These are general CMake instructions. A clean build has not yet been verified in a fresh environment, and the repository does not currently include an automated dependency-installation script.

## Run

After building, launch the generated `BaseStation` executable from the build output directory. Ensure the required Qt and VTK runtime libraries can be found by the application.

For VR mode, configure the OpenVR runtime, connect a supported headset and use a VTK build that includes OpenVR support.

## API documentation

The source documentation is generated with Doxygen and published through GitHub Actions.

[View the published API documentation](https://tamooraziz.github.io/vr-cad-model-viewer/)

The `doxygen-deploy` workflow runs when changes are pushed to `main`. It generates the HTML documentation from `COMP2_Project/Doxyfile` and deploys the output to the `gh-pages` branch.
