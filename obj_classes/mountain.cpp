#include "mountain.h"
#include <common/shader.h>
#include <common/texture.h>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

using namespace glm;
using namespace std;

Mountain::Mountain() {

	texture_diffuse = loadBMP("mountain/mountain_diffuse.bmp");

	numberOfDrawables = 1;
	my_objs = (Drawable**)malloc(sizeof(Drawable*) * numberOfDrawables);
	if (my_objs)
	{
		my_objs[0] = new Drawable("mountain/mountain.obj");
	}
	else
	{
		cout << "Problem with object files in mountain" << endl;
	}

	specular = (vec3*)malloc(sizeof(vec3) * numberOfDrawables);
	if (specular)
	{
		specular[0] = vec3(0.2f, 0.2f, 0.2f);
	}
	else
	{
		cout << "Problem with specular in mountain" << endl;
	}

	shininess = (float*)malloc(sizeof(float) * numberOfDrawables);
	if (shininess)
	{
		shininess[0] = 96.078431f;
	}
	else
	{
		cout << "Problem with shininess in mountain" << endl;
	}

	translateFactor = vec3(-60.0f, -1.05f, 60.0f);
	rotationFactor = 0.0f;
	rotationAxe = vec3(0.0f, 1.0f, 0.0f);
	scaleFactor = vec3(4.0f, 4.0f, 4.0f);

	modelMatrix = (mat4*)malloc(sizeof(mat4) * numberOfDrawables);
	if (modelMatrix)
	{
		modelMatrix[0] = translate(mat4(1), translateFactor) * rotate(mat4(1.0f), rotationFactor, rotationAxe) * scale(mat4(1), scaleFactor);
	}
	else
	{
		cout << "Problem with modelMatrix in mountain" << endl;
	}
	
}

// vertex shader instance
/*

#version 330 core

// input vertex and UV coordinates, different for all executions of this shader
layout(location = 0) in vec3 vertexPosition_modelspace;
layout(location = 1) in vec3 vertexNormal_modelspace;
layout(location = 2) in vec2 vertexUV;

out vec3 vertex_position_modelspace;
out vec3 vertex_normal_modelspace;
out vec2 vertex_UV;

// model view projection matrix
// uniforms (P, V, M)
uniform mat4 P;
uniform mat4 V;
uniform mat4 M;


out mat4 m;

void main()
{
	vec3 instance;

	if (gl_InstanceID < 10){
		instance = vertexPosition_modelspace + vec3(4 * gl_InstanceID, 0.0f, 0.0f);
	}
	else if (gl_InstanceID < 20){
		instance = vertexPosition_modelspace + vec3(4 * (gl_InstanceID-10), 0.0f, -30.0f);
	}
	else if (gl_InstanceID < 30){
		instance = vertexPosition_modelspace + vec3(0.0f, 0.0f, -4 * (gl_InstanceID-20));
	}
	else{
		instance = vertexPosition_modelspace + vec3(30.0f, 0.0f, -4 * (gl_InstanceID-30));
	}

	gl_Position = P * V * M * vec4(instance, 1.0);

	vertex_position_modelspace = vertexPosition_modelspace;
	vertex_normal_modelspace = vertexNormal_modelspace;
	vertex_UV = vertexUV;

	m = M;
}

*/
