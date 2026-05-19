#include "Card.h"
#include "raylib.h"
#include "raymath.h"
#include <string>
#include <string.h>
#include <vector>
#include "rlgl.h"
#include <iostream>

using namespace std;

void Card::Draw()
{
	

	string txt;
	int textWidth;


	switch (cardState)
	{
	case hidden:

		DrawRectangleRounded(rect, 0.2, 8, YELLOW);
		txt = "?";
		
		break;

	case flipped:
		
		DrawRectangleRounded(rect, 0.2, 8, ORANGE);
		txt = to_string(num);
		break;

	case matched:

		txt = "!";
		DrawRectangleRounded(rect, 0.2, 8, GREEN);
		break;

	}

	textWidth = MeasureText(txt.c_str(), fontSize);
	int textX = rect.x + (rect.width - textWidth) / 2;
	int textY = rect.y + (rect.height - fontSize) / 2;
	DrawText(txt.c_str(), textX, textY, fontSize, BLACK);

	
}

