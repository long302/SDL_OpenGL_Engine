#include"GlobalFile.h"
#ifndef MOUSE_H
#define MOUSE_H
class Mouse
{
	Uint32 state{};
public:
	float m_x{};
	float m_y{};
	float pre_m_x{};
	float pre_m_y{};

	Mouse() { state = SDL_GetMouseState(&m_x, &m_y); }
	~Mouse() {};

	Uint32 Get_state() { return state; }
	void Update() 
	{
		pre_m_x = m_x;
		pre_m_y = m_y; 
		state = SDL_GetMouseState(&m_x, &m_y);
	}
};
extern Mouse mouse;
#endif // !MOUSE_H
