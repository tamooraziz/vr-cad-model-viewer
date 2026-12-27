<!-- Improved compatibility of back to top link -->
<a id="readme-top"></a>

<div align="center">
  <h1 align="center">VR CAD Model Viewer</h1>

  <p align="center">
    A C++ desktop application for importing, organising and viewing STL CAD models, with experimental virtual reality rendering.
    <br />
    <a href="https://tamooraziz.github.io/vr-cad-model-viewer/"><strong>Explore the API documentation »</strong></a>
    <br />
    <br />
    <a href="https://github.com/tamooraziz/vr-cad-model-viewer/issues">Report a Bug</a>
    ·
    <a href="https://github.com/tamooraziz/vr-cad-model-viewer/issues">Request a Feature</a>
  </p>
</div>

<!-- PROJECT SHIELDS -->

[![GitHub stars](https://img.shields.io/github/stars/tamooraziz/vr-cad-model-viewer?style=for-the-badge)](https://github.com/tamooraziz/vr-cad-model-viewer/stargazers)
[![GitHub forks](https://img.shields.io/github/forks/tamooraziz/vr-cad-model-viewer?style=for-the-badge)](https://github.com/tamooraziz/vr-cad-model-viewer/network/members)
[![GitHub issues](https://img.shields.io/github/issues/tamooraziz/vr-cad-model-viewer?style=for-the-badge)](https://github.com/tamooraziz/vr-cad-model-viewer/issues)

<!-- TABLE OF CONTENTS -->

<details>
  <summary>Table of Contents</summary>
  <ol>
    <li><a href="#about-the-project">About The Project</a>
      <ul>
        <li><a href="#built-with">Built With</a></li>
        <li><a href="#features">Features</a></li>
      </ul>
    </li>
    <li><a href="#getting-started">Getting Started</a>
      <ul>
        <li><a href="#prerequisites">Prerequisites</a></li>
        <li><a href="#installation">Installation</a></li>
      </ul>
    </li>
    <li><a href="#usage">Usage</a></li>
    <li><a href="#api-documentation">API Documentation</a></li>
    <li><a href="#project-structure">Project Structure</a></li>
  </ol>
</details>

---

<!-- ABOUT THE PROJECT -->

## About The Project

VR CAD Model Viewer is a desktop application for loading and visualising STL CAD models. The desktop interface is built with Qt Widgets, while VTK provides the 3D visualisation pipeline. Models can be loaded into a shared scene and managed through a hierarchical model-part view.

The application also includes an experimental virtual reality mode using VTK's OpenVR integration, allowing the scene to be rendered through a compatible VR headset.

### Built With

- [![C++](https://img.shields.io/badge/C%2B%2B-00599C?style=flat&logo=cplusplus&logoColor=white)](https://isocpp.org/)
- [![Qt](https://img.shields.io/badge/Qt-41CD52?style=flat&logo=qt&logoColor=white)](https://www.qt.io/)
- [![VTK](https://img.shields.io/badge/VTK-3D%20Visualisation-blue?style=flat)](https://vtk.org/)
- [![OpenVR](https://img.shields.io/badge/OpenVR-Virtual%20Reality-blue?style=flat)](https://github.com/ValveSoftware/openvr)
- [![CMake](https://img.shields.io/badge/CMake-Build%20System-064F8C?style=flat&logo=cmake&logoColor=white)](https://cmake.org/)
- [![Doxygen](https://img.shields.io/badge/Doxygen-Documentation-2C4AA8?style=flat)](https://www.doxygen.nl/)

### Features

- Import multiple STL files into a single scene.
- Organise loaded models in a hierarchical model-part tree.
- Inspect model-part properties.
- Switch the desktop viewer background between light and dark.
- Render CAD models using VTK.
- Start and stop a separate VR rendering session.
- Use OpenVR controller binding profiles for supported controllers.

<p align="right">(<a href="#readme-top">back to top</a>)</p>

---

<!-- GETTING STARTED -->

## Getting Started

Follow these instructions to configure and build the project locally.

### Prerequisites

- A C++17-compatible compiler.
- [CMake](https://cmake.org/) 3.5 or later.
- [Qt](https://www.qt.io/) with the Widgets module.
- [VTK](https://vtk.org/) built with the modules required by the project. OpenVR support is required for VR functionality.
- The [OpenVR runtime](https://github.com/ValveSoftware/openvr) and compatible VR hardware to use VR mode.

The project was originally configured on Windows. Its CMake configuration contains machine-specific paths that may need to be adjusted for your environment. Qt and VTK must also be built with a compatible compiler and toolchain.

### Installation

1. Clone the repository:
   ```sh
   git clone https://github.com/tamooraziz/vr-cad-model-viewer.git
   ```

2. Configure the project. Set `VTK_DIR` to the directory containing your VTK `VTKConfig.cmake` file:
   ```sh
   cmake -S COMP2_Project -B build -DVTK_DIR="/path/to/vtk/lib/cmake/vtk"
   ```

3. Build the application:
   ```sh
   cmake --build build --config Release
   ```

If Qt or VTK is installed in a non-standard location, you may also need to set `CMAKE_PREFIX_PATH` to the relevant package installation. On Windows, use a CMake generator and compiler that match your Qt and VTK builds, such as a compatible Visual Studio/MSVC toolchain.

> **Build note:** These are general CMake instructions. A clean build has not yet been verified in a fresh environment, and the repository does not currently include an automated dependency-installation script.

<p align="right">(<a href="#readme-top">back to top</a>)</p>

---

<!-- USAGE -->

## Usage

After building, launch the generated `BaseStation` executable from the build output directory. Ensure the required Qt and VTK runtime libraries are available to the application.

Load STL files into the application to view them in the 3D scene and manage them through the model-part hierarchy. For VR rendering, configure the OpenVR runtime, connect a supported headset and use a VTK build that includes OpenVR support.

<p align="right">(<a href="#readme-top">back to top</a>)</p>

---

<!-- API DOCUMENTATION -->

## API Documentation

API documentation is generated with Doxygen and published using GitHub Actions.

[View the published API documentation](https://tamooraziz.github.io/vr-cad-model-viewer/)

The `doxygen-deploy` workflow runs when changes are pushed to `main`. It generates HTML documentation using `COMP2_Project/Doxyfile` and deploys the output to the `gh-pages` branch.

<p align="right">(<a href="#readme-top">back to top</a>)</p>

---

<!-- PROJECT STRUCTURE -->

## Project Structure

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

<p align="right">(<a href="#readme-top">back to top</a>)</p>
