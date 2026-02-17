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
void update(int &win, int &los, int &push);
void results(int win, int los, int push);
void soloGo();                                          // runs original Project 1 solo player round
void casiGo();                                          // casino mode (table + multiplayer + betting)
int  tblSel(const int tblMin[], int tCnt);              // table select (returns index)
int  plySel();                                          // choose number of players
void plySet(string pName[], float pBank[], int pCnt);   // set names + starting bank
int  betGet(float bank, int minBet, float &bet);        // get validated bet (1=ok,0=fail)
int  plyRnd(float &bank, float bet);                    // plays 1 round, updates bank, returns result

//Execution Begins Here
int main(int argc,char **argv){
    //set random number seed
        srand(static_cast<unsigned int>(time(0)));     // seed RNG once
    
    //Declare Variables
    int opt = 0;                                   // menu option (1..3)

    while (opt != 3)                               // loop until quit chosen
    {
        cout << endl;
        cout << "1) Solo Mode" << endl;               //original game
        cout << "2) Multiplayer Casino Mode" << endl; // new: table + multiplayer + betting
        cout << "3) Quit" << endl;                    // end program
        cout << "Select: ";
        cin  >> opt;

        if (opt == 1)
        {
            soloGo();                               // run old project
        }
        else if (opt == 2)
        {
            casiGo();                               // run new casino mode
        }
        else if (opt == 3){}                        // do nothing; loop ends naturally
        else
        {
            cout << "Invalid option." << endl;      // invalid menu input
        }
    }
    return 0;                                       // normal program end
}

//===========================================================================================================

void drawCrd(int &rank, char &suit)
// rank = output rank
// suit = output suit
{
    int pick = rand() % 4;        //suit
    int num  = (rand() % 13) + 1; //number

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

void showCrd(int rank, char suit) // outputs the card after all previous functions
{
    string rankStr;
    string suitStr;

    rankNam(rank, rankStr);
    suitNam(suit, suitStr);

    cout << rankStr << " of " << suitStr << " ("<<suit<<")";
}

//===========================================================================================================

void update(int &win, int &los, int &push) // Reads previous stats from file
{
    ifstream stats;
    stats.open("stats.txt");

    string words;

    if (stats.fail())                      // file doesn't exist yet, mark everything as 0
    {
        win = 0;
        los = 0;
        push = 0;
    }
    else
    {
        stats >>words>>words>>words>>words>>words;  //words for labelling the stats
        stats >> win >> los >> push;                //input stats after the game
        stats >>words;                              //% sign
        stats.close();
    }
}

//===========================================================================================================

void results(int win, int los, int push) //writes the updated stats back into file
{
    ofstream fout;
    fout.open("stats.txt");
    
    int tot= win+los+push;                               //Total games played
    float rate = (static_cast<float>(win)/tot) *100.0;   //Win Rate
    rate=round(rate);                                    //cmath used HERE

//List for results
    fout << setw(5) << "Wins" <<setw(8) <<"Losses"<< setw(8) << "Ties" << setw(12) << "Win Rate" << endl; 
    fout << setw(5) << win << setw(8) << los << setw(8) << push << setw(11) << rate << "%" << endl;

    fout.close();
}


void soloGo(){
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
        update(win, los, push);

    // ----- OPTIONAL RESET OF STATS -----
        char reset = 'N';

        cout <<endl<< "Reset previous stats? (Y/N): "; //resets stat sheet file
        cin >> reset;

        if (reset == 'Y' || reset == 'y')
        {
            win = 0;
            los = 0;
            push = 0;

            results(win, los, push);   // overwrite file with zeros again

            cout << "Stats have been reset." <<endl<<endl;
        }

	//Mapping Process -> Input to Output
        cout<<endl<<setw(10)<<"*=== New Round ===*"<<endl<<endl; //Game start
    
        // ---- Deal 2 cards to player ----
         for (int i = 0; i < 2; i++)
            {
                drawCrd(rank, suit);
                showCrd(rank, suit);
                cardVal(rank, pTot, pAce);
                cout << endl;
            }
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
                cout <<endl;
                done = true;
            }
            else
            {
                cout << endl<< "Hit or Stand? (H/S): " <<endl;
                cin>>choice;
                switch(choice){
                    case 'H':
                    case 'h':
                        drawCrd(rank, suit);
                        showCrd(rank, suit);
                        cardVal(rank, pTot, pAce);
                        cout <<endl<< "Player Total: " << pTot << endl;
                        break;

                    case 'S':
                    case 's':
                        done = true;
                        break;

                    default:
                        cout << "Invalid input.\n";
                }
            }
        }

    //---------------- Dealer turn 17+ ----------------
        if (pTot<=21){
            cout << endl<< "*=== Dealer Turn ===*" <<endl; 
            do
            {
                if (dTot < 17)                   // Only draw if dealer is still under 17 
                {
                    drawCrd(rank, suit);
                    showCrd(rank, suit);
                    cardVal(rank, dTot, dAce);
                    dTot = dTot + value;    cout<<endl;

                    cout<<"Dealer Total = "<<dTot<<endl<<endl;
                }

            } while (dTot < 17);
            cout << "Dealer Stands." <<endl<<endl; // Dealer stands once 17 or more
        }
        else {cout<<endl<<endl;}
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
        results(win, los, push);
}

