#ifndef GEOMETRY_H
#define GEOMETRY_H

#include <glad/glad.h>
#include <vector>
#include <glm/glm.hpp>

// 几何体生成工具类
class Geometry
{
public:
	// 创建球体网格
	static unsigned int createSphere(float radius, int sectorCount, int stackCount)
	{
		std::vector<float> vertices;
		std::vector<unsigned int> indices;

		float sectorStep = 2 * glm::pi<float>() / sectorCount;
		float stackStep = glm::pi<float>() / stackCount;

		for (int i = 0; i <= stackCount; ++i)
		{
			float stackAngle = glm::pi<float>() / 2 - i * stackStep;
			float xy = radius * cosf(stackAngle);
			float z = radius * sinf(stackAngle);

			for (int j = 0; j <= sectorCount; ++j)
			{
				float sectorAngle = j * sectorStep;
				float x = xy * cosf(sectorAngle);
				float y = xy * sinf(sectorAngle);

				// Position
				vertices.push_back(x);
				vertices.push_back(y);
				vertices.push_back(z);

				// Normal
				float nx = x / radius;
				float ny = y / radius;
				float nz = z / radius;
				vertices.push_back(nx);
				vertices.push_back(ny);
				vertices.push_back(nz);
			}
		}

		for (int i = 0; i < stackCount; ++i)
		{
			int k1 = i * (sectorCount + 1);
			int k2 = k1 + sectorCount + 1;

			for (int j = 0; j < sectorCount; ++j, ++k1, ++k2)
			{
				if (i != 0)
				{
					indices.push_back(k1);
					indices.push_back(k2);
					indices.push_back(k1 + 1);
				}

				if (i != (stackCount - 1))
				{
					indices.push_back(k1 + 1);
					indices.push_back(k2);
					indices.push_back(k2 + 1);
				}
			}
		}

		return createVAO(vertices, indices);
	}

	// 创建地面网格
	static unsigned int createGroundGrid(float size, int divisions)
	{
		std::vector<float> vertices;
		std::vector<unsigned int> indices;

		float halfSize = size / 2.0f;
		float step = size / divisions;

		// 沿X轴的线条
		for (int i = 0; i <= divisions; i++)
		{
			float z = -halfSize + i * step;

			vertices.push_back(-halfSize);
			vertices.push_back(0.0f);
			vertices.push_back(z);
			vertices.push_back(0.0f);
			vertices.push_back(1.0f);
			vertices.push_back(0.0f);

			vertices.push_back(halfSize);
			vertices.push_back(0.0f);
			vertices.push_back(z);
			vertices.push_back(0.0f);
			vertices.push_back(1.0f);
			vertices.push_back(0.0f);
		}

		// 沿Z轴的线条
		for (int i = 0; i <= divisions; i++)
		{
			float x = -halfSize + i * step;

			vertices.push_back(x);
			vertices.push_back(0.0f);
			vertices.push_back(-halfSize);
			vertices.push_back(0.0f);
			vertices.push_back(1.0f);
			vertices.push_back(0.0f);

			vertices.push_back(x);
			vertices.push_back(0.0f);
			vertices.push_back(halfSize);
			vertices.push_back(0.0f);
			vertices.push_back(1.0f);
			vertices.push_back(0.0f);
		}

		for (unsigned int i = 0; i < (divisions + 1) * 4; i++)
		{
			indices.push_back(i);
		}

		return createVAO(vertices, indices);
	}

private:
	// 创建VAO的通用方法
	static unsigned int createVAO(const std::vector<float> &vertices,
																const std::vector<unsigned int> &indices)
	{
		unsigned int VBO, VAO, EBO;
		glGenVertexArrays(1, &VAO);
		glGenBuffers(1, &VBO);
		glGenBuffers(1, &EBO);

		glBindVertexArray(VAO);

		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float),
								 vertices.data(), GL_STATIC_DRAW);

		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int),
								 indices.data(), GL_STATIC_DRAW);

		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)0);
		glEnableVertexAttribArray(0);
		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float),
													(void *)(3 * sizeof(float)));
		glEnableVertexAttribArray(1);

		glBindVertexArray(0);

		return VAO;
	}
};

#endif
