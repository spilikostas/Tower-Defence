#pragma once
#include <glm/gtc/matrix_transform.hpp>

using namespace glm;
using namespace std;

class Collision
{
public:
	static bool checkForCollision(vec3 position, bool gun);
};

