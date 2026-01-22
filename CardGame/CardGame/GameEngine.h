#pragma once
#include <iostream>
#include <thread>  
#include <chrono> 
using namespace std;

#ifdef _WIN32
#define CLEAR() std::system("cls")
#else
#define CLEAR() std::system("clear")
#endif


class Game {
	Card player1[10];
	Card player2[10];
	size_t player1Points = 0;
	size_t player2Points = 0;

public:
	Game(mt19937& gen);
	void checkWhoWinsRound(size_t index);
	void checkTheWinner();
	void displayRounds(size_t index);
};