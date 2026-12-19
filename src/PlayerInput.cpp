#include "raylib.h"
#include "raymath.h"
#include "PlayerInput.h"

Vector2 PlayerInput::getMove() {
	float x = (float)(IsKeyDown(KEY_D) - IsKeyDown(KEY_A));
	float y = (float)(IsKeyDown(KEY_S) - IsKeyDown(KEY_W));
	return Vector2Normalize({ x, y });
}

bool PlayerInput::getJump() {
	return IsKeyPressed(KEY_SPACE);
}