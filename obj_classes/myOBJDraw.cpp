#include "myOBJDraw.h"
#include <common/shader.h>
#include <common/texture.h>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

using namespace glm;
using namespace std;

void MyOBJDraw::draw_obj(mat4 projectionMatrix, mat4 viewMatrix, GLuint shaderProgram, int select, bool shadow)
{
	glUseProgram(shaderProgram);

	glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "P"), 1, GL_FALSE, &projectionMatrix[0][0]);
	glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "V"), 1, GL_FALSE, &viewMatrix[0][0]);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, texture_diffuse);
	glUniform1i(glGetUniformLocation(shaderProgram, "textureSampler_diffuse"), 0);

	// Configures the way the texture repeats (if it does at all)
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);

	glUniform1f(glGetUniformLocation(shaderProgram, "specular_texture"), false);
	glUniform1f(glGetUniformLocation(shaderProgram, "mountain"), false);
	glUniform1f(glGetUniformLocation(shaderProgram, "wheels"), false);
	glUniform1f(glGetUniformLocation(shaderProgram, "tank"), false);
	glUniform1f(glGetUniformLocation(shaderProgram, "gun"), false);
	glUniform1f(glGetUniformLocation(shaderProgram, "billboard"), false);

	for (int i = 0; i < numberOfDrawables; i++)
	{
		draw_part(i, shaderProgram, select);
	}
}

void MyOBJDraw::draw_part(int i, GLuint shaderProgram, int select)
{
	my_objs[i]->bind();
	glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "M"), 1, GL_FALSE, &modelMatrix[i][0][0]);
	glUniform3fv(glGetUniformLocation(shaderProgram, "specular"), 1, &specular[i][0]);
	glUniform1fv(glGetUniformLocation(shaderProgram, "shininess"), 1, &shininess[i]);

	if (select == 0)
		my_objs[i]->draw();
	else
	{
		glUniform1f(glGetUniformLocation(shaderProgram, "mountain"), true);
		my_objs[i]->draw(GL_TRIANGLES, true, 40);
	}
}

void MyOBJDraw::free_obj()
{
	for (int i = 0; i < numberOfDrawables; i++) {
		free(my_objs[i]);
	}
	free(my_objs);

	free(modelMatrix);
	free(specular);
	free(shininess);
}