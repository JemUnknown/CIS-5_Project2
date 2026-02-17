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
void cardVal(int rank, int &value, int &aces);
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

        int pAce = 0;      // player aces counted as 11
        int dAce = 0;      // dealer aces counted as 11

	//Initiate Variables

	//Mapping Process -> Input to Output
        cout<<endl<<setw(10)<<"*===New Round===*"<<endl<<endl;
    
        // ---- Deal 2 cards to player ----
        drawCrd(rank, suit);
        showCrd(rank, suit);
        cardVal(rank, pTot, pAce);
        pTot = pTot + value;    cout<<endl;

        drawCrd(rank, suit);
        showCrd(rank, suit);
        cardVal(rank, pTot, pAce);
        pTot = pTot + value;    cout<<endl;

        cout<<"Player Total = "<<pTot<<endl<<endl;

    // ---- Deal 2 Cards to Dealer ----
        drawCrd(rank, suit);
        showCrd(rank, suit);
        cardVal(rank, dTot, dAce);
        dTot = dTot + value;    cout<<endl;

        drawCrd(rank, suit);
        showCrd(rank, suit);
        cardVal(rank, dTot, dAce);
        dTot = dTot + value;    cout<<endl;

		cout<<"Dealer Total = "<<dTot<<endl;

    // ---------------- Player turn (Hit / Stand) ----------------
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
                    cardVal(rank, pTot, pAce);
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

    //---------------- Dealer turn 17+ ----------------
        if (pTot<=21){
            cout << endl<< "===== Dealer Turn =====" <<endl;
            do
            {
                if (dTot < 17) // Only draw if dealer is still under 17 
                {
                    drawCrd(rank, suit);
                    showCrd(rank, suit);
                    cardVal(rank, dTot, dAce);
                    dTot = dTot + value;    cout<<endl;

                    cout<<"Dealer Total = "<<dTot<<endl;
                }

            } while (dTot < 17);
            cout << "Dealer Stands." <<endl; // Dealer stands once 17 or more
            
            if (dTot > 21)                   //Check for Bust
            {
                cout<< "Dealer Bust!" <<endl;
            }
        }
        else {cout<<"Dealer wins!"<<endl<<endl;}
    // ----- Blackjack test -----
        if (pTot == 21 && dTot == 21)
        {
            cout << "Both have Blackjack - Push!" <<endl;
            push++;
        }
        else if (pTot == 21)
        {
            cout << "Player has Blackjack!" <<endl;
            win++;
        }
        else if (dTot == 21)
        {
            cout << "Dealer has Blackjack!" <<endl;
            los++;
        }
        else{
        // ----- NORMAL RESULT LOGIC -----
            if (pTot > 21)
            {
                cout << "Player Bust!" <<endl;
                los++;
            }
            else if (dTot > 21)
            {
                cout << "Dealer Bust!" <<endl;
                win++;
            }
            else if (pTot > dTot)
            {
                cout << "Player Wins!" <<endl;
                win++;
            }
            else if (pTot < dTot)
            {
                cout << "Dealer Wins!" <<endl;
                los++;
            }
            else
            {
                cout << "Push!" <<endl;
                push++;
            }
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
        {rankStr = "A";}
        else if (rank == 11)
        {rankStr = "J";}
        else if (rank == 12)
        {rankStr = "Q";}
        else if (rank == 13)
        {rankStr = "K";}
    else {rankStr = to_string(rank);}
}

//===========================================================================================================

void cardVal(int rank, int &value, int &aces)
// rank  = 1–13
// value = running total passed by reference
// aces  = how many aces are counted as 11
{
    int val = 0;        //Beginning trash value
    if (rank >= 10)     // Face cards
    {
        val = 10;
    }
    else if (rank == 1) // Ace starts as 11
    {
        val = 11;
        aces++;         // count this ace as 11
    }
    else
    {
        val = rank;
    }

    value = value + val; //Simple equation to calculate total value

    if (value > 21 && aces > 0) // If bust and we have aces counted as 11, convert one to 1
    {
        value = value - 10;
        aces--;        
    }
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