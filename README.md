# VR CAD Model Viewer

A C++ desktop application for loading and viewing STL models, with an experimental virtual reality (VR) rendering mode. The project was developed by Team COMP2 for the University of Nottingham module **EEEE2046: Practical Engineering Design Solutions and Project Development**.

## Overview

The application combines a Qt-based desktop interface with the Visualization Toolkit (VTK) for 3D rendering. Users can load STL models into a model tree, inspect the scene in the desktop viewer and launch a separate VR rendering session using VTK's OpenVR integration.

## Features

- Import multiple STL files into a single scene.
- Display loaded models in a hierarchical model-part tree.
- Open a properties dialog for a selected model part.
- Change the desktop viewer background between light and dark environments.
- Render the scene using VTK.
- Launch and stop a VR rendering session through OpenVR.
- Configure OpenVR controller bindings for supported controller profiles.

## Technology

- **C++17**
- **Qt Widgets** – desktop user interface
- **VTK** – 3D model loading, rendering and OpenVR integration
- **CMake** – build configuration
- **OpenVR** – virtual reality runtime and headset integration
- **Doxygen** – source-code documentation

## Repository structure

```text
.
├── .github/
│   └── workflows/          # Doxygen documentation workflow
├── COMP2_Project/
│   ├── CMakeLists.txt      # CMake project configuration
│   ├── main.cpp
│   ├── mainwindow.*        # Main application window and UI
│   ├── ModelPart.*         # STL model-part representation
│   ├── ModelPartList.*     # Hierarchical model tree
│   ├── VRRenderThread.*    # Separate VR rendering thread
│   ├── vtkvr.cpp
│   └── vrbindings/         # OpenVR controller binding profiles
└── README.md
```

## Requirements

To build the application, install the following:

- A C++17-compatible compiler.
- CMake 3.5 or later.
- Qt 5 or Qt 6 with the Widgets module.
- VTK with the modules required by the project, including OpenVR support for VR functionality.
- The OpenVR runtime and compatible VR hardware to use the VR mode.

The project was originally configured and packaged on Windows. The CMake configuration contains machine-specific Windows paths in its installation section, so these may need to be adjusted for your local environment. The paths do not represent portable dependency discovery.

## Building

The CMake project is located in `COMP2_Project/`.

Configure the project by pointing CMake to the directory containing your VTK installation's `VTKConfig.cmake` file:

```bash
cmake -S COMP2_Project -B build -DVTK_DIR="/path/to/vtk/lib/cmake/vtk"
cmake --build build --config Release
```

If Qt or VTK is installed in a non-standard location, configure the relevant CMake package paths for your environment. For example, you may need to set `CMAKE_PREFIX_PATH` to the Qt installation and `VTK_DIR` to the VTK CMake package directory.

On Windows, use a generator and compiler compatible with the Qt and VTK builds you have installed (for example, Visual Studio with matching MSVC-built dependencies).

> **Note:** These are general CMake build steps. A clean build has not been verified against a fresh environment, and the project does not currently provide a dependency-installation script or a fully portable setup.

## Running

After a successful build, run the generated `BaseStation` executable from the build output directory. Ensure that the required Qt and VTK runtime libraries are available to the application.

To use VR mode, install and configure the OpenVR runtime, connect a supported headset and ensure that the installed VTK build includes OpenVR support.

## Documentation

The project includes a Doxygen configuration file at `COMP2_Project/Doxyfile`.

Previously generated API documentation is available at:

[View API documentation](https://mitchell088.github.io/2023_GROUP_COMP2/)

The repository also contains a GitHub Actions workflow for generating and deploying Doxygen documentation. The workflow currently listens for pushes to `master`, while this repository's default branch is `main`; the workflow trigger will need updating for automatic deployment from this repository.

## Team

Developed by Team COMP2:

- Mitchell Baugh
- Subhaan Ahmed
- Tamoor Aziz
- Oliver Hedley-Jones
- Max Booth

## Project context

This repository contains the team's university group project, including the application source code, Qt UI files, VTK/OpenVR integration, controller binding profiles and Doxygen configuration.
