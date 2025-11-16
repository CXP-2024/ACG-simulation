#ifndef COLLISIONDETECTOR_H
#define COLLISIONDETECTOR_H

#include <glm/glm.hpp>
#include "RigidBody.h"

// 碰撞检测和响应
class CollisionDetector
{
public:
	// 球-球碰撞检测
	static bool checkSphereSphere(const RigidBody &a, const RigidBody &b)
	{
		float distance = glm::length(a.position - b.position);
		return distance < (a.radius + b.radius);
	}

	// 球-球碰撞响应（弹性碰撞）
	static void resolveSphereSphere(RigidBody &a, RigidBody &b)
	{
		glm::vec3 normal = glm::normalize(b.position - a.position);
		glm::vec3 relativeVel = a.velocity - b.velocity;

		// 相对速度在法线方向的分量
		float velAlongNormal = glm::dot(relativeVel, normal);

		// 如果物体正在分离，不处理
		if (velAlongNormal > 0)
			return;

		// 计算弹性系数（取两者较小值）
		float e = glm::min(a.restitution, b.restitution);

		// 计算冲量大小
		float j = -(1.0f + e) * velAlongNormal;
		j /= (a.getInverseMass() + b.getInverseMass());

		// 应用冲量
		glm::vec3 impulse = j * normal;
		a.velocity += impulse * a.getInverseMass();
		b.velocity -= impulse * b.getInverseMass();

		// 分离物体（避免重叠）
		float overlap = (a.radius + b.radius) - glm::length(b.position - a.position);
		if (overlap > 0)
		{
			glm::vec3 separation = normal * (overlap * 0.5f);
			a.position -= separation;
			b.position += separation;
		}
	}

	// 球-平面碰撞检测（地面）
	static bool checkSphereGround(const RigidBody &sphere, float groundY)
	{
		return (sphere.position.y - sphere.radius) < groundY;
	}

	// 球-平面碰撞响应
	static void resolveSphereGround(RigidBody &sphere, float groundY)
	{
		// 修正位置
		sphere.position.y = groundY + sphere.radius;

		// 反转垂直速度并应用弹性系数
		if (sphere.velocity.y < 0)
		{
			sphere.velocity.y = -sphere.velocity.y * sphere.restitution;

			// 如果速度很小，停止弹跳
			if (glm::abs(sphere.velocity.y) < 0.1f)
			{
				sphere.velocity.y = 0.0f;
			}
		}
	}
};

#endif
