#include "plane.h"
#include <common/shader.h>
#include <common/texture.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

using namespace glm;
using namespace std;

Plane::Plane() {

	texture_diffuse = loadBMP("plane/grass.bmp");

	numberOfDrawables = 1;
	my_objs = (Drawable**)malloc(sizeof(Drawable*) * numberOfDrawables);
	if (my_objs)
	{
		my_objs[0] = new Drawable("plane/plane.obj");
	}
	else
	{
		cout << "Problem with object files in plane" << endl;
	}

	specular = (vec3*)malloc(sizeof(vec3) * numberOfDrawables);
	if (specular)
	{
		specular[0] = vec3(0.1f, 0.1f, 0.1f);
	}
	else
	{
		cout << "Problem with specular in plane" << endl;
	}

	shininess = (float*)malloc(sizeof(float) * numberOfDrawables);
	if (shininess)
	{
		shininess[0] = 100.0f;
	}
	else
	{
		cout << "Problem with shininess in plane" << endl;
	}

	translateFactor = vec3(0.0f, 0.0f, 0.0f);
	rotationFactor = 0.0f;
	rotationAxe = vec3(0.0f, 1.0f, 0.0f);
	scaleFactor = vec3(1.0f, 1.0f, 1.0f);

	modelMatrix = (mat4*)malloc(sizeof(mat4) * numberOfDrawables);
	if (modelMatrix)
	{
		modelMatrix[0] = translate(mat4(1), translateFactor) * rotate(mat4(1.0f), rotationFactor, rotationAxe) * scale(mat4(1), scaleFactor);
	}
	else
	{
		cout << "Problem with modelMatrix in plane" << endl;
	}
}

// plane.vertexshader
/*

#version 330 core

// input vertex and UV coordinates, different for all executions of this shader
layout(location = 0) in vec3 plane_vertexPosition_modelspace;
layout(location = 2) in vec2 plane_vertexUV;

// model view projection matrix
uniform mat4 VP;
uniform mat4 M;

out vec2 plane_UV;

void main()
{

    gl_Position = VP * M * vec4(plane_vertexPosition_modelspace, 1.0);

    plane_UV = plane_vertexUV;

}

*/

// plane.fragmentshader
/*

#version 330 core

in vec2 plane_UV;

// output data
out vec4 color;

uniform sampler2D plane_textureSampler;

void main()
{
    //color = vec4(1.0f, 0.0f, 0.0f, 1.0f);

    vec4 main_texture = vec4(texture(plane_textureSampler, plane_UV).rgb, 1.0f);
    color = main_texture;
}

*/