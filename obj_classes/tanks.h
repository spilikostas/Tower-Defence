#pragma once
#include <glm/glm.hpp>
#include <common/model.h>
#include "tank.h"
#include "myOBJDraw.h"
#include <list>

using namespace glm;
using namespace std;

class Tanks : virtual public MyOBJDraw
{
public:

	Tanks();
	
	Drawable* tower;
	Drawable* body;
	Drawable* wheels;

	vec3 specular;
	float shininess;

	float trans_x, trans_z;
	int wave;

	static int NumberOfTanks;
	static list<Tank*> tanks;

	void draw_obj(mat4, mat4, GLuint, int, bool);
	void free_obj();

	static int checkForCollision(vec3 position);

private:
	void draw_towers(GLuint, bool);
	void draw_bodys(GLuint, bool);
	void draw_wheels(GLuint, bool);
	void makeTanks();
};


/*

wheels centers

x -3.903
y 0.8919
z -1.412

x -1.301
y 0.8919
z -1.412

x 1.301
y 0.8919
z -1.412

x 3.903
y 0.8919
z -1.412

*/

