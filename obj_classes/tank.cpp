#include "tank.h"
#include <glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include "tanks.h"
#include "bullets.h"

#define RELOAD_TIME 1.0f

using namespace std;

Tank::Tank(float startTrans_x, float startTrans_z, vec3 startTarget_point, float startDistance_to_stop, float startSpeed, float startSpeed_friction)
{
	position = vec3(startTrans_x, -1.015f, startTrans_z);
	target_point = startTarget_point;
	distance_to_stop = startDistance_to_stop;
	life = 100;
	status = true;
	speed = startSpeed;
	speed_friction = startSpeed_friction;
	speed_dif = int(speed / speed_friction);
	rotation_speed_wheel = 0.0f;
	lastTime = glfwGetTime();
	lastTimeFromShoot = glfwGetTime();

	rotation = 0.0f;
	calculate_initial_rotation();
}

mat4 Tank::getModelMatrix(bool shadow) {

	if (!shadow)
	{
		int col = Tanks::checkForCollision(position);

		if (col <= 1)
			calculate_new_position_and_wheel_rotation_speed();
		else
			lastTime = glfwGetTime();
	}
	

	modelMatrix = translate(mat4(1.0f), position) * scale(mat4(1.0f), scale_factor) *
		rotate(mat4(1.0f), rotation, vec3(0.0f, 1.0f, 0.0f));

	return modelMatrix;
}

mat4 Tank::getModelMatrix_turret(bool shadow)
{
	if (!shadow)
		shoot();

	modelMatrix_turret = modelMatrix * rotate(mat4(1.0f), rotation_turret, vec3(0.0f, 1.0f, 0.0f));

	return modelMatrix_turret;
}

mat4* Tank::getModelMatrix_wheel(bool shadow)
{
	if (!shadow)
	{
		// calc model matrix for rotate every wheel axe
		modelMatrix_wheel[0] = modelMatrix * find_rotate_matrix(wheel_center_1);
		modelMatrix_wheel[1] = modelMatrix * find_rotate_matrix(wheel_center_2);
		modelMatrix_wheel[2] = modelMatrix * find_rotate_matrix(wheel_center_3);
		modelMatrix_wheel[3] = modelMatrix * find_rotate_matrix(wheel_center_4);
	}

	return modelMatrix_wheel;
}

mat4 Tank::find_rotate_matrix(vec3 wheel_center)
{

	// transfer every wheel to center (0,0,0)
	// do rotation
	// back to current location

	vec3 opposite = wheel_center * vec3(-1, -1, -1);
	mat4 matrix_1 = translate(mat4(1.0f), opposite);
	mat4 matrix_2 = rotate(mat4(1.0f), rotation_speed_wheel, vec3(0.0f, 0.0f, -1.0f));
	mat4 matrix_3 = translate(mat4(1.0f), vec3(wheel_center));

	return matrix_3 * matrix_2 * matrix_1;
}

void Tank::calculate_initial_rotation()
{
	//vec3 normal_model_direction = normalize(vec3(1.0f, 0.0f, 0.0f));
	vec3 new_normal_direction = normalize(target_point - position);

	rotation = acos(dot(normal, new_normal_direction));

	if (position.z < 0.0f)
		rotation *= -1;
}

void Tank::calculate_new_position_and_wheel_rotation_speed()
{

	double currentTime = glfwGetTime();
	float deltaTime = float(currentTime - lastTime);
	
	float dist_from_target = distance(target_point, position);

	vec3 normal_of_target = normalize(target_point - position);

	float velocity_x = dot(vec3(1.0f, 0.0f, 0.0f), normal_of_target);
	float velocity_z = dot(vec3(0.0f, 0.0f, 1.0f), normal_of_target);

	float dist_from_stop = dist_from_target - distance_to_stop;

	float dist_to_stop_with_friction = speed_dif * speed;

	if (dist_from_stop < dist_to_stop_with_friction)
	{
		speed -= speed_friction;
		speed_dif--;
		dist_to_stop_with_friction = speed_dif * speed;
		if (speed < 0.0f)
			speed = 0.0f;
	}

	if (dist_from_target > distance_to_stop)
	{
		position.x += deltaTime * speed * velocity_x;
		position.z += deltaTime * speed * velocity_z;
	}
	else
		speed = 0.0f;

	rotation_speed_wheel += deltaTime * speed * 5.0f;

	if ( rotation_speed_wheel > (2 * 3.14f))
		rotation_speed_wheel = 0.0f;

	lastTime = currentTime;
}

void Tank::shoot()
{
	double currentTime = glfwGetTime();
	float deltaTime = float(currentTime - lastTimeFromShoot);

	if (deltaTime > RELOAD_TIME)
	{
		if (speed == 0.0f)
			Bullets::bullets.push_back(new Bullet(position, rotation, cannon_position, scaleBullet, target_point, normal, 3.14f, false));

		lastTimeFromShoot = currentTime;
	}
}

void Tank::reduceLife()
{
	life -= 5;
}

bool Tank::getStatus()
{
	if (life < 0)
		status = false;

	return status;
}