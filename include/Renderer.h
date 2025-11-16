#ifndef RENDERER_H
#define RENDERER_H

#include <glad/glad.h>
#include <glm/glm.hpp>
#include "Shader.h"
#include "Camera.h"

// 渲染器类 - 管理所有渲染相关功能
class Renderer
{
public:
	Camera *camera;
	Shader *shader;
	int screenWidth;
	int screenHeight;

	Renderer(Camera *cam, Shader *shdr, int width, int height)
			: camera(cam), shader(shdr), screenWidth(width), screenHeight(height)
	{
	}

	// 开始渲染帧
	void beginFrame()
	{
		glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		shader->use();

		// 设置投影和视图矩阵
		glm::mat4 projection = glm::perspective(
				glm::radians(camera->Zoom),
				(float)screenWidth / (float)screenHeight,
				0.1f, 100.0f);
		glm::mat4 view = camera->GetViewMatrix();
		shader->setMat4("projection", projection);
		shader->setMat4("view", view);

		// 设置光照
		shader->setVec3("lightPos", glm::vec3(5.0f, 10.0f, 5.0f));
		shader->setVec3("viewPos", camera->Position);
		shader->setVec3("lightColor", glm::vec3(1.0f, 1.0f, 1.0f));
	}

	// 绘制球体
	void drawSphere(unsigned int sphereVAO, const glm::vec3 &position,
									float radius, const glm::vec3 &color, int indexCount)
	{
		glm::mat4 model = glm::mat4(1.0f);
		model = glm::translate(model, position);
		model = glm::scale(model, glm::vec3(radius));
		shader->setMat4("model", model);
		shader->setVec3("objectColor", color);

		glBindVertexArray(sphereVAO);
		glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
	}

	// 绘制地面网格
	void drawGroundGrid(unsigned int groundVAO, const glm::vec3 &color, int indexCount)
	{
		glm::mat4 model = glm::mat4(1.0f);
		shader->setMat4("model", model);
		shader->setVec3("objectColor", color);

		glBindVertexArray(groundVAO);
		glDrawElements(GL_LINES, indexCount, GL_UNSIGNED_INT, 0);
	}
};

#endif
