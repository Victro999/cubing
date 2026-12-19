#pragma once

#include "GameObject.h"
#include "PlayerInput.h"

class Player : public GameObject
{
private:
	PlayerInput input;

public:
	Player();
	PlayerInput& GetInput() { return input; }
	void Update() override;
};
