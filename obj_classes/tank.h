#pragma once
#include <glm/glm.hpp>
#include <GL/glew.h>

using namespace glm;

class Tank
{
public:
	Tank(float startTrans_x, float startTrans_z, vec3 startTarget_point,
		float startDistance_to_stop, float startSpeed, float startSpeed_friction);

	vec3 position;
	vec3 target_point;
	float distance_to_stop;
	int life;
	float rotation;
	float rotation_turret = 0.0f;
	vec3 normal = vec3(1.0f, 0.0f, 0.0f);
	bool status;

	float speed;
	float speed_friction;
	int speed_dif;
	float rotation_speed_wheel;
	double lastTime;

	//double currentTime;

	vec3 scale_factor = vec3(0.2f, 0.2f, 0.2f);
	mat4 modelMatrix;
	mat4 modelMatrix_turret;
	mat4 modelMatrix_wheel[4];

	// from blender
	// center of every right wheels
	vec3 wheel_center_1 = vec3(3.903f, 0.8919f, -1.412f);
	vec3 wheel_center_2 = vec3(1.301f, 0.8919f, -1.412f);
	vec3 wheel_center_3 = vec3(-1.301f, 0.8919f, -1.412f);
	vec3 wheel_center_4 = vec3(-3.903f, 0.8919f, -1.412f);

	
	int range = 10;

	float lastTimeFromShoot;

	vec3 scaleBullet = vec3(0.002f, 0.002f, 0.002f);
	const vec3 cannon_position = vec3(1.45f, 0.65f, -0.03f);

	mat4 getModelMatrix(bool shadow);
	mat4 getModelMatrix_turret(bool shadow);
	mat4* getModelMatrix_wheel(bool shadow);
	void reduceLife();
	bool getStatus();

private:
	mat4 find_rotate_matrix(vec3 wheel_center);
	void calculate_initial_rotation();
	void calculate_new_position_and_wheel_rotation_speed();
	void shoot();
};

