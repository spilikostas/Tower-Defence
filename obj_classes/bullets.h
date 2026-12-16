#pragma once
#include <common/model.h>
#include "myOBJDraw.h"
#include "bullet.h"
#include <list>

using namespace glm;
using namespace std;

class Bullets : virtual public MyOBJDraw
{
public:

	Bullets();

	Drawable* rocket;

	vec3 specular_rocket;
	float shininess_rocket;

	static list<Bullet*> bullets;

	void draw_obj(mat4, mat4, GLuint, int, bool);
	void free_obj();

private:
	void draw_bullets(GLuint);
};
