#ifndef SIMULATION_H
#define SIMULATION_H

#include "Renderer.h"

// 模拟基类 - 所有模拟类型的抽象接口
class Simulation
{
public:
	virtual ~Simulation() {}

	// 初始化场景
	virtual void setup() = 0;

	// 更新物理/逻辑
	virtual void update(float deltaTime) = 0;

	// 渲染场景
	virtual void render(Renderer &renderer) = 0;

	// 重置场景
	virtual void reset() = 0;

	// 处理输入（可选）
	virtual void processInput(int key, int action) {}
};

#endif
