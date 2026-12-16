#pragma once
#include <GL/glew.h>
#include <common/model.h>
#include <glm/glm.hpp>
#include "myOBJDraw.h"

using namespace glm;

class Plane : virtual public MyOBJDraw
{
public:
	Plane();
};