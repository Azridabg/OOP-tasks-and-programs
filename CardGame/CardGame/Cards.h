#pragma once
#include <iostream>
using namespace std;

enum class Suit{
	Spade = 1,
	Heart = 2,
	Diamond = 3,
	Club = 4
};
enum class Rank {
	One = 1,
	Two = 2,
	Three = 3,
	Four = 4,
	Five = 5,
	Six = 6,
	Seven = 7,
	Eight =  8,
	Nine = 9,
	Ten = 10,
	Jack = 11,
	Queen = 12,
	King = 13,
	Ace = 14,
};
class Card {
	Suit suit;
	Rank rank;

public:
	Card() = default;
	Card(Suit suit_, Rank rank_);
	Suit getSuit();
	Rank getRank();
	string getRankSymbol(Rank rank);
	string getSuitSymbol(Suit suit);
	size_t getRankPoints(Rank rank);
};