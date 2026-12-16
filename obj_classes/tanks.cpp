#pragma once
#include "tanks.h"
#include <glfw3.h>
#include <glm/glm.hpp>
#include <common/shader.h>
#include <common/texture.h>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include "tank.h"
#include <list>

using namespace glm;
using namespace std;

# define SPEED 12.0f
# define SPEED_FRICTION 0.5f

int Tanks::NumberOfTanks = 0;
list<Tank*> Tanks::tanks;

Tanks::Tanks()
{
	wave = 2;
	
	texture_diffuse = loadBMP("tank/tank_diffuse.bmp");
	texture_specular = loadBMP("tank/tank_specular.bmp");
	texture_normal = loadBMP("tank/tank_normal.bmp");
	
	tower = new Drawable("tank/tower.obj");
	body = new Drawable("tank/body.obj");
	wheels = new Drawable("tank/wheels.obj");

	specular = vec3(0.2f, 0.2f, 0.2f);
	shininess = 89.6f;
	
	makeTanks();
}

void Tanks::draw_obj(mat4 projectionMatrix, mat4 viewMatrix, GLuint shaderProgram, int select, bool shadow)
{
	MyOBJDraw::draw_obj(projectionMatrix, viewMatrix, shaderProgram, select, shadow);

	if (!Tanks::tanks.empty())
	{
		list<Tank*>::iterator iter;
		for (iter = Tanks::tanks.begin(); iter != Tanks::tanks.end(); iter++)
		{
			if (!((Tank*)*iter)->getStatus())
			{
				//free(((Tank*)*iter));

				iter = Tanks::tanks.erase(iter);

				Tanks::NumberOfTanks--;

				if (Tanks::tanks.empty() || iter == Tanks::tanks.end())
					break;
			}
		}
		if (!Tanks::tanks.empty())
		{
			// textures
			glActiveTexture(GL_TEXTURE1);
			glBindTexture(GL_TEXTURE_2D, texture_specular);
			glUniform1i(glGetUniformLocation(shaderProgram, "textureSampler_specular"), 1);

			glActiveTexture(GL_TEXTURE2);
			glBindTexture(GL_TEXTURE_2D, texture_normal);
			glUniform1i(glGetUniformLocation(shaderProgram, "textureSampler_normal"), 2);

			// enable textures
			glUniform1f(glGetUniformLocation(shaderProgram, "specular_texture"), true);

			// select tank model matrix
			glUniform1f(glGetUniformLocation(shaderProgram, "tank"), true);

			draw_bodys(shaderProgram, shadow);
			draw_towers(shaderProgram, shadow);

			// select model matrixes for wheels
			glUniform1f(glGetUniformLocation(shaderProgram, "wheels"), true);

			draw_wheels(shaderProgram, shadow);
		}
	}

	else
	{
		if(wave != 10)
		{
			wave += 2;
			Tanks::NumberOfTanks = 2 * wave;
			makeTanks();
		}
	}
}

void Tanks::draw_bodys(GLuint shaderProgram, bool shadow)
{
	body->bind();

	mat4 *modelMatrix = (mat4*)malloc(sizeof(mat4) * Tanks::NumberOfTanks);

	list<Tank*>::iterator iter;
	int i = 0;

	for (iter = Tanks::tanks.begin(); iter != Tanks::tanks.end(); iter++)
	{
		modelMatrix[i] = ((Tank*)*iter)->getModelMatrix(shadow);
		i++;
	}

	glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "tankM"), Tanks::NumberOfTanks, GL_FALSE, &modelMatrix[0][0][0]);

	free(modelMatrix);

	body->draw(GL_TRIANGLES, true, Tanks::NumberOfTanks);
}

void Tanks::draw_towers(GLuint shaderProgram, bool shadow)
{

	tower->bind();

	mat4* modelMatrix = (mat4*)malloc(sizeof(mat4) * Tanks::NumberOfTanks);

	list<Tank*>::iterator iter;
	int i = 0;

	for (iter = Tanks::tanks.begin(); iter != Tanks::tanks.end(); iter++)
	{
		modelMatrix[i] = ((Tank*)*iter)->getModelMatrix_turret(shadow);
		i++;
	}

	glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "tankM"), Tanks::NumberOfTanks, GL_FALSE, &modelMatrix[0][0][0]);

	free(modelMatrix);

	tower->draw(GL_TRIANGLES, true, Tanks::NumberOfTanks);
}

