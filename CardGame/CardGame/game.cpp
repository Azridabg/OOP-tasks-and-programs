#include <iostream>
#include <string>
#include "Cards.h"
#include "CardsCreator.h"
#include "CardDrawer.h"
#include "GameEngine.h"
#include <random>
using namespace std;


int main() {
	random_device rd;
	mt19937 gen(rd());
	Game game(gen);

	for (size_t j = 0; j < 10; j++) {
		game.displayRounds(j);
		game.checkWhoWinsRound(j);

		string input;
		cout << "press smth to continue: " << endl;
		getline(cin, input);
	}

	game.checkTheWinner();



	return 0;
}

