#pragma once
#include "Mesh.h"
#include <vector>

class Geometry
{
public:
	static Mesh* CreateRay();
	static Mesh* CreateLightCube();
	static Mesh* CreateWalls();
	static Mesh* CreateRoof();
	static Mesh* CreateGround(float size, float tiling);
};