#include <iostream>
#include "Cards.h"
#include "CardDrawer.h"
using namespace std;


void drawCards(Card card) {
	string rank = card.getRankSymbol(card.getRank());
    string suit = card.getSuitSymbol(card.getSuit());

    cout << "****************" << endl;                      
    cout << "* " << rank;
    if (rank.size() == 1) cout << " ";                     
    cout << "           *" << endl;                      

    cout << "*              *" << endl;
    cout << "*       " << suit << "      *" << endl;       
    cout << "*              *" << endl;

    cout << "*           " << rank;
    if (rank.size() == 1) cout << " ";                    
    cout << " *" << endl;                                  
    cout << "****************" << endl; 
};