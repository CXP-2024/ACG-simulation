# 使用工业级渲染器制作视频教程

本教程将指导你使用Blender从物理模拟中创建高质量的渲染视频。

## 📋 前置要求

1. **下载并安装Blender**
   - 官网：https://www.blender.org/download/
   - 推荐版本：Blender 3.6 或更高
   - 完全免费且开源

## 🎬 完整工作流程

### 步骤1：录制模拟数据

1. **编译项目**（如果还没编译）
   ```powershell
   cd build
   cmake --build . --config Release
   ```

2. **运行模拟程序**
   ```powershell
   .\bin\Release\CollisionSimulation.exe
   ```

3. **录制模拟**
   - 按 `R` 重置场景（可选）
   - 按 `SPACE` 添加更多球体（可选，让场景更有趣）
   - 按 `P` 开始录制 ⏺️
   - 等待模拟运行一段时间（建议5-10秒）
   - 再次按 `P` 停止录制 ⏹️
   - 终端会显示：`Exported XXX frames to simulation_export.json`

4. **验证导出文件**
   - 检查项目根目录是否有 `simulation_export.json`
   - 文件大小应该大于几KB

### 步骤2：在Blender中导入数据

1. **打开Blender**
   - 启动Blender
   - 选择 `General` 模板（或任意模板）

2. **打开脚本编辑器**
   - 顶部菜单：切换到 `Scripting` 工作区

3. **加载导入脚本**
   - 点击 `Open` 按钮（文件夹图标）
   - 浏览到：`ACG-Project/blender/import_simulation.py`
   - 打开脚本

4. **修改配置**（重要！）
   - 找到脚本顶部的 `JSON_FILE_PATH` 变量
   - 修改为你的实际路径，例如：
     ```python
     JSON_FILE_PATH = "C:/Users/Furina/Documents/sector2-autumn/Advanced Computer Graphics/ACG-Project/simulation_export.json"
     ```
   - 注意：使用正斜杠 `/` 而不是反斜杠 `\`

5. **运行脚本**
   - 点击顶部的 ▶️ 按钮（Run Script）
   - 或按快捷键 `Alt+P`
   - 控制台会显示导入进度

6. **查看结果**
   - 场景中应该出现球体和地面
   - 切换到 `Layout` 工作区查看3D视图

### 步骤3：预览动画

1. **播放动画**
   - 按空格键播放/暂停
   - 使用时间轴底部的播放控制按钮
   - 拖动时间轴查看不同帧

2. **调整相机视角**（可选）
   - 选择相机（Camera对象）
   - 按 `G` 移动，`R` 旋转
   - 或者按 `Numpad 0` 进入相机视图，使用鼠标中键调整

3. **调整材质/光照**（可选）
   - 切换到 `Shading` 工作区
   - 选择球体，修改材质节点
   - 调整光源强度和位置

### 步骤4：渲染视频

#### 方法A：快速预览（EEVEE - 实时渲染）

1. **设置渲染引擎**
   - 右侧属性面板 → `Render Properties` (相机图标)
   - Render Engine → 选择 `Eevee`

2. **渲染单帧预览**
   - 按 `F12` 渲染当前帧
   - 检查效果

3. **设置输出**
   - 属性面板 → `Output Properties` (打印机图标)
   - Output Path：设置输出路径，例如：`//renders/simulation_`
   - File Format：选择 `FFmpeg video`
   - Encoding → Container：`MPEG-4`
   - Video Codec：`H.264`

4. **渲染动画**
   - 顶部菜单：`Render` → `Render Animation`
   - 或按 `Ctrl+F12`
   - 等待渲染完成（EEVEE很快，几分钟内完成）

#### 方法B：高质量渲染（Cycles - 光线追踪）

1. **设置渲染引擎**
   - Render Engine → 选择 `Cycles`
   - Device：如果有NVIDIA GPU，选择 `GPU Compute`

2. **调整采样数**
   - Render → Samples：128-512（数值越高质量越好但越慢）
   - Viewport → Samples：32（预览用）

3. **降噪设置**
   - 勾选 `Denoising`
   - Denoiser：选择 `OptiX`（NVIDIA GPU）或 `OpenImageDenoise`

4. **其他设置同方法A**

5. **渲染动画**
   - `Render` → `Render Animation`
   - ⚠️ 注意：Cycles渲染很慢，可能需要几小时
   - 建议先渲染几帧测试效果

### 步骤5：优化和美化（进阶）

#### 添加景深效果
1. 选择相机
2. Camera Properties → Depth of Field
3. Focus Object：选择一个球体
4. F-Stop：2.8（数值越小景深越浅）

#### 添加运动模糊
1. Render Properties → Motion Blur
2. 勾选启用
3. Shutter：0.5

#### 添加HDRI环境光
1. 下载免费HDRI：https://polyhaven.com/hdris
2. Shading工作区 → World
3. 添加 Environment Texture 节点
4. 加载HDRI图片

#### 添加地面反射
1. 选择地面平面
2. Material Properties → Surface
3. Roughness：降低到0.1-0.3
4. Metallic：0.5

## 🎨 推荐的渲染设置

### 快速预览（1-2分钟）
- Engine: EEVEE
- Resolution: 1280x720
- FPS: 30

### 标准质量（5-10分钟）
- Engine: EEVEE
- Resolution: 1920x1080
- FPS: 60
- Bloom开启

### 高质量（可能需要几小时）
- Engine: Cycles
- Resolution: 1920x1080
- Samples: 256
- FPS: 60
- Denoising开启

## 📹 导出视频格式

推荐设置：
- Container: MPEG-4 (MP4)
- Video Codec: H.264
- Output Quality: High Quality
- Encoding Speed: Good

## 🔧 常见问题

**Q: 脚本运行报错找不到文件？**
A: 检查JSON_FILE_PATH路径是否正确，使用绝对路径，用正斜杠。

**Q: 球体没有动画？**
A: 确保录制了足够的帧数，检查时间轴是否有关键帧。

**Q: 渲染太慢怎么办？**
A: 使用EEVEE引擎，降低分辨率到720p，减少帧率到30fps。

**Q: 如何让视频更好看？**
A: 添加更多球体（空格键），调整相机角度，添加HDRI环境光，启用景深和运动模糊。

**Q: 如何只渲染部分帧？**
A: 在时间轴设置Frame Start和Frame End范围。

## 💡 技巧

1. **先渲染单帧测试**：按F12渲染当前帧，确认效果满意再渲染动画
2. **使用工作区**：善用Blender的不同工作区（Layout, Shading, Animation）
3. **保存文件**：在Blender中保存.blend文件，方便后续修改
4. **批量渲染**：可以在命令行使用Blender的后台渲染功能

## 📚 学习资源

- Blender官方教程：https://www.blender.org/support/tutorials/
- Blender基础教程（中文）：Bilibili搜索"Blender入门"
- 物理模拟教程：搜索"Blender Physics Simulation"

## 🎯 下一步

完成基础渲染后，你可以：
- 尝试不同的材质（金属、玻璃、发光）
- 添加粒子系统
- 使用Geometry Nodes创建程序化效果
- 导出到视频编辑软件添加音乐和字幕
