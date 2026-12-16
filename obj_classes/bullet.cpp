#include "bullet.h"
#include "tanks.h"
#include <glfw3.h>
#include "bullets.h"
#include "collision.h"
#include "tank.h"

#define SPEED 4.0f
#define DAMAGE 1
#define RANGE 6

Bullet::Bullet(vec3 setPosition, float setRotation, vec3 setCannon_position, vec3 setScaleFactor, 
	vec3 setTarget_point, vec3 setNormal, float setInitialRotation, bool selectGun)
{
	position = setPosition;
	rotation = setRotation;
	cannon_position = setCannon_position;
	firstPosition = setPosition;
	target_point = setTarget_point;
	normal = setNormal;
	initialRotation = setInitialRotation;
	scaleFactor = setScaleFactor;
	lastTime = glfwGetTime();
	status = true;
	gun = selectGun;


	moveTargetPoint();
	calculate_initial_rotation();
}

mat4 Bullet::getModelMatrix(bool shadow)
{
	if(!shadow)
		calculate_new_position();

	modelMatrix = translate(mat4(1.0f), position) * rotate(mat4(1.0f), rotation, rotationAxe) *
		translate(mat4(1.0f), cannon_position) * scale(mat4(1.0f), scaleFactor) * rotate(mat4(1.0f), initialRotation, rotationAxe);

	return modelMatrix;
}

bool Bullet::getStatus()
{
	if (gun && (!Tanks::tanks.empty()))
	{
		bool col = Collision::checkForCollision(position, true);

		if (col)
			status = false;
	}

	float dist_from_start = distance(position, firstPosition);
	if (dist_from_start > RANGE)
		status = false;

	return status;
}

void Bullet::moveTargetPoint()
{
	vec3 normal_of_target = normalize(target_point - position);

	vec3 range = vec3(RANGE, RANGE, RANGE);

	large_target_point = target_point + range * normal_of_target;
}

void Bullet::calculate_initial_rotation()
{
	vec3 new_normal_direction = normalize(large_target_point - position);
	rotation = acos(dot(normal, new_normal_direction));

	if (position.z < 0.0f)
		rotation *= -1;
}

void Bullet::calculate_new_position()
{
	double currentTime = glfwGetTime();
	float deltaTime = float(currentTime - lastTime);

	vec3 normal_of_target = normalize(large_target_point - position);

	float velocity_x = dot(vec3(1.0f, 0.0f, 0.0f), normal_of_target);
	float velocity_z = dot(vec3(0.0f, 0.0f, 1.0f), normal_of_target);

	position.x += deltaTime * SPEED * velocity_x;
	position.z += deltaTime * SPEED * velocity_z;

	lastTime = currentTime;
}