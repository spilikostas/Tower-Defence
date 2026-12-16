#pragma once
#include <glm/glm.hpp>
#include <GL/glew.h>
#include "tank.h"

using namespace glm;

class Gun
{
public:
	Gun(vec3 setPosition);

	vec3 position;
	vec3 barrel_translate = vec3(0.0f, 0.0f, 0.0f);
	vec3 target_point = vec3(0.0f, 0.0f, 0.0f);
	vec3 last_target_point = vec3(0.0f, 0.0f, 0.0f);
	bool positiveSign = false;

	float rotation = 0.0f;
	const float rotationSpeed = 0.1f;
	vec3 normal = vec3(-1.0f, 0.0f, 0.0f);
	double currentTime;
	GLfloat deltaTime;
	double lastTime;

	vec3 scale_factor = vec3(0.004f, 0.004f, 0.004f);
	mat4 modelMatrix;
	mat4 modelMatrix_barrel;

	int range = 6;
	float sp = 0.0f;
	// 0 non shoot
	// 1 shooting
	// 2 shoot reload
	int shoot_condition = 0;
	float speed_shooting;
	float speed_shoot_reload;
	float lastTimeFromShoot;

	vec3 scaleBullet = vec3(0.0025f, 0.0025f, 0.0025f);

	const vec3 cannon1_position = vec3(-0.4f, 0.305f, -0.005f);
	const vec3 cannon2_position = vec3(-0.4f, 0.41f, -0.005f);
	const vec3 cannon3_position = vec3(-0.4f, 0.41f, 0.175f);
	const vec3 cannon4_position = vec3(-0.4f, 0.305f, 0.175f);

	mat4 getModelMatrix(bool shadow);
	mat4 getModelMatrix_barrel();

private:
	void calculate_initial_rotation();
	void calculate_rotation_to_target();
	void selectCloserTank();
	void shoot();
	void shooting(GLfloat);
	void shoot_reload(GLfloat);
};

// gun cannons
// -0.4f, 0.305f, -0.005f
// -0.4f, 0.41f, -0.005f
// -0.4f, 0.41f, 0.175f
// -0.4f, 0.305f, 0.175f