//===========================================================================================================

int tblSel(const int tblMin[], int tCnt)
{
    int pick = 0;                                          // user table pick
    int ok   = 0;                                          // 1=valid,0=bad

    while (ok == 0)                                        // keep asking until valid
    {
        cout << endl << "Choose a table:" << endl;
        for (int i = 0; i < tCnt; i++)
        {
            cout << (i + 1) << ") Min Bet $" << tblMin[i] << endl; // show min bet
        }
        cout << "Select (1-" << tCnt << "): ";
        cin  >> pick;

        if (pick >= 1 && pick <= tCnt)                     // valid range?
        {
            ok = 1;                                        // accept
        }
        else
        {
            cout << "Bad table." << endl;                  // reject
        }
    }

    return pick - 1;                                       // return index 0..tCnt-1
}

int plySel()
{
    int pCnt = 0;                                          // number of players
    int ok   = 0;                                          // 1=valid,0=bad

    while (ok == 0)                                        // keep asking until valid
    {
        cout << endl << "How many players (1-4): ";
        cin  >> pCnt;

        if (pCnt >= 1 && pCnt <= 4)                        // valid player count?
        {
            ok = 1;                                        // accept
        }
        else
        {
            cout << "Bad count." << endl;                  // reject
        }
    }

    return pCnt;                                           // return player count
}

void plySet(string pName[], float pBank[], int pCnt)
{
    for (int i = 0; i < pCnt; i++)
    {
        cout << "Player " << (i + 1) << " name: ";
        cin  >> pName[i];                                  // store name
        pBank[i] = 500.0f;                                 // start money (float)
    }
}

int betGet(float bank, int minBet, float &bet)
{
    int ok = 0;                                             // 1=good bet,0=bad

    cout << "Bank: $" << fixed << setprecision(2) << bank << endl; // show bank
    cout << "Min : $" << minBet << endl;                    // show min
    cout << "Bet : $";
    cin  >> bet;                                            // read bet

    if (bet >= static_cast<float>(minBet) && bet <= bank)   // valid range?
    {
        ok = 1;                                             // accept
    }
    else
    {
        cout << "Bad bet." << endl;                         // reject
    }

    return ok;                                              // return 1 or 0
}

int plyRnd(float &bank, float bet)
{
    // NOTE: This is the same mini-blackjack round logic style, but self-contained.
    // Return: 1=win, 0=loss, 2=push

    int  rank = 0;                                          // drawn card rank
    char suit = 'H';                                        // drawn card suit

    int pTot = 0;                                           // player total
    int dTot = 0;                                           // dealer total
    int pAce = 0;                                           // player ace count
    int dAce = 0;                                           // dealer ace count

    cout << endl << "*=== " << "Round Start" << " ===*" << endl;

    // Deal 2 to player
    for (int i = 0; i < 2; i++)
    {
        drawCrd(rank, suit);                                // draw card
        showCrd(rank, suit);                                // show card
        cardVal(rank, pTot, pAce);                          // add to player
        cout << endl;
    }
    cout << "Player Total = " << pTot << endl << endl;

    // Deal 2 to dealer
    for (int i = 0; i < 2; i++)
    {
        drawCrd(rank, suit);                                // draw card
        showCrd(rank, suit);                                // show card
        cardVal(rank, dTot, dAce);                          // add to dealer
        cout << endl;
    }
    cout << "Dealer Total = " << dTot << endl;

    // Player turn
    char act  = 'S';                                        // H or S
    int  done = 0;                                          // 0=play,1=stop

    while (done == 0)
    {
        if (pTot > 21)                                      // bust ends turn
        {
            done = 1;                                       // stop
        }
        else
        {
            cout << "Hit or Stand? (H/S): ";
            cin  >> act;

            if (act == 'H' || act == 'h')
            {
                drawCrd(rank, suit);                        // draw card
                showCrd(rank, suit);                        // show card
                cardVal(rank, pTot, pAce);                  // update total
                cout << endl << "Player Total: " << pTot << endl;
            }
            else if (act == 'S' || act == 's')
            {
                done = 1;                                   // stand ends turn
            }
            else
            {
                cout << "Bad input." << endl;               // invalid action
            }
        }
    }

    // Dealer turn if player not bust
    if (pTot <= 21)
    {
        while (dTot < 17)                                   // dealer hits under 17
        {
            drawCrd(rank, suit);                            // draw card
            showCrd(rank, suit);                            // show card
            cardVal(rank, dTot, dAce);                      // update total
            cout << endl << "Dealer Total: " << dTot << endl;
        }
    }

    // Decide result
    int res = 2;                                            // default push

    if (pTot > 21)                                          // player bust
    {
        res = 0;                                            // loss
    }
    else if (dTot > 21)                                     // dealer bust
    {
        res = 1;                                            // win
    }
    else if (pTot > dTot)                                   // higher total
    {
        res = 1;                                            // win
    }
    else if (pTot < dTot)                                   // lower total
    {
        res = 0;                                            // loss
    }
    else
    {
        res = 2;                                            // push
    }

    // Apply payout to bank
    if (res == 1)
    {
        bank = bank + bet;                                  // win adds bet
        cout << "WIN! +" << bet << endl;
    }
    else if (res == 0)
    {
        bank = bank - bet;                                  // loss subtracts bet
        cout << "LOSS! -" << bet << endl;
    }
    else
    {
        cout << "PUSH! +0" << endl;                          // tie no change
    }

    cout << "New Bank: $" << fixed << setprecision(2) << bank << endl;

    return res;                                             // return 1/0/2
}

