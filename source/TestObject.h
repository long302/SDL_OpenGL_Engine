#include"Light.h"
#ifndef TEST_OBJECT_H
#define TEST_OBJECT_H
class TestObject
{
public:
	//static var
	static int id;
	static glm::vec3 pre_pos;
	//gl attribution 
	glm::vec3 pos{};
	glm::vec3 ambColor{};
	glm::mat4 model{ 1.0 };
	glm::mat4 view{ 1.0 };
	glm::mat4 projection{ 1.0 };
	//buffer location (Main system core)
	unsigned int programShader{};
	unsigned int mesh{};
	unsigned int VBO{};
	unsigned int EBO{};
	unsigned int* Texture{};

	//uniform location (variable)
	unsigned int id_model{};
	unsigned int id_view{};
	unsigned int id_projection{};
	unsigned int id_lPow{};
	unsigned int id_lPos{};
	unsigned int id_cPos{};
	unsigned int id_ambColor{};

	//object attribute
	float angle_x{};
	float angle_y{};
	float angle_z{};

	float sensitivity{ 0.15f };
	float* m_vertical{ nullptr };
	int num_ver{};
	int* m_element{ nullptr };
	int num_e{};

	//state
	bool around{ false };
	TestObject();
	~TestObject();

	void Set_pos(const glm::vec3& new_pos)
	{
		this->pos = new_pos;
	}
	void Set_up_object();
	void Turn_around();
	void Update_vertical();
	void In_loop();
};

inline int TestObject::id = 0;
inline glm::vec3 TestObject::pre_pos = {0.0f,0.0f,0.0f};
#endif // !TEST_OBJECT_H


