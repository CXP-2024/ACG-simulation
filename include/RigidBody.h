#ifndef RIGIDBODY_H
#define RIGIDBODY_H

#include <glm/glm.hpp>

// rigid body class representing a physical object
class RigidBody
{
public:
	// physical properties
	glm::vec3 position;			// position
	glm::vec3 velocity;			// velocity
	glm::vec3 acceleration; // acceleration

	float mass;				 // mass
	float radius;			 // radius (sphere collider)
	float restitution; // restitution coefficient (0=perfectly inelastic, 1=perfectly elastic)
	// rendering properties
	glm::vec3 color; // color

	// constructor
	RigidBody(glm::vec3 pos = glm::vec3(0.0f),
						float r = 1.0f,
						float m = 1.0f,
						glm::vec3 col = glm::vec3(0.8f, 0.3f, 0.3f))
			: position(pos),
				radius(r),
				mass(m),
				color(col),
				velocity(glm::vec3(0.0f)),
				acceleration(glm::vec3(0.0f)),
				restitution(0.8f) // default restitution coefficient
	{
	}

	// apply force (F = ma, so a = F/m)
	void applyForce(const glm::vec3 &force)
	{
		acceleration += force / mass;
	}

	// update physics state (Euler integration)
	void update(float deltaTime)
	{
		// v = v + a * dt
		velocity += acceleration * deltaTime;

		// p = p + v * dt
		position += velocity * deltaTime;

		// reset acceleration (recalculate each frame)
		acceleration = glm::vec3(0.0f);
	}

	// get inverse mass (used for collision calculations)
	float getInverseMass() const
	{
		return (mass > 0.0f) ? (1.0f / mass) : 0.0f;
	}
};

#endif
