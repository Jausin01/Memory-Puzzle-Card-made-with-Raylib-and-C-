#pragma once
#include "Card.h"
#include <vector>

class CardPuzzleGame
{
public:


#define GAP 20

	static const int width = 1980;
	static const int height = 1280;
	std::vector<Card> cards;
	std::vector<int> numbers;
	int gridSize = 4; // can be 6,8,10,12
	Card* firstCard = nullptr;
	Card* secondCard = nullptr;
	bool waiting = false;
	float waitTimer;
	int numberOfCardsMatched = 0;
	bool gameWon = false;

	void Main();
	void Start();
	void Update();


};