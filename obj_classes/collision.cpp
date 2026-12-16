#include "collision.h"
#include <list>
#include <obj_classes/tank.h>
#include <obj_classes/tanks.h>
#include <iostream>

using namespace glm;
using namespace std;

bool Collision::checkForCollision(vec3 position, bool gun)
{
	bool collision = false;
	
	if (gun)	
	{
		list<Tank*>::iterator iter;

		for (iter = Tanks::tanks.begin(); iter != Tanks::tanks.end(); iter++)
		{
			float dist = distance(((Tank*)*iter)->position, position);

			if (dist < 1.7f)
			{
				((Tank*)*iter)->reduceLife();
				collision = true;
			}
		}
	}

	return collision;
}