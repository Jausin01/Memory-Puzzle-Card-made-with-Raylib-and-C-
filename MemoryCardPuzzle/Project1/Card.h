#pragma once
#include "raylib.h"
#include "raymath.h"
#include <string>
#include <string.h>
#include <vector>
#include "rlgl.h"
#include <iostream>
#include "CardState.h"

class Card
{
public:
	Card(Rectangle r, int number)
	{
		rect = r;
		num = number;

	}

	Rectangle rect;
	int num;
	int fontSize = 80;
	CardState cardState = hidden;

	void Draw();
};