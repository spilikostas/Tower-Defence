#include "bullets.h"
#include <common/shader.h>
#include <common/texture.h>
#include <glm/gtc/matrix_transform.hpp>
#include <iterator>
#include <list>
#include "bullet.h"

using namespace glm;
using namespace std;

list<Bullet*> Bullets::bullets;

Bullets::Bullets()
{
	texture_diffuse = loadBMP("rocket/rocket_texture_diffuse.bmp");
	rocket = new Drawable("rocket/rocket.obj");

	specular_rocket = vec3(0.1f, 0.1f, 0.1f);
	shininess_rocket = 96.078431f;
}

void Bullets::draw_obj(mat4 projectionMatrix, mat4 viewMatrix, GLuint shaderProgram, int select, bool shadow)
{
	MyOBJDraw::draw_obj(projectionMatrix, viewMatrix, shaderProgram, select, shadow);

	if (!Bullets::bullets.empty())
	{
		list<Bullet*>::iterator iter;
		for (iter = Bullets::bullets.begin(); iter != Bullets::bullets.end(); iter++)
		{
			if (!((Bullet*)*iter)->getStatus())
			{

				iter = Bullets::bullets.erase(iter);

				if (Bullets::bullets.empty() || iter == Bullets::bullets.end())
					break;
			}
			else
			{
				mat4 modelMatrix = ((Bullet*)*iter)->getModelMatrix(shadow);
				glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "M"), 1, GL_FALSE, &modelMatrix[0][0]);
				draw_bullets(shaderProgram);
			}			
		}
	}
}

void Bullets::draw_bullets(GLuint shaderProgram) {

	rocket->bind();
	glUniform3fv(glGetUniformLocation(shaderProgram, "specular"), 1, &specular_rocket[0]);
	glUniform1fv(glGetUniformLocation(shaderProgram, "shininess"), 1, &shininess_rocket);
	rocket->draw();
}

void Bullets::free_obj()
{
	free(rocket);
}