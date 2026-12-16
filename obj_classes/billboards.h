#pragma once
#include <obj_classes/myOBJDraw.h>

class Billboards : virtual public MyOBJDraw
{
public:
	Billboards();

	int number_of_billboards;

	void draw_obj(mat4, mat4, GLuint, int, bool);

private:
	void draw_tank_health_bar(GLuint);
};

