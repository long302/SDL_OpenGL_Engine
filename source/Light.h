#include"LCamera.h"

#ifndef LIGHT_H
#define LIGHT_H
class Light
{
private:
	 glm::vec3 pos{};
	 glm::vec3 pow{};
	 glm::mat4 model{};
	 glm::mat4 view{};
	 glm::mat4 projection{};

	 unsigned int mesh{};
	 unsigned int VBO{};
	 unsigned int EBO{};
	 unsigned int programShader{};
	 unsigned int id_view{};
	 unsigned int id_model{};
	 unsigned int id_projection{};
	 unsigned int id_lPow{};

	 float* vertex{ nullptr };
	 unsigned int* element{ nullptr };

	 int num_ver{0};
	 int num_tri{ 0 };

public:
	Light();
	~Light();
	glm::vec3 Get_pow() { return pow; }
	glm::vec3 Get_pos() { return pos; }
	void Set_pos(const glm::vec3& t_pos) { pos = t_pos; }
	void Set_up_object();
	void Update_vertex();
	void In_loop();
};
extern std::vector<std::shared_ptr<Light>> lights;
#endif // !LIGHT_H
