#include "Cards.h"
#include <iostream>
using namespace std;

Card::Card(Suit suit_, Rank rank_) : suit(suit_), rank(rank_) {}
Suit Card::getSuit() {
	return suit;
}
Rank Card::getRank() {
	return rank;
}
string Card::getRankSymbol(Rank rank) {
    switch (rank) {
    case Rank::Ace:   return "A";
    case Rank::Two:   return "2";
    case Rank::Three: return "3";
    case Rank::Four:  return "4";
    case Rank::Five:  return "5";
    case Rank::Six:   return "6";
    case Rank::Seven: return "7";
    case Rank::Eight: return "8";
    case Rank::Nine:  return "9";
    case Rank::Ten:   return "10";
    case Rank::Jack:  return "J";
    case Rank::Queen: return "Q";
    case Rank::King:  return "K";
    }
    return "?";
}
string Card::getSuitSymbol(Suit s) {
    switch (s) {
    case Suit::Spade:   return "S";
    case Suit::Heart:   return "H";
    case Suit::Diamond: return "D";
    case Suit::Club:    return "C";
    }
    return "?";
}
size_t Card::getRankPoints(Rank rank) {
    switch (rank) {
    case Rank::Ace:   return 14;
    case Rank::Two:   return 2;
    case Rank::Three: return 3;
    case Rank::Four:  return 4;
    case Rank::Five:  return 5;
    case Rank::Six:   return 6;
    case Rank::Seven: return 7;
    case Rank::Eight: return 8;
    case Rank::Nine:  return 9;
    case Rank::Ten:   return 10;
    case Rank::Jack:  return 11;
    case Rank::Queen: return 12;
    case Rank::King:  return 13;
    }
    return 0;
}