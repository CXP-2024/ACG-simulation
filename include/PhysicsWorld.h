#ifndef PHYSICSWORLD_H
#define PHYSICSWORLD_H

#include <vector>
#include <glm/glm.hpp>
#include "RigidBody.h"
#include "CollisionDetector.h"

// physics world managing all rigid bodies and their interactions
class PhysicsWorld
{
public:
	glm::vec3 gravity;						 // gravity acceleration
	float groundY;								 // ground height
	std::vector<RigidBody> bodies; // all rigid bodies

	PhysicsWorld(glm::vec3 g = glm::vec3(0.0f, -9.8f, 0.0f), float ground = 0.0f)
			: gravity(g), groundY(ground)
	{
	}

	// add rigid body to the world
	void addBody(const RigidBody &body)
	{
		bodies.push_back(body);
	}

	// update physics world
	void update(float deltaTime)
	{
		// 1. apply gravity
		for (auto &body : bodies)
		{
			body.applyForce(gravity * body.mass);
		}

		// 2. update all bodies
		for (auto &body : bodies)
		{
			body.update(deltaTime);
		}

		// 3. collision detection and response

		// sphere-ground collision
		for (auto &body : bodies)
		{
			if (CollisionDetector::checkSphereGround(body, groundY))
			{
				CollisionDetector::resolveSphereGround(body, groundY);
			}
		}

		// sphere-sphere collision
		for (size_t i = 0; i < bodies.size(); i++)
		{
			for (size_t j = i + 1; j < bodies.size(); j++)
			{
				if (CollisionDetector::checkSphereSphere(bodies[i], bodies[j]))
				{
					CollisionDetector::resolveSphereSphere(bodies[i], bodies[j]);
				}
			}
		}
	}

	// clear all bodies
	void clear()
	{
		bodies.clear();
	}
};

#endif
