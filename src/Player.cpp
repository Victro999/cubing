#include "Player.h"
#include "raylib.h"
#include "PlayerInput.h"
#include "GameObject.h"
#include "raymath.h"

#include <iostream>
#include <format>

PlayerInput input;
Texture wabbit;
Vector2 position = { 400, 200 };

Player::Player() : GameObject()
{
	input = this->GetInput();

	// Load a texture from the resources directory
	wabbit = LoadTexture("wabbit_alpha.png");
}

void Player::Update()
{
	position += Vector2Scale(input.getMove(), 5.0f); // Move the player based on input
	DrawTexture(wabbit, position.x, position.y, WHITE);
}