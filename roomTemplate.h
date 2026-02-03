#pragma once

class RoomTemplate {
public:
	RoomTemplate();
	~RoomTemplate();

	bool Init();

private:
	static float roomVertices[];
	static float roomIndices[];
};