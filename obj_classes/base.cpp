#include "base.h"
#include <common/shader.h>
#include <common/texture.h>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

using namespace glm;
using namespace std;

Base::Base() {

	texture_diffuse = loadBMP("base/tower_diffuse.bmp");

	numberOfDrawables = 2;
	my_objs = (Drawable**)malloc(sizeof(Drawable*) * numberOfDrawables);
	if (my_objs)
	{
		my_objs[0] = new Drawable("base/tower.obj");
		my_objs[1] = new Drawable("base/tower_glass.obj");
	}
	else
	{
		cout << "Problem with object files in base" << endl;
	}

	specular = (vec3*)malloc(sizeof(vec3) * numberOfDrawables);
	if (specular)
	{
		specular[0] = vec3(0.1f, 0.1f, 0.1f);
		specular[1] = vec3(1.0f, 1.0f, 1.0f);
	}
	else
	{
		cout << "Problem with specular in base" << endl;
	}

	shininess = (float*)malloc(sizeof(float) * numberOfDrawables);
	if (shininess)
	{
		shininess[0] = 96.078431f;
		shininess[1] = 96.078431f;
	}
	else
	{
		cout << "Problem with shininess in base" << endl;
	}

	translateFactor = vec3(0.0f, -1.0f, 0.0f);
	rotationFactor = 0.0f;
	rotationAxe = vec3(0.0f, 1.0f, 0.0f);
	scaleFactor = vec3(0.3f, 0.3f, 0.3f);

	modelMatrix = (mat4*)malloc(sizeof(mat4) * numberOfDrawables);
	if (modelMatrix)
	{
		modelMatrix[0] = translate(mat4(1), translateFactor) * rotate(mat4(1.0f), rotationFactor, rotationAxe) * scale(mat4(1), scaleFactor);
		modelMatrix[1] = translate(mat4(1), translateFactor) * rotate(mat4(1.0f), rotationFactor, rotationAxe) * scale(mat4(1), scaleFactor);
	}
	else
	{
		cout << "Problem with modelMatrix in base" << endl;
	}
}