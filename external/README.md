# External Dependencies

This folder contains third-party libraries required for the project.

## Required Libraries

### 1. GLFW (Window Management)
```bash
git clone https://github.com/glfw/glfw.git
cd glfw
git checkout 3.3.8
```

### 2. GLM (Mathematics Library)
```bash
git clone https://github.com/g-truc/glm.git
cd glm
git checkout 0.9.9.8
```

### 3. GLAD (OpenGL Loader)
- Visit: https://glad.dav1d.de/
- Configuration:
  - Language: C/C++
  - Specification: OpenGL
  - API gl: Version 3.3
  - Profile: Core
- Click GENERATE
- Download the zip file
- Extract and place `include/` and `src/` folders here as `glad/include/` and `glad/src/`

## Directory Structure After Setup

```
external/
├── glfw/
│   ├── include/
│   ├── src/
│   └── CMakeLists.txt
├── glm/
│   ├── glm/
│   └── CMakeLists.txt
├── glad/
│   ├── include/
│   │   ├── glad/
│   │   └── KHR/
│   └── src/
│       └── glad.c
└── README.md (this file)
```
