#ifndef SIMULATIONEXPORTER_H
#define SIMULATIONEXPORTER_H

#include <fstream>
#include <string>
#include <vector>
#include <glm/glm.hpp>
#include "RigidBody.h"

// 模拟数据导出器 - 导出为JSON格式供Blender使用
class SimulationExporter
{
private:
	std::ofstream file;
	std::string filename;
	int frameCount;
	bool isFirstFrame;

public:
	SimulationExporter(const std::string &outputFile)
			: filename(outputFile), frameCount(0), isFirstFrame(true)
	{
	}

	// 开始导出会话
	void begin()
	{
		file.open(filename);
		if (!file.is_open())
		{
			std::cerr << "Failed to open export file: " << filename << std::endl;
			return;
		}

		file << "{\n";
		file << "  \"frames\": [\n";
		frameCount = 0;
		isFirstFrame = true;
	}

	// 导出一帧数据
	void exportFrame(const std::vector<RigidBody> &bodies, float time)
	{
		if (!file.is_open())
			return;

		if (!isFirstFrame)
		{
			file << ",\n";
		}
		isFirstFrame = false;

		file << "    {\n";
		file << "      \"frameNumber\": " << frameCount << ",\n";
		file << "      \"time\": " << time << ",\n";
		file << "      \"objects\": [\n";

		for (size_t i = 0; i < bodies.size(); i++)
		{
			const auto &body = bodies[i];

			file << "        {\n";
			file << "          \"id\": " << i << ",\n";
			file << "          \"position\": ["
					 << body.position.x << ", "
					 << body.position.y << ", "
					 << body.position.z << "],\n";
			file << "          \"radius\": " << body.radius << ",\n";
			file << "          \"color\": ["
					 << body.color.r << ", "
					 << body.color.g << ", "
					 << body.color.b << "]\n";
			file << "        }";

			if (i < bodies.size() - 1)
			{
				file << ",";
			}
			file << "\n";
		}

		file << "      ]\n";
		file << "    }";

		frameCount++;
	}

	// 结束导出会话
	void end()
	{
		if (!file.is_open())
			return;

		file << "\n  ],\n";
		file << "  \"metadata\": {\n";
		file << "    \"totalFrames\": " << frameCount << ",\n";
		file << "    \"fps\": 60\n";
		file << "  }\n";
		file << "}\n";

		file.close();
		std::cout << "Exported " << frameCount << " frames to " << filename << std::endl;
	}

	int getFrameCount() const { return frameCount; }
};

#endif
