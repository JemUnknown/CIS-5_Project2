/*   
	Author:    Josue E. Martinez
	Date:      4th February 2026
	Purpose:   Project One BlackJack
*/

//System Libraries
#include <iostream> //Input/Output Library
#include <iomanip>    // formatting like setw
#include <cmath>      // math tools if needed later
#include <cstdlib>    // rand and srand
#include <fstream>    // file input/output
#include <string>     // string type
#include <ctime>      // time for RNG seed

using namespace std;

//User Libraries

//Global Constants - Physics/Chemistry/Conversions/Array Dimensions

//Function Prototypes
void cardVal(int rank, int &value);
void suitNam(char suit, string &suitStr);
void rankNam(int rank, string &rankStr);
void drawCrd(int &rank, char &suit);
void showCrd(int rank, char suit);

//Execution Begins Here
int main(int argc,char **argv){
	//Set the Random Number Seed
        srand(static_cast<unsigned int>(time(0)));
	//Declare Variables
        int  rank;     // rank of drawn card
        char suit;     // suit of drawn card
        int  value;    // blackjack value

	//Initiate Variables

	//Mapping Process -> Input to Output
        for (int i = 0; i < 5; i++){
            drawCrd(rank, suit);   // get random card
            showCrd(rank, suit);   // output the card
            cardVal(rank, value); // get blackjack value
            cout <<" val="<< value << endl;
        }
			
	//Display Input/Output
		
	//Exit the Program
	return 0;
};

//===========================================================================================================

void drawCrd(int &rank, char &suit)
// rank = output rank
// suit = output suit
{
    int pick = rand() % 4;
    int num  = (rand() % 13) + 1;

    rank = num;

    if (pick == 0) suit = 'H';
    else if (pick == 1) suit = 'D';
    else if (pick == 2) suit = 'C';
    else suit = 'S';
}

//===========================================================================================================

void suitNam(char suit, string &suitStr)
// suit    = letter H D C S
// suitStr = word version
{
    suitStr = (suit == 'H')? "Hearts":
              (suit == 'C')? "Clubs":
              (suit == 'D')? "Diamonds":
                             "Spades";
}

//===========================================================================================================

void rankNam(int rank, string &rankStr)
// rank    = 1-13
// rankStr = A,2..10,J,Q,K
{   
    if (rank == 1)
        rankStr = "A";
        else if (rank == 11)
        rankStr = "J";
        else if (rank == 12)
        rankStr = "Q";
        else if (rank == 13)
        rankStr = "K";
    else
        rankStr = to_string(rank);
}

//===========================================================================================================

void cardVal(int rank, int &value)    // rank= card rank 1-13  //value = blackjack value output
{
    if (rank >= 10)
        value = 10;
    else
        value = rank;
}

//===========================================================================================================

void showCrd(int rank, char suit)
// outputs the card after all previous functions
{
    string rankStr;
    string suitStr;

    rankNam(rank, rankStr);
    suitNam(suit, suitStr);

    cout << rankStr << " of " << suitStr << " ("<<suit<<")";
}