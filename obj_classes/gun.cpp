#include "gun.h"
#include <glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include "tanks.h"
#include "bullets.h"

using namespace std;

#define SPEED_SHOOTING 120.0f
#define SPEED_SHOOTING_RELOAD 50.0f
#define RELOAD_TIME 2.0f

Gun::Gun(vec3 setPosition)
{
	position = setPosition;
	lastTimeFromShoot = lastTime = glfwGetTime();
	cout << endl;

	/*
	vec3 n = vec3(0.0f, 0.0f, 1.0f);
	float angle = acos(dot(normal, n));
	cout << "angle1 = " << angle << endl;

	n = vec3(0.0f, 0.0f, -1.0f);
	angle = acos(dot(normal, n)) + 3.14f;
	cout << "angle2 = " << angle << endl;

	cout << endl;
	//*/

	calculate_initial_rotation();
}

mat4 Gun::getModelMatrix(bool shadow)
{
	

	if ((!Tanks::tanks.empty()) && (!shadow))
	{
		currentTime = glfwGetTime();
		deltaTime = float(currentTime - lastTime);

		selectCloserTank();
		if (shoot_condition == 0)
			calculate_rotation_to_target();

		lastTime = currentTime;
	}
	

	modelMatrix = translate(mat4(1.0f), position) * scale(mat4(1.0f), scale_factor) *
		rotate(mat4(1.0f), rotation, vec3(0.0f, 1.0f, 0.0f));

	

	return modelMatrix;
}

mat4 Gun::getModelMatrix_barrel()
{
	modelMatrix_barrel = modelMatrix * translate(mat4(1.0f), barrel_translate);

	return modelMatrix_barrel;
}

void Gun::calculate_initial_rotation()
{
	if (position.x > 0.0f)
		rotation = 3.14f;
}

void Gun::calculate_rotation_to_target()
{
	vec3 normal_of_target = normalize(target_point - position);

	float angle = acos(dot(normal, normal_of_target));

	if (rotation < 0.0f && target_point.z < 0.0f)
		rotation *= -1;

	//if (target_point.z < 0.0f)
		//angle += 3.14f;

	//cout << "angle = " << angle << endl;
	//cout << "rotation = " << rotation << endl;

	//cout << endl;

	if (target_point.z < 0.0f)
		angle *= -1;

	//*
	if (angle > rotation)
		rotation += deltaTime * rotationSpeed;

	if (angle < rotation)
		rotation -= deltaTime * rotationSpeed;


	if (target_point.z < 0.0f)
		rotation *= -1;
	//*/



	//if (rotation != angle)
		//rotation += deltaTime * rotationSpeed;

	rotation = angle;

	//if (rotation > 2 * 3.14f)
		//rotation = 0.0f;
}

void Gun::selectCloserTank()
{
	float dis = 0.0f;
	float minDistance = 50.0f;

	list<Tank*>::iterator iter;
	int i = 0;

	for (iter = Tanks::tanks.begin(); iter != Tanks::tanks.end(); iter++)
	{
		float dis = distance(position, ((Tank*)*iter)->position);

		if (minDistance > dis)
		{
			minDistance = dis;
			target_point = ((Tank*)*iter)->position;
			sp = ((Tank*)*iter)->speed;
		}
		
		i++;
	}

	if (sp == 0.0f && minDistance < range)
		shoot();
}

void Gun::shoot()
{
	float deltaTimeFromShoot = float(currentTime - lastTimeFromShoot);

	if (shoot_condition == 0 && deltaTimeFromShoot > RELOAD_TIME)
	{
		Bullets::bullets.push_back(new Bullet(position, rotation, cannon1_position, scaleBullet, target_point, normal, 0.0f, true));
		Bullets::bullets.push_back(new Bullet(position, rotation, cannon2_position, scaleBullet, target_point, normal, 0.0f, true));
		Bullets::bullets.push_back(new Bullet(position, rotation, cannon3_position, scaleBullet, target_point, normal, 0.0f, true));
		Bullets::bullets.push_back(new Bullet(position, rotation, cannon4_position, scaleBullet, target_point, normal, 0.0f, true));

		shoot_condition = 1;
		speed_shooting = SPEED_SHOOTING;
		speed_shoot_reload = SPEED_SHOOTING_RELOAD;
		shooting(deltaTime);

		lastTimeFromShoot = currentTime;
	}

	else if (shoot_condition == 1)
	{
		shooting(deltaTime);
		if (barrel_translate.x > 18.0f)
			speed_shooting -= 5.0f;
	}

	else if (shoot_condition == 2)
	{
		shoot_reload(deltaTime);
		speed_shoot_reload -= 0.1f;
	}
}

void Gun::shooting(GLfloat deltaTime)
{
	barrel_translate.x += deltaTime * speed_shooting;

	if (barrel_translate.x > 25.0f)
		shoot_condition = 2;
}

void Gun::shoot_reload(GLfloat deltaTime)
{
	barrel_translate.x -= deltaTime * speed_shoot_reload;

	if (barrel_translate.x < 0.0f)
	{
		shoot_condition = 0;
		barrel_translate = vec3(0.0f, 0.0f, 0.0f);
	}
}