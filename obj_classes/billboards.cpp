#include "billboards.h"
#include <common/texture.h>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include "tanks.h"

using namespace glm;
using namespace std;

# define NUMBER_OF_BILLBOARD 20


Billboards::Billboards() {

	texture_diffuse = loadBMP("billboard/texture_diffuse.bmp");

	int number = 1;

	my_objs = (Drawable**)malloc(sizeof(Drawable*) * number);
	if (my_objs)
	{
		my_objs[0] = new Drawable("billboard/billboard.obj");
	}
	else
	{
		cout << "Problem with object files in billboard" << endl;
	}

	specular = (vec3*)malloc(sizeof(vec3) * number);
	if (specular)
	{
		specular[0] = vec3(1.0f, 1.0f, 1.0f);
	}
	else
	{
		cout << "Problem with specular in billboard" << endl;
	}

	shininess = (float*)malloc(sizeof(float) * number);
	if (shininess)
	{
		shininess[0] = 96.078431f;
	}
	else
	{
		cout << "Problem with shininess in billboard" << endl;
	}

	translateFactor = vec3(0.0f, 0.0f, 0.0f);
	rotationFactor = 0.0f;
	rotationAxe = vec3(0.0f, 1.0f, 0.0f);
	scaleFactor = vec3(0.2f, 0.1f, 0.2f);

	
	//if (modelMatrix)
	//{
		//modelMatrix[0] = translate(mat4(1), translateFactor) * rotate(mat4(1.0f), rotationFactor, rotationAxe) * scale(mat4(1), scaleFactor);
	//}
	//else
	//{
		//cout << "Problem with modelMatrix in billboard" << endl;
	//}
}

void Billboards::draw_obj(mat4 projectionMatrix, mat4 viewMatrix, GLuint shaderProgram, int select, bool shadow)
{
	MyOBJDraw::draw_obj(projectionMatrix, viewMatrix, shaderProgram, select, shadow);

	

	if (!Tanks::tanks.empty())
	{
		glUniform1f(glGetUniformLocation(shaderProgram, "billboard"), true);
		glUniform3fv(glGetUniformLocation(shaderProgram, "specular"), 1, &specular[0][0]);
		glUniform1fv(glGetUniformLocation(shaderProgram, "shininess"), 1, &shininess[0]);

		draw_tank_health_bar(shaderProgram);
	}
}

void Billboards::draw_tank_health_bar(GLuint shaderProgram)
{
	my_objs[0]->bind();

	//vec3 billboardCenter_wordspace[NUMBER_OF_BILLBOARD];

	list<Tank*>::iterator iter;
	int i = 0;

	// billboardM

	modelMatrix = (mat4*)malloc(sizeof(mat4) * Tanks::NumberOfTanks);
	vec3* billboardCenter_wordspace = (vec3*)malloc(sizeof(vec3) * Tanks::NumberOfTanks);

	for (iter = Tanks::tanks.begin(); iter != Tanks::tanks.end(); iter++)
	{
		if (Tanks::tanks.empty())
			break;

		float life = (float) ((Tank*)*iter)->life;

		scaleFactor = vec3((life / 100.0f), 0.1f, 0.1f);
		modelMatrix[i] = translate(mat4(1), translateFactor) * rotate(mat4(1.0f), rotationFactor, rotationAxe) * scale(mat4(1), scaleFactor);

		billboardCenter_wordspace[i] = ((Tank*)*iter)->position;
		billboardCenter_wordspace[i].y += 1.5f;

		i++;
	}
	
	if (!Tanks::tanks.empty())
	{
		glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "billboardM"), Tanks::NumberOfTanks, GL_FALSE, &modelMatrix[0][0][0]);
		glUniform3fv(glGetUniformLocation(shaderProgram, "billboardCenter_wordspace"), Tanks::NumberOfTanks, &billboardCenter_wordspace[0][0]);
		my_objs[0]->draw(GL_TRIANGLES, true, Tanks::NumberOfTanks);
	}

	free(modelMatrix);
	free(billboardCenter_wordspace);
}