# 碰撞模拟项目 (Collision Simulation)

基于OpenGL的刚体碰撞物理模拟项目

## 项目结构

```
ACG-Project/
├── src/              # C++源代码
│   └── main.cpp      # 主程序入口
├── include/          # 头文件
│   ├── Shader.h      # 着色器管理类
│   └── Camera.h      # 相机类
├── shaders/          # GLSL着色器
│   ├── basic.vert    # 顶点着色器
│   └── basic.frag    # 片段着色器
├── external/         # 外部依赖库 (需要手动下载)
└── CMakeLists.txt    # CMake构建配置
```

## 环境配置步骤

### 1. 安装必需软件

- **Visual Studio 2022** (Community版即可) - 包含C++桌面开发工具
- **CMake** (3.15+) - [下载地址](https://cmake.org/download/)
- **Git** - 用于克隆依赖库

### 2. 下载依赖库

在 `external/` 目录下克隆以下库：

```powershell
cd external

# GLFW (窗口管理库)
git clone https://github.com/glfw/glfw.git
cd glfw
git checkout 3.3.8
cd ..

# GLM (数学库)
git clone https://github.com/g-truc/glm.git
cd glm
git checkout 0.9.9.8
cd ..

# GLAD (OpenGL加载器)
# 访问 https://glad.dav1d.de/
# 配置: Language=C/C++, API gl=Version 3.3, Profile=Core
# 点击 GENERATE，下载zip文件
# 解压后将 include/ 和 src/ 文件夹放入 external/glad/
```

### 3. 生成Visual Studio项目

在项目根目录打开PowerShell：

```powershell
mkdir build
cd build
cmake .. -G "Visual Studio 17 2022" -A x64
```

### 4. 编译运行

方法一：命令行编译
```powershell
cmake --build . --config Release
./bin/Release/CollisionSimulation.exe
```

方法二：使用Visual Studio
- 打开 `build/CollisionSimulation.sln`
- 在解决方案资源管理器中右键 `CollisionSimulation` → 设为启动项目
- 按 `F5` 运行

## 当前功能

- ✅ OpenGL窗口初始化
- ✅ 基础3D渲染管线
- ✅ 相机控制系统 (WASD移动, 鼠标视角)
- ✅ Phong光照模型
- ✅ 球体几何生成

## 控制方式

- **W/A/S/D** - 相机移动
- **鼠标** - 视角旋转
- **滚轮** - 缩放
- **ESC** - 退出程序

## 下一步计划

1. **添加物理系统** - 实现刚体类和基础物理属性
2. **碰撞检测** - 实现球-球和球-平面碰撞检测
3. **物理响应** - 计算碰撞后的速度变化
4. **场景管理** - 添加多个物体和地面

## 学习资源

- [LearnOpenGL中文版](https://learnopengl-cn.github.io/)
- [GAMES101-现代计算机图形学入门](https://www.bilibili.com/video/BV1X7411F744)
- [Game Physics Engine Development](https://www.amazon.com/Game-Physics-Engine-Development-Commercial-Grade/dp/0123819768)

## 常见问题

**Q: 编译时提示找不到GLAD？**  
A: 确保从 https://glad.dav1d.de/ 下载了GLAD并正确放置在 `external/glad/` 目录

**Q: 窗口是黑屏？**  
A: 检查 `shaders/` 目录是否被正确复制到 `build/bin/Release/` 或 `build/bin/Debug/` 目录下

**Q: 提示OpenGL版本不支持？**  
A: 确保显卡驱动是最新的，或尝试降低OpenGL版本到3.0
