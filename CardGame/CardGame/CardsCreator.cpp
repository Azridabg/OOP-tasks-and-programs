#include <iostream>
#include <random>
using namespace std;
#include "Cards.h"
#include "CardsCreator.h"


Card generateCard(mt19937& gen) {
    uniform_int_distribution<> suitDist(1, 4);   
    uniform_int_distribution<> rankDist(1, 14); 

    Suit suit = static_cast<Suit>(suitDist(gen));
    Rank rank = static_cast<Rank>(rankDist(gen));
    return Card{ suit, rank };
}