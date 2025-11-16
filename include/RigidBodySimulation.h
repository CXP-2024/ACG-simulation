#ifndef RIGIDBODYSIMULATION_H
#define RIGIDBODYSIMULATION_H

#include "Simulation.h"
#include "PhysicsWorld.h"
#include "Geometry.h"
#include <GLFW/glfw3.h>

// 刚体模拟场景
class RigidBodySimulation : public Simulation
{
private:
	PhysicsWorld physicsWorld;
	unsigned int sphereVAO;
	unsigned int groundVAO;
	int sphereIndexCount;
	int groundIndexCount;

public:
	RigidBodySimulation()
			: physicsWorld(glm::vec3(0.0f, -9.8f, 0.0f), 0.0f)
	{
	}

	void setup() override
	{
		// 创建几何体
		sphereVAO = Geometry::createSphere(1.0f, 36, 18);
		sphereIndexCount = 36 * 18 * 6;

		groundVAO = Geometry::createGroundGrid(20.0f, 20);
		groundIndexCount = 20 * 4 + 4;

		// 添加初始刚体
		reset();
	}

	void update(float deltaTime) override
	{
		physicsWorld.update(deltaTime);
	}

	void render(Renderer &renderer) override
	{
		renderer.beginFrame();

		// 绘制地面
		renderer.drawGroundGrid(groundVAO, glm::vec3(0.3f, 0.3f, 0.3f), groundIndexCount);

		// 绘制所有刚体
		for (const auto &body : physicsWorld.bodies)
		{
			renderer.drawSphere(sphereVAO, body.position, body.radius,
													body.color, sphereIndexCount);
		}
	}

	void reset() override
	{
		physicsWorld.clear();

		// 添加初始球体
		physicsWorld.addBody(RigidBody(glm::vec3(-3.0f, 8.0f, 0.0f), 1.0f, 1.0f,
																	 glm::vec3(0.8f, 0.3f, 0.3f)));
		physicsWorld.addBody(RigidBody(glm::vec3(0.0f, 12.0f, 0.0f), 0.8f, 0.8f,
																	 glm::vec3(0.3f, 0.8f, 0.3f)));
		physicsWorld.addBody(RigidBody(glm::vec3(3.0f, 6.0f, 0.0f), 1.2f, 1.5f,
																	 glm::vec3(0.3f, 0.3f, 0.8f)));
		physicsWorld.addBody(RigidBody(glm::vec3(1.5f, 15.0f, 2.0f), 0.6f, 0.5f,
																	 glm::vec3(0.9f, 0.7f, 0.2f)));
	}

	void processInput(int key, int action) override
	{
		// 按R键重置
		if (key == GLFW_KEY_R && action == GLFW_PRESS)
		{
			reset();
		}

		// 按空格键添加随机球体
		if (key == GLFW_KEY_SPACE && action == GLFW_PRESS)
		{
			float x = (rand() % 100 - 50) / 10.0f;
			float y = 10.0f + (rand() % 100) / 10.0f;
			float z = (rand() % 100 - 50) / 10.0f;
			float r = 0.5f + (rand() % 10) / 10.0f;
			float m = r * r * r;

			glm::vec3 color(
					(rand() % 100) / 100.0f,
					(rand() % 100) / 100.0f,
					(rand() % 100) / 100.0f);

			physicsWorld.addBody(RigidBody(glm::vec3(x, y, z), r, m, color));
		}
	}
};

#endif
