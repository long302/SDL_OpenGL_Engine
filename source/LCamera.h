#include"GlobalFile.h"
#include"Data.h"

#ifndef LCAMERA_H
#define LCAMERA_H
class LCamera
{
public:
	 
	float angle_x{};
	float ref_angle_x{};
	float angle_y{};
	float ref_angle_y{};
	float angle_z{};
	float ref_angle_z{};
	bool type{0};
	glm::vec3 pos{};
	glm::vec3 target{};
	glm::vec3 up{};
	glm::mat4 combined_mat{};
	LCamera() ;
	~LCamera() {};
	
	void Update();
	
};
extern LCamera camera;
#endif // !CAMERA_H

