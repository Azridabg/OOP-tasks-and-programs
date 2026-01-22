#include <iostream>
#include "Cards.h"
#include <thread>  
#include <chrono> 
#include <random>
#include "CardsCreator.h"
#include "CardDrawer.h"
#include "GameEngine.h"
using namespace std;


Game::Game(mt19937& gen) {
		for (size_t i = 0; i < 10; i++) {
			player1[i] = generateCard(gen);
		}

		for (size_t i = 0; i < 10; i++) {
			player2[i] = generateCard(gen);
		}
	}
void Game::checkWhoWinsRound(size_t index) {
		if (player1[index].getRankPoints(player1[index].getRank()) > player2[index].getRankPoints(player2[index].getRank())) {
			player1Points++;
			cout << "Player1 wins the round!" << endl;
		}
		else if(player1[index].getRankPoints(player1[index].getRank()) < player2[index].getRankPoints(player2[index].getRank())){
			player2Points++;
			cout << "Player2 wins the round!" << endl;
		}
		else {
			cout << "Its a tie!" << endl;
		}
	}
void Game::checkTheWinner() {
		if (player1Points > player2Points) {
			cout << "Player1 Wins" << endl;
		}
		else {
			cout << "Player2 wins" << endl;
		}
	}
void Game::displayRounds(size_t index) {
		cout << "Round: " << index + 1 << "!" << endl << endl << endl;
		cout << "Player1 card: " << endl;
		drawCards(player1[index]);
		cout << endl << endl << endl << endl;
		cout << "Player2 card: " << endl;
		drawCards(player2[index]);
		this_thread::sleep_for(chrono::seconds(7));
		CLEAR();
	}