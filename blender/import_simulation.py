"""
Blender导入脚本 - 从JSON文件导入物理模拟数据并创建动画
使用方法：
1. 打开Blender
2. Scripting标签页 -> 打开此脚本
3. 修改JSON_FILE_PATH为你的simulation_export.json路径
4. 点击运行脚本
5. 播放动画或渲染视频
"""

import bpy
import json
import os

# ========== 配置 ==========
JSON_FILE_PATH = "C:/Users/Furina/Documents/sector2-autumn/Advanced Computer Graphics/ACG-Project/simulation_export.json"
FPS = 60  # 帧率

# ========== 清理场景 ==========
def clear_scene():
    """删除所有网格物体"""
    bpy.ops.object.select_all(action='SELECT')
    bpy.ops.object.delete(use_global=False)
    
    # 清理数据
    for mesh in bpy.data.meshes:
        bpy.data.meshes.remove(mesh)
    for material in bpy.data.materials:
        bpy.data.materials.remove(material)

# ========== 创建材质 ==========
def create_material(name, color):
    """创建PBR材质"""
    mat = bpy.data.materials.new(name=name)
    mat.use_nodes = True
    nodes = mat.node_tree.nodes
    
    # 清除默认节点
    nodes.clear()
    
    # 创建节点
    node_bsdf = nodes.new('ShaderNodeBsdfPrincipled')
    node_output = nodes.new('ShaderNodeOutputMaterial')
    
    # 设置颜色
    node_bsdf.inputs['Base Color'].default_value = (*color, 1.0)
    node_bsdf.inputs['Metallic'].default_value = 0.2
    node_bsdf.inputs['Roughness'].default_value = 0.3
    
    # 连接节点
    mat.node_tree.links.new(node_bsdf.outputs['BSDF'], node_output.inputs['Surface'])
    
    return mat

# ========== 创建地面 ==========
def create_ground():
    """创建地面平面"""
    bpy.ops.mesh.primitive_plane_add(size=20, location=(0, 0, 0))
    ground = bpy.context.active_object
    ground.name = "Ground"
    
    # 创建地面材质
    mat = create_material("GroundMaterial", (0.3, 0.3, 0.3))
    ground.data.materials.append(mat)
    
    return ground

# ========== 设置灯光和相机 ==========
def setup_lighting_camera():
    """设置三点照明和相机"""
    # 主光源
    bpy.ops.object.light_add(type='SUN', location=(5, -5, 10))
    sun = bpy.context.active_object
    sun.data.energy = 2.0
    sun.rotation_euler = (0.8, 0, 0.5)
    
    # 环境光
    bpy.context.scene.world.use_nodes = True
    world_nodes = bpy.context.scene.world.node_tree.nodes
    world_nodes['Background'].inputs['Strength'].default_value = 0.3
    
    # 相机
    bpy.ops.object.camera_add(location=(10, -10, 8))
    camera = bpy.context.active_object
    camera.rotation_euler = (1.1, 0, 0.8)
    bpy.context.scene.camera = camera

# ========== 加载模拟数据 ==========
def load_simulation_data(json_path):
    """从JSON文件加载模拟数据"""
    if not os.path.exists(json_path):
        print(f"错误：找不到文件 {json_path}")
        return None
    
    with open(json_path, 'r') as f:
        data = json.load(f)
    
    print(f"加载了 {data['metadata']['totalFrames']} 帧数据")
    return data

# ========== 创建球体动画 ==========
def create_animated_spheres(data):
    """根据数据创建动画球体 - 支持动态添加球体"""
    frames = data['frames']
    if not frames:
        print("没有数据帧")
        return
    
    # 第一步：扫描所有帧，找出所有出现过的球体
    all_spheres_info = {}  # {id: {radius, color, first_frame}}
    
    for frame_idx, frame in enumerate(frames):
        for obj_data in frame['objects']:
            obj_id = obj_data['id']
            if obj_id not in all_spheres_info:
                all_spheres_info[obj_id] = {
                    'radius': obj_data['radius'],
                    'color': obj_data['color'],
                    'first_frame': frame_idx
                }
    
    print(f"找到 {len(all_spheres_info)} 个不同的球体")
    
    # 第二步：为所有球体创建Blender对象
    spheres = {}  # {id: blender_object}
    
    for obj_id, info in all_spheres_info.items():
        # 创建球体
        bpy.ops.mesh.primitive_uv_sphere_add(radius=info['radius'], location=(0, 0, 0))
        sphere = bpy.context.active_object
        sphere.name = f"Sphere_{obj_id}"
        
        # 创建并应用材质
        mat = create_material(f"SphereMaterial_{obj_id}", info['color'])
        sphere.data.materials.append(mat)
        
        # 平滑着色
        bpy.ops.object.shade_smooth()
        
        spheres[obj_id] = sphere
    
    # 设置动画范围
    bpy.context.scene.frame_start = 0
    bpy.context.scene.frame_end = len(frames) - 1
    bpy.context.scene.render.fps = FPS
    
    # 第三步：为每一帧设置关键帧
    for frame_idx, frame in enumerate(frames):
        bpy.context.scene.frame_set(frame_idx)
        
        # 当前帧存在的球体ID集合
        current_ids = {obj['id'] for obj in frame['objects']}
        
        for obj_data in frame['objects']:
            obj_id = obj_data['id']
            position = obj_data['position']
            
            # Blender使用Z轴向上，需要转换坐标（Y和Z交换）
            sphere = spheres[obj_id]
            sphere.location = (position[0], position[2], position[1])
            sphere.keyframe_insert(data_path="location", frame=frame_idx)
            
            # 如果这是球体第一次出现，设置可见性关键帧
            if frame_idx == all_spheres_info[obj_id]['first_frame']:
                # 在出现前一帧设置为隐藏
                if frame_idx > 0:
                    bpy.context.scene.frame_set(frame_idx - 1)
                    sphere.hide_viewport = True
                    sphere.hide_render = True
                    sphere.keyframe_insert(data_path="hide_viewport", frame=frame_idx - 1)
                    sphere.keyframe_insert(data_path="hide_render", frame=frame_idx - 1)
                
                # 当前帧设置为可见
                bpy.context.scene.frame_set(frame_idx)
                sphere.hide_viewport = False
                sphere.hide_render = False
                sphere.keyframe_insert(data_path="hide_viewport", frame=frame_idx)
                sphere.keyframe_insert(data_path="hide_render", frame=frame_idx)
    
    print(f"创建了 {len(spheres)} 个动画球体（包括后续添加的球体）")

# ========== 主函数 ==========
def main():
    print("========== 开始导入模拟数据 ==========")
    
    # 清理场景
    clear_scene()
    
    # 加载数据
    data = load_simulation_data(JSON_FILE_PATH)
    if not data:
        return
    
    # 创建场景元素
    create_ground()
    setup_lighting_camera()
    create_animated_spheres(data)
    
    # 设置渲染参数
    bpy.context.scene.render.engine = 'CYCLES'  # 使用Cycles渲染器
    bpy.context.scene.cycles.samples = 128  # 采样数
    bpy.context.scene.render.resolution_x = 1920
    bpy.context.scene.render.resolution_y = 1080
    
    print("========== 导入完成！==========")
    print("提示：")
    print("  - 按空格键播放动画")
    print("  - Render -> Render Animation 渲染视频")
    print("  - 在Output Properties中设置输出路径和格式（推荐FFmpeg video）")

# 运行主函数
if __name__ == "__main__":
    main()
