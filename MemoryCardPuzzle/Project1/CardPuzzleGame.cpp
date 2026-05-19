#include "CardPuzzleGame.h"
#include "Card.h"
#include "raylib.h"
#include "raymath.h"
#include <string>
#include <string.h>
#include <vector>
#include "rlgl.h"
#include <iostream>
#include <random>

using namespace std;

void CardPuzzleGame::Main()
{
	Start();


	InitWindow(width, height, "CardPuzzleMemory");
	SetTargetFPS(60);

	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground(DARKGRAY);


		Update();

		EndDrawing();

	}



	CloseWindow();
}

void CardPuzzleGame::Start()
{
    numbers.clear();
    cards.clear();
	for (int i = 1; i <= gridSize * gridSize / 2; i++)
	{
		numbers.push_back(i);
		numbers.push_back(i);
	}

    random_device rd;
    mt19937 g(rd());

    shuffle(numbers.begin(), numbers.end(), g);
    int currentIndex = 0;


	for (int r = 0; r < gridSize; r++)
	{
		for (int c = 0; c < gridSize; c++)
		{
			int totalGap = GAP * gridSize + GAP;
			int widthSpaceForTiles = width - totalGap;
			int w = widthSpaceForTiles / gridSize;

			int heightSpaceForTiles = height - totalGap;
			int h = heightSpaceForTiles / gridSize;

			int x = GAP + c * (GAP + w);
			int y = GAP + r * (GAP + h);
			Rectangle rect = Rectangle{ (float)x,(float)y,(float)w,(float)h };

			int index = rand() % numbers.size();
            int num = numbers[currentIndex++];

			cards.push_back(Card(rect,num));
		}
	}



}

void CardPuzzleGame::Update()
{
    if (!gameWon)
    {
        Vector2 mousePos = GetMousePosition();

        if (!waiting && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            for (Card& card : cards)
            {
                if (CheckCollisionPointRec(mousePos, card.rect))
                {
                    if (card.cardState == CardState::hidden)
                    {
                        card.cardState = CardState::flipped;

                        if (firstCard == nullptr)
                        {
                            firstCard = &card;
                        }
                        else if (secondCard == nullptr)
                        {
                            secondCard = &card;

                            waiting = true;
                            waitTimer = 1.5;
                        }

                        break;
                    }
                }
            }
        }

        if (waiting)
        {
            waitTimer -= GetFrameTime();

            if (waitTimer <= 0)
            {
                if (firstCard->num == secondCard->num)
                {
                    firstCard->cardState = CardState::matched;
                    secondCard->cardState = CardState::matched;
                    numberOfCardsMatched++;
                }
                else
                {
                    firstCard->cardState = CardState::hidden;
                    secondCard->cardState = CardState::hidden;
                }

                firstCard = nullptr;
                secondCard = nullptr;

                waiting = false;
            }
        }

        for (Card& card : cards)
        {
            card.Draw();
        }

        if (numberOfCardsMatched == gridSize * 2)
        {
            gameWon = true;
        }
    }
    else
    {
        DrawText("PRESS R TO RESTART", width / 2 - MeasureText("PRESS R TO RESTART", 120) / 2, height / 2 + 60, 120, RED);

        if (IsKeyReleased(KEY_R))
        {
            gameWon = false;
            numberOfCardsMatched = 0;
            Start();
        }


    }

}
