#include "roomTemplate.h"

RoomTemplate::RoomTemplate() = default;
RoomTemplate::~RoomTemplate() = default;

float RoomTemplate::roomVertices[] = {
   0.5f,  0.5f,  0.5f,  // 0: Front-top-right
   0.5f, -0.5f,  0.5f,  // 1: Front-bottom-right
  -0.5f,  0.5f,  0.5f,  // 2: Front-top-left
  -0.5f, -0.5f,  0.5f,  // 3: Front-bottom-left

   0.5f,  0.5f, -0.5f,  // 4: Back-top-right
   0.5f, -0.5f, -0.5f,  // 5: Back-bottom-right
  -0.5f,  0.5f, -0.5f,  // 6: Back-top-left
  -0.5f, -0.5f, -0.5f,  // 7: Back-bottom-left
};

float RoomTemplate::roomIndices[] = {
	// Front face
	0, 1, 2,
	1, 3, 2,
	// Back face
	4, 6, 5,
	5, 6, 7,
	// Left face
	2, 3, 6,
	3, 7, 6,
	// Right face
	0, 4, 1,
	1, 4, 5,
	// Top face
	0, 2, 4,
	2, 6, 4,
	// Bottom face
	1, 5, 3,
	3, 5, 7,
};

bool RoomTemplate::Init() {
	return true;
}