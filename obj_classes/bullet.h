#pragma once
#include <glm/gtc/matrix_transform.hpp>
#include "tank.h"

using namespace glm;

class Bullet
{
public:

	Bullet(vec3 setPosition, float setRotation,vec3 setCannon_position, vec3 setScaleFactor, 
		vec3 setTarget_point, vec3 setNormal, float setInitialRotation, bool selectGun);

	vec3 target_point;
	vec3 large_target_point;
	vec3 cannon_position;
	vec3 position;
	vec3 firstPosition;
	float rotation;
	float initialRotation;
	vec3 rotationAxe = vec3(0.0f, 1.0f, 0.0f);
	vec3 scaleFactor;
	mat4 modelMatrix;
	bool status;
	vec3 normal = vec3(-1.0f, 0.0f, 0.0f);
	double lastTime;
	bool gun;

	mat4 getModelMatrix(bool shadow);
	bool getStatus();

private:
	void calculate_new_position();
	void moveTargetPoint();
	void calculate_initial_rotation();
};