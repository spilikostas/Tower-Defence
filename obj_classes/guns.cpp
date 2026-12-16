#include "guns.h"
#include <common/shader.h>
#include <common/texture.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glfw3.h>
#include <iostream>
#include "tanks.h"

using namespace glm;
using namespace std;

Guns::Guns()
{
	texture_diffuse = loadBMP("gun/gun_texture_diffuse.bmp");

	gun_barrel = new Drawable("gun/gun_head.obj");
	gun_body = new Drawable("gun/gun_body.obj");

	// Polished Silver
	specular = vec3(0.773911f, 0.773911f, 0.773911f);
	shininess = 89.6f;

	create_guns();
}

void Guns::create_guns()
{
	guns[0] = new Gun(vec3(2.0f, -1.0f, 3.0f));
	guns[1] = new Gun(vec3(2.0f, -1.0f, 0.0f));
	guns[2] = new Gun(vec3(2.0f, -1.0f, -3.0f));

	guns[3] = new Gun(vec3(-2.0f, -1.0f, 3.0f));
	guns[4] = new Gun(vec3(-2.0f, -1.0f, 0.0f));
	guns[5] = new Gun(vec3(-2.0f, -1.0f, -3.0f));
}

void Guns::draw_obj(mat4 projectionMatrix, mat4 viewMatrix, GLuint shaderProgram, int select, bool shadow)
{
	MyOBJDraw::draw_obj(projectionMatrix, viewMatrix, shaderProgram, select, shadow);

	glUniform1f(glGetUniformLocation(shaderProgram, "gun"), true);

	draw_gun_body(shaderProgram, shadow);
	draw_gun_barrel(shaderProgram, shadow);
}

void Guns::draw_gun_body(GLuint shaderProgram, bool shadow)
{
	gun_body->bind();

	mat4 modelMatrix[NUMBER_OF_GUNS];
	for (int i = 0; i < NUMBER_OF_GUNS; i++) {
		modelMatrix[i] = guns[i]->getModelMatrix(shadow);
	}

	glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "gunM"), NUMBER_OF_GUNS, GL_FALSE, &modelMatrix[0][0][0]);

	gun_body->draw(GL_TRIANGLES, true, NUMBER_OF_GUNS);
}

void Guns::draw_gun_barrel(GLuint shaderProgram, bool shadow)
{
	gun_barrel->bind();

	mat4 modelMatrix[NUMBER_OF_GUNS];
	for (int i = 0; i < NUMBER_OF_GUNS; i++) {
		modelMatrix[i] = guns[i]->getModelMatrix_barrel();
	}

	glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "gunM"), NUMBER_OF_GUNS, GL_FALSE, &modelMatrix[0][0][0]);

	gun_barrel->draw(GL_TRIANGLES, true, NUMBER_OF_GUNS);
}

void Guns::free_obj()
{
	free(gun_body);
	free(gun_barrel);
}