void casiGo()
{
    // Table mins (1D array) — local, NOT global
    const int TBLCNT = 4;                                   // number of tables
    int tblMin[TBLCNT] = {5, 10, 25, 50};                   // table minimums

    // Multiplayer arrays (parallel arrays) — local, NOT global
    const int MXPLY = 4;                                    // max players
    string pName[MXPLY];                                    // player names
    float  pBank[MXPLY];                                    // player bankrolls
    float  pBet[MXPLY];                                     // player bet for round
    int    pWin[MXPLY];                                     // wins
    int    pLos[MXPLY];                                     // losses
    int    pPsh[MXPLY];                                     // pushes

    // Init stats
    for (int i = 0; i < MXPLY; i++)
    {
        pWin[i] = 0;                                        // set wins to 0
        pLos[i] = 0;                                        // set losses to 0
        pPsh[i] = 0;                                        // set pushes to 0
        pBet[i] = 0.0f;                                     // clear bet
        pBank[i] = 0.0f;                                    // clear bank
        pName[i] = "P";                                     // placeholder name
    }

    int tIdx = tblSel(tblMin, TBLCNT);                      // choose table index
    int minB = tblMin[tIdx];                                // chosen min bet

    int pCnt = plySel();                                    // choose player count
    plySet(pName, pBank, pCnt);                             // set player names + banks

    cout << endl << "Table Min Bet is $" << minB << endl;    // show chosen min

    int run = 1;                                            // 1=keep playing,0=stop

    while (run == 1)
    {
        // Check if anyone can still play
        int any = 0;                                        // 1=someone has money
        for (int i = 0; i < pCnt; i++)
        {
            if (pBank[i] >= static_cast<float>(minB))        // enough for min bet?
            {
                any = 1;                                    // at least one active
            }
        }

        if (any == 0)
        {
            cout << endl << "All players below table min. Session ends." << endl;
            run = 0;                                        // stop session
        }
        else
        {
            // Each player plays one round
            for (int i = 0; i < pCnt; i++)
            {
                cout << endl << "=== " << pName[i] << " ===" << endl;

                if (pBank[i] < static_cast<float>(minB))     // cannot afford min
                {
                    cout << "Bank too low for min bet. Skipping." << endl;
                }
                else
                {
                    int ok = 0;                              // bet ok flag

                    while (ok == 0)                          // force a valid bet
                    {
                        ok = betGet(pBank[i], minB, pBet[i]); // get bet
                    }

                    int res = plyRnd(pBank[i], pBet[i]);     // play 1 round

                    if (res == 1) pWin[i] = pWin[i] + 1;     // win count
                    if (res == 0) pLos[i] = pLos[i] + 1;     // loss count
                    if (res == 2) pPsh[i] = pPsh[i] + 1;     // push count
                }
            }

            // Ask to keep going
            char agn = 'N';                                  // play again?
            cout << endl << "Play another round? (Y/N): ";
            cin  >> agn;

            if (agn == 'Y' || agn == 'y')
            {
                run = 1;                                     // continue
            }
            else
            {
                run = 0;                                     // stop
            }
        }
    }

    // End-of-session summary
    cout << endl << "=== Session Summary ===" << endl;
    for (int i = 0; i < pCnt; i++)
    {
        cout << pName[i] << "  ";
        cout << "Bank $" << fixed << setprecision(2) << pBank[i] << "  ";
        cout << "W " << pWin[i] << "  ";
        cout << "L " << pLos[i] << "  ";
        cout << "P " << pPsh[i] << endl;
    }
}