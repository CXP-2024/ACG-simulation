import bpy
import os

# ========== 可调整的参数 ==========

# 渲染范围
START_FRAME = 800        # 开始帧数（改这里）
END_FRAME = 870       # 结束帧数（改这里，可以改成总帧数）

# 缩放参数
SCALE_FACTOR = 0.2    # 场景缩放比例（1.0=原大小, 0.5=缩小一半, 2.0=放大两倍）

# 输出参数 - 改为绝对路径，避免工作目录问题
OUTPUT_PATH = r"C:\Users\Furina\Documents\sector2-autumn\Advanced Computer Graphics\ACG-Project\output.mp4"

RESOLUTION_X = 1920    # 分辨率宽
RESOLUTION_Y = 1080    # 分辨率高
FPS = 60               # 帧率

# 渲染器设置
RENDER_ENGINE = 'CYCLES'    # 'CYCLES' 或 'BLENDER_EEVEE'
SAMPLES = 128              # Cycles采样数（值越大画质越好但渲染越慢）

# ========== 执行渲染 ==========

# 确保输出目录存在
output_dir = os.path.dirname(OUTPUT_PATH)
if output_dir and not os.path.exists(output_dir):
    os.makedirs(output_dir, exist_ok=True)
    print(f"创建输出目录: {output_dir}")

# 设置帧范围
bpy.context.scene.frame_start = START_FRAME
bpy.context.scene.frame_end = END_FRAME

# 设置缩放（缩放所有物体）
if SCALE_FACTOR != 1.0:
    for obj in bpy.context.scene.objects:
        obj.scale = (SCALE_FACTOR, SCALE_FACTOR, SCALE_FACTOR)  

# 设置渲染参数
bpy.context.scene.render.engine = RENDER_ENGINE
bpy.context.scene.render.filepath = OUTPUT_PATH
bpy.context.scene.render.resolution_x = RESOLUTION_X
bpy.context.scene.render.resolution_y = RESOLUTION_Y
bpy.context.scene.render.fps = FPS

# 如果使用 Cycles 渲染器，设置采样数
if RENDER_ENGINE == 'CYCLES':
    bpy.context.scene.cycles.samples = SAMPLES

print(f"========== 开始渲染 ==========")
print(f"帧数范围: {START_FRAME} - {END_FRAME}")
print(f"分辨率: {RESOLUTION_X}x{RESOLUTION_Y}")
print(f"缩放比例: {SCALE_FACTOR}")
print(f"输出文件: {OUTPUT_PATH}")
print(f"========== 渲染中... ==========")

# 渲染动画
bpy.ops.render.render(animation=True)

print(f"========== 渲染完成！==========")
print(f"视频已保存到: {OUTPUT_PATH}")