void Tanks::draw_wheels(GLuint shaderProgram, bool shadow)
{
	glUseProgram(shaderProgram);

	// from blender
	// center of every right wheels
	vec3 wheel_center_1 = (Tanks::tanks.front())->wheel_center_1;
	vec3 wheel_center_2 = (Tanks::tanks.front())->wheel_center_2;
	vec3 wheel_center_3 = (Tanks::tanks.front())->wheel_center_3;
	vec3 wheel_center_4 = (Tanks::tanks.front())->wheel_center_4;

	glUniform3fv(glGetUniformLocation(shaderProgram, "wheel_center_1"), 1, &wheel_center_1.x);
	glUniform3fv(glGetUniformLocation(shaderProgram, "wheel_center_2"), 1, &wheel_center_2.x);
	glUniform3fv(glGetUniformLocation(shaderProgram, "wheel_center_3"), 1, &wheel_center_3.x);
	glUniform3fv(glGetUniformLocation(shaderProgram, "wheel_center_4"), 1, &wheel_center_4.x);

	// calc model matrix for rotate every wheel axe
	mat4* modelMatrix_wheel_1 = (mat4*)malloc(sizeof(mat4) * Tanks::NumberOfTanks);
	mat4* modelMatrix_wheel_2 = (mat4*)malloc(sizeof(mat4) * Tanks::NumberOfTanks);
	mat4* modelMatrix_wheel_3 = (mat4*)malloc(sizeof(mat4) * Tanks::NumberOfTanks);
	mat4* modelMatrix_wheel_4 = (mat4*)malloc(sizeof(mat4) * Tanks::NumberOfTanks);

	list<Tank*>::iterator iter;
	int i = 0;

	for (iter = Tanks::tanks.begin(); iter != Tanks::tanks.end(); iter++)
	{
		mat4* modelMatrix_wheel = ((Tank*)*iter)->getModelMatrix_wheel(shadow);

		modelMatrix_wheel_1[i] = modelMatrix_wheel[0];
		modelMatrix_wheel_2[i] = modelMatrix_wheel[1];
		modelMatrix_wheel_3[i] = modelMatrix_wheel[2];
		modelMatrix_wheel_4[i] = modelMatrix_wheel[3];

		i++;
	}
	
	glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "modelMatrix_wheel_1"), Tanks::NumberOfTanks, GL_FALSE, &modelMatrix_wheel_1[0][0][0]);
	glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "modelMatrix_wheel_2"), Tanks::NumberOfTanks, GL_FALSE, &modelMatrix_wheel_2[0][0][0]);
	glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "modelMatrix_wheel_3"), Tanks::NumberOfTanks, GL_FALSE, &modelMatrix_wheel_3[0][0][0]);
	glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "modelMatrix_wheel_4"), Tanks::NumberOfTanks, GL_FALSE, &modelMatrix_wheel_4[0][0][0]);

	free(modelMatrix_wheel_1);
	free(modelMatrix_wheel_2);
	free(modelMatrix_wheel_3);
	free(modelMatrix_wheel_4);

	wheels->bind();
	wheels->draw(GL_TRIANGLES, true, Tanks::NumberOfTanks);
}

void Tanks::free_obj()
{
	free(tower);
	free(body);
	free(wheels);

	

	//for (int i = 0; i < Tanks::NumberOfTanks; i++) {
		//free(Tanks::tanks[i]);
	//}
}

int Tanks::checkForCollision(vec3 position)
{
	int collision = 0;

	list<Tank*>::iterator iter;
	int i = 0;

	for (iter = Tanks::tanks.begin(); iter != Tanks::tanks.end(); iter++)
	{
		float dis = distance(position, ((Tank*)*iter)->position);

		if (dis != 0.0f)
		{

			if (dis < 2.5f)
			{
				if (collision == 1)
					collision = 2;

				else
					collision = 1;
			}
		}

		i++;
	}

	return collision;
}

void Tanks::makeTanks()
{
	float step = 5.0f + (10.0f - wave);

	trans_x = 30.0f;
	trans_z = -30.0f;

	for (int i = 0; i < Tanks::NumberOfTanks / 2; i++)
	{
		vec3 target_point = vec3(0.0f, 0.0f, 0.0f);

		Tanks::tanks.push_back(new Tank(trans_x, trans_z, target_point, 7.0f, SPEED, SPEED_FRICTION));

		trans_z += step;
	}

	trans_x = -30.0f;
	trans_z = -30.0f;

	for (int i = (int)(Tanks::NumberOfTanks / 2); i < Tanks::NumberOfTanks; i++)
	{
		vec3 target_point = vec3(0.0f, 0.0f, 0.0f);

		Tanks::tanks.push_back(new Tank(trans_x, trans_z, target_point, 7.0f, SPEED, SPEED_FRICTION));

		trans_z += step;
	}
}