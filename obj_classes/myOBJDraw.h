#pragma once
#include <common/model.h>

using namespace glm;

class MyOBJDraw
{
public:

	GLuint texture_diffuse, texture_specular, texture_normal;

	Drawable** my_objs;
	int numberOfDrawables = 0;
	mat4* modelMatrix;
	vec3* specular;
	float* shininess;

	vec3 translateFactor;
	float rotationFactor;
	vec3 rotationAxe;
	vec3 scaleFactor;

	virtual void draw_obj(mat4, mat4, GLuint, int, bool);
	virtual void free_obj();

private:
	virtual void draw_part(int, GLuint, int);
};