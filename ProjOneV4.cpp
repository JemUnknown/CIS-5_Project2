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
    
    //card variables with trash placeholder values
        int  rank = 0;       // rank of drawn card
        char suit = 'H';     // suit of drawn card
        int  value = 0;      // blackjack value

    //stats variables
        int win = 0;   // number of wins
        int los = 0;   // number of losses
        int push = 0;  // number of pushes (ties)

    // Player / Dealer running totals
        int pTot = 0;      // player total
        int dTot = 0;      // dealer total

	//Initiate Variables

	//Mapping Process -> Input to Output
        cout<<endl<<setw(10)<<"*===New Round===*"<<endl<<endl;
    // ---- Deal 2 cards to player ----
        drawCrd(rank, suit);
        showCrd(rank, suit);
        cardVal(rank, value);
        pTot = pTot + value;    cout<<endl;

        drawCrd(rank, suit);
        showCrd(rank, suit);
        cardVal(rank, value);
        pTot = pTot + value;    cout<<endl;

        cout<<"Player Total = "<<pTot<<endl;

    // ---------------- PLAYER TURN (Hit / Stand) ----------------
        char choice = 'S';   // choice = player's decision ; start at stand for flag
        bool done = false;   // done = ends player turn    ; flag starts down

        while (done == false)   //while the flag is down   ; true ends turns
        {
            if (pTot > 21)                // If already bust, stop asking
            {
                cout << "Player Bust!"<<endl<<endl;
                done = true;
            }
            else
            {
                cout << endl<< "Hit or Stand? (H/S): " <<endl;
                cin >> choice;
                cout<<endl;

                if (choice == 'H' || choice == 'h')         // hit = draw one more card
                {
                    drawCrd(rank, suit);
                    showCrd(rank, suit);
                    cardVal(rank, value);
                    pTot = pTot + value;    cout<<endl;
                    cout<<"Player Total = "<<pTot<<endl;
                }
                else if (choice == 'S' || choice == 's')    // player stands, turn ends
                {
                    done = true; 
                    cout<<endl;
                }
                else
                {
                    cout << "Invalid input. Enter H or S." <<endl; //Input validation
                }
            }
        }

    // ---- Deal 2 Cards to Dealer ----
        drawCrd(rank, suit);
        showCrd(rank, suit);
        cardVal(rank, value);
        dTot = dTot + value;    cout<<endl;

        drawCrd(rank, suit);
        showCrd(rank, suit);
        cardVal(rank, value);
        dTot = dTot + value;    cout<<endl;

		cout<<"Dealer Total = "<<dTot<<endl;

    //---------------- Dealer turn 17+ ----------------
        cout << endl<< "===== Dealer Turn =====" <<endl;
        do
        {
            if (dTot < 17) // Only draw if dealer is still under 17 
            {
                drawCrd(rank, suit);
                showCrd(rank, suit);
                cardVal(rank, value);
                dTot = dTot + value;    cout<<endl;

                cout<<"Dealer Total = "<<dTot<<endl;
            }

        } while (dTot < 17);
        cout << "Dealer Stands." <<endl; // Dealer stands once 17 or more
        
        if (dTot > 21)                   //Check for Bust
        {
            cout<< "Dealer Bust!" <<endl;
        }
  
    // ----- Blackjack test -----
        if (pTot == 21)
        {
            cout << "Player has Blackjack!\n";
            win++;
        }
        else if (dTot == 21)
        {
            cout << "Dealer has Blackjack!\n";
            los++;
        }
        else if (pTot == 21 && dTot == 21)
        {
            cout << "Both have Blackjack - Push!\n";
            push++;
        }

    // ----- NORMAL RESULT LOGIC -----
        else if (pTot > 21)
        {
            cout << "Player Bust!\n";
            los++;
        }
        else if (dTot > 21)
        {
            cout << "Dealer Bust!\n";
            win++;
        }
        else if (pTot > dTot)
        {
            cout << "Player Wins!\n";
            win++;
        }
        else if (pTot < dTot)
        {
            cout << "Dealer Wins!\n";
            los++;
        }
        else
        {
            cout << "Push!\n";
            push++;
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