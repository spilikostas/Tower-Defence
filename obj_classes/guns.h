#pragma once
#include <common/model.h>
#include "gun.h"
#include "myOBJDraw.h"

using namespace glm;

#define NUMBER_OF_GUNS 6

class Guns : virtual public MyOBJDraw
{
public:

	Guns();

	Drawable* gun_barrel;
	Drawable* gun_body;

	Gun* guns[NUMBER_OF_GUNS];

	vec3 specular;
	float shininess;

	void draw_obj(mat4, mat4, GLuint, int, bool);
	void free_obj();

private:
	void draw_gun_body(GLuint, bool);
	void draw_gun_barrel(GLuint, bool);
	void create_guns();
};

