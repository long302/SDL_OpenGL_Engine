#include"LCamera.h"
LCamera camera;
LCamera::LCamera()
{
	pos = glm::vec3(0.0f, 0.0f, 0.0f);
	up = glm::vec3(0.0f,1.0f,0.0f);
	target = glm::vec3(0.0f, 0.0f, -1.0f);
}
void LCamera::Update()
{
	angle_x += ref_angle_x;
	angle_y -= ref_angle_y;
	
// xoay x truoc, y sau 
	switch (type)
	{
	case false:
		if (angle_x > 89.0) angle_x = 89.0;
		if (angle_x < -89.0) angle_x = -89.0;
		target.x = -cos(glm::radians(angle_x)) * sin(glm::radians(angle_y));
		target.y = sin(glm::radians(angle_x));
		target.z = -cos(glm::radians(angle_x)) * cos(glm::radians(angle_y));
		break;
	case true:
		if (angle_y > 89.0) angle_x = 89.0;
		if (angle_y < -89.0) angle_x = -89.0;
		target.x = -sin(glm::radians(angle_y));
		target.y = sin(glm::radians(angle_x)) * cos(glm::radians(angle_y));
		target.z = -cos(glm::radians(angle_x)) * cos(glm::radians(angle_y));
		break;
	}
		combined_mat = glm::lookAt(pos, pos + target, up);

//
	ref_angle_x = 0.0f;
	ref_angle_y = 0.0f;
	ref_angle_z = 0.0f;

}
