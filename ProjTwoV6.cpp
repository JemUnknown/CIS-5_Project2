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
void dlrIni(int &dTot, int &dAce, int &uRnk, char &uSut, int &hRnk, char &hSut);    // deal dealer once
void dlrTrn(int &dTot, int &dAce);                                                  // dealer hits to 17+
void plyTrn(int &pTot, int &pAce, int &bj, int &bst);                               // player plays 1 hand
int  setlRd(int pTot, int bj, int bst, int dTot, int dBj, float bet, float &bank);  // settle bet vs dealer
//V6 Deck Prototypes
void dckIni(int dckRnk[], char dckSut[], int n);                               // build ordered deck
void dckShf(int dckRnk[], char dckSut[], int n);                               // shuffle deck
void dckDrw(const int dckRnk[], const char dckSut[], int n, int &dPos,
            int &rank, char &suit, int &tDrw);                                 // draw 1 card (static count)
//V6 Overloads: same functions, but drawing from deck
void dlrIni(int &dTot, int &dAce, int &uRnk, char &uSut, int &hRnk, char &hSut,
            const int dckRnk[], const char dckSut[], int n, int &dPos, int &tDrw);
void dlrTrn(int &dTot, int &dAce,
            const int dckRnk[], const char dckSut[], int n, int &dPos, int &tDrw);
void plyTrn(int &pTot, int &pAce, int &bj, int &bst,
            const int dckRnk[], const char dckSut[], int n, int &dPos, int &tDrw);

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

    // ---- Deal 1 Cards to Dealer ----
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
    cin  >> bet;  
    cout<<endl;                                          // read bet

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

    // Deal 1 to dealer
    for (int i = 0; i < 1; i++)
    {
        drawCrd(rank, suit);                                // draw card
        showCrd(rank, suit);                                // show card
        cardVal(rank, dTot, dAce);                          // add to dealer
        cout << endl;
    }
    cout << "Dealer Total = " << dTot << endl;

    // Player turn
    char act  = 'S';                                        // H or S action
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
            cout<<endl;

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
            cout << endl << "Dealer Total: " << dTot << endl <<endl;
        }
    }

    // Decide result
    int pBj = 0;                                       // player blackjack flag
    int dBj = 0;                                       // dealer blackjack flag
    
    if (pBj == 1)                                      // if player has blackjack
    {
        if (dBj == 1)                                  // both blackjack
        {
            cout << "Both Blackjack - PUSH!" << endl;  // push
            return 2;                                  // push result
        }
        else
        {
            bank = bank + (bet * 1.5f);                // 3:2 PROFIT (since bet not removed)
            cout << "BLACKJACK! +" << (bet * 1.5f) << endl;
            cout << "New Bank: $" << fixed << setprecision(2) << bank << endl;
            return 1;                                  // win result
        }
    }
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
        cout << "PUSH! + $0" << endl;                          // tie no change
    }

    cout << "New Bank: $" << fixed << setprecision(2) << bank << endl;

    return res;                                             // return 1/0/2
}

//===========================================================================================================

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

    cout << endl << "Table Min Bet is $" << minB << endl;   // show chosen min

    //shared deck for entire table
    const int DCKCNT = 52;                                  // deck size
    int  dckRnk[DCKCNT];                                    // deck ranks (parallel)
    char dckSut[DCKCNT];                                    // deck suits (parallel)
    int  dPos = 0;                                          // deck position
    int  tDrw = 0;                                          // total draws (from static)

    // build + shuffle deck once per session
    dckIni(dckRnk, dckSut, DCKCNT);                         // create ordered deck
    dckShf(dckRnk, dckSut, DCKCNT);                         // shuffle deck
    dPos = 0;                                               // start at top

    int run = 1;                                            // 1=keep playing,0=stop

    while (run == 1)
    {
        // Check if anyone can still play
        int any = 0;                                        // 1=someone has money
        for (int i = 0; i < pCnt; i++)
        {
            if (pBank[i] >= static_cast<float>(minB))       // enough for min bet?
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
                // ---------------- Shared Dealer Round ----------------

            int pTotA[MXPLY];                                  // player totals this round
            int pBjA[MXPLY];                                   // blackjack flags
            int pBstA[MXPLY];                                  // bust flags
            int pActA[MXPLY];                                  // active flags (1=played,0=skipped)

            for (int i = 0; i < pCnt; i++)
            {
                pTotA[i] = 0;                                  // clear total
                pBjA[i]  = 0;                                  // clear blackjack
                pBstA[i] = 0;                                  // clear bust
                pActA[i] = 0;                                  // mark not active
            }

            // Deal ONE dealer hand for the whole table
            int  dTot = 0;                                     // dealer total
            int  dAce = 0;                                     // dealer ace count
            int  uRnk = 0;                                     // dealer up rank
            char uSut = 'H';                                   // dealer up suit
            int  hRnk = 0;                                     // dealer hole rank
            char hSut = 'H';                                   // dealer hole suit

            // reshuffle if deck is getting low
            if (dPos > 45)                                          // near end of deck
            {
                dckShf(dckRnk, dckSut, DCKCNT);                      // reshuffle
                dPos = 0;                                            // reset position
                cout << endl << "[Deck Reshuffled]" << endl;         // notify user
            }
            
            dlrIni(dTot, dAce, uRnk, uSut, hRnk, hSut, dckRnk, dckSut, DCKCNT, dPos, tDrw);     // deal dealer

            cout << endl << "=== Dealer Up Card ===" << endl;
            showCrd(uRnk, uSut);                                // show only up card
            cout << endl << "[Hole Card Hidden]" << endl << endl;

            // Players take turns (same dealer)
            for (int i = 0; i < pCnt; i++)
            {
                cout << endl << "=== " << pName[i] << " ===" << endl;

                if (pBank[i] < static_cast<float>(minB))        // cannot afford min bet
                {
                    cout << "Bank too low for min bet. Skipping." << endl;
                    pActA[i] = 0;                               // not active
                }
                else
                {
                    int ok = 0;                                 // bet ok flag
                    while (ok == 0)                             // force valid bet
                    {
                        ok = betGet(pBank[i], minB, pBet[i]);   // get bet
                    }

                    int pTot = 0;                               // player total
                    int pAce = 0;                               // player ace count
                    int bj   = 0;                               // blackjack flag
                    int bst  = 0;                               // bust flag

                    plyTrn(pTot, pAce, bj, bst, dckRnk, dckSut, DCKCNT, dPos, tDrw);  //Player Turn

                    pTotA[i] = pTot;                            // store total
                    pBjA[i]  = bj;                              // store blackjack
                    pBstA[i] = bst;                             // store bust
                    pActA[i] = 1;                               // mark active
                }
            }

            // Reveal dealer hole card and play dealer ONCE if needed
            cout << endl << "=== Dealer Reveal ===" << endl;
            showCrd(hRnk, hSut);                                // reveal hole card
            cout << endl << "Dealer Total = " << dTot << endl << endl;

            // dealer blackjack flag (only 2-card blackjack possible here)
            int dBj = 0;                                        // dealer blackjack flag
            if (dTot == 21)
            {
                dBj = 1;                                        // dealer has blackjack
            }

            int need = 0;                                       // any player needs dealer turn?
            for (int i = 0; i < pCnt; i++)
            {
                if (pActA[i] == 1 && pBstA[i] == 0 && pBjA[i] == 0)
                {
                    need = 1;                                   // at least one normal hand
                }
            }

            if (dBj == 0 && need == 1)                          // dealer plays only if needed
            {
                cout << "*=== Dealer Turn ===*" << endl;
                dlrTrn(dTot, dAce, dckRnk, dckSut, DCKCNT, dPos, tDrw);   // dealer draws from deck
            }

            // Settle each active player vs SAME dealer total
            for (int i = 0; i < pCnt; i++)
            {
                if (pActA[i] == 1)
                {
                    int res = setlRd(pTotA[i], pBjA[i], pBstA[i], dTot, dBj, pBet[i], pBank[i]);

                    if (res == 1) pWin[i] = pWin[i] + 1;        // win count
                    if (res == 0) pLos[i] = pLos[i] + 1;        // loss count
                    if (res == 2) pPsh[i] = pPsh[i] + 1;        // push count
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
        cout << endl << "Total Cards Drawn: " << tDrw << endl;   // static draw counter output
    }
}

//===========================================================================================================

void dlrIni(int &dTot, int &dAce, int &uRnk, char &uSut, int &hRnk, char &hSut)
{
    dTot = 0;                                      // reset dealer total
    dAce = 0;                                      // reset dealer ace count

    drawCrd(uRnk, uSut);                           // dealer up card
    cardVal(uRnk, dTot, dAce);                     // add value to dealer

    drawCrd(hRnk, hSut);                           // dealer hole card
    cardVal(hRnk, dTot, dAce);                     // add value to dealer
}

//===========================================================================================================

void dlrTrn(int &dTot, int &dAce)
{
    int  rnk = 0;                                  // drawn rank
    char sut = 'H';                                // drawn suit

    while (dTot < 17)                              // dealer hits under 17
    {
        drawCrd(rnk, sut);                         // draw card
        showCrd(rnk, sut);                         // show card
        cardVal(rnk, dTot, dAce);                  // update total
        cout << endl << "Dealer Total: " << dTot << endl << endl;
    }
}

//===========================================================================================================

void plyTrn(int &pTot, int &pAce, int &bj, int &bst)
{
    int  rnk = 0;                                  // drawn rank
    char sut = 'H';                                // drawn suit

    pTot = 0;                                      // reset player total
    pAce = 0;                                      // reset ace count
    bj   = 0;                                      // blackjack flag
    bst  = 0;                                      // bust flag

    // deal 2 cards to player
    for (int i = 0; i < 2; i++)
    {
        drawCrd(rnk, sut);                         // draw card
        showCrd(rnk, sut);                         // show card
        cardVal(rnk, pTot, pAce);                  // add to total
        cout << endl;
    }

    cout << "Player Total = " << pTot << endl << endl;

    // blackjack check (only on first 2 cards)
    if (pTot == 21)
    {
        bj = 1;                                    // mark blackjack
    }
    else
    {
        char act  = 'S';                           // action input
        int  done = 0;                             // 0=play,1=stop 

        while (done == 0)                          // play until stand/bust
        {
            if (pTot > 21)                         // bust ends
            {
                bst  = 1;                          // mark bust
                done = 1;                          // stop loop
            }
            else
            {
                cout << "Hit or Stand? (H/S): ";
                cin  >> act;
                cout << endl;

                if (act == 'H' || act == 'h')
                {
                    drawCrd(rnk, sut);             // draw card
                    showCrd(rnk, sut);             // show card
                    cardVal(rnk, pTot, pAce);      // update total
                    cout << endl << "Player Total: " << pTot << endl << endl;
                }
                else if (act == 'S' || act == 's')
                {
                    done = 1;                      // stand ends
                }
                else
                {
                    cout << "Bad input." << endl;  // invalid choice
                }
            }
        }
    }
}

//===========================================================================================================

int setlRd(int pTot, int bj, int bst, int dTot, int dBj, float bet, float &bank)
{
    int res = 2;                                   // 2=push default

    if (bst == 1)                                  // player bust
    {
        bank = bank - bet;                         // lose bet
        res  = 0;                                  // loss
    }
    else if (bj == 1)                              // player blackjack
    {
        if (dBj == 1)                              // dealer blackjack too
        {
            res = 2;                               // push
        }
        else
        {
            bank = bank + (bet * 1.5f);            // 3:2 profit
            res  = 1;                              // win
        }
    }
    else if (dBj == 1)                             // dealer blackjack only
    {
        bank = bank - bet;                         // lose bet
        res  = 0;                                  // loss
    }
    else if (dTot > 21)                            // dealer bust
    {
        bank = bank + bet;                         // win 1:1
        res  = 1;                                  // win
    }
    else if (pTot > dTot)                          // higher total wins
    {
        bank = bank + bet;                         // win 1:1
        res  = 1;                                  // win
    }
    else if (pTot < dTot)                          // lower total loses
    {
        bank = bank - bet;                         // lose bet
        res  = 0;                                  // loss
    }
    else
    {
        res  = 2;                                  // push
    }

    return res;                                    // 1=win,0=loss,2=push
}

//===========================================================================================================

void dckIni(int dckRnk[], char dckSut[], int n)
{
    int idx = 0;                                          // deck index (0..51)

    for (int s = 0; s < 4; s++)                            // 4 suits
    {
        char sut = 'H';                                   // suit char holder

        if (s == 0) sut = 'H';                             // Hearts
        if (s == 1) sut = 'D';                             // Diamonds
        if (s == 2) sut = 'C';                             // Clubs
        if (s == 3) sut = 'S';                             // Spades

        for (int r = 1; r <= 13; r++)                      // ranks 1..13 (Ace..King)
        {
            if (idx < n)                                   // safety check
            {
                dckRnk[idx] = r;                            // store rank
                dckSut[idx] = sut;                          // store suit
                idx = idx + 1;                              // next slot
            }
        }
    }
}

//===========================================================================================================

void dckShf(int dckRnk[], char dckSut[], int n)
{
    for (int i = 0; i < n; i++)                             // shuffle all cards
    {
        int j = rand() % n;                                 // random swap index

        int  tr = dckRnk[i];                                // temp rank
        char ts = dckSut[i];                                // temp suit

        dckRnk[i] = dckRnk[j];                               // swap rank
        dckSut[i] = dckSut[j];                               // swap suit

        dckRnk[j] = tr;                                     // swap back temp
        dckSut[j] = ts;                                     // swap back temp
    }
}

//===========================================================================================================

void dckDrw(const int dckRnk[], const char dckSut[], int n, int &dPos,
            int &rank, char &suit, int &tDrw)
{
    static int drwCnt = 0;                                  // total draws this session (static req)

    if (dPos >= 0 && dPos < n)                              // valid position?
    {
        rank = dckRnk[dPos];                                // output rank
        suit = dckSut[dPos];                                // output suit
        dPos = dPos + 1;                                    // advance deck position

        drwCnt = drwCnt + 1;                                // increment static draw counter
        tDrw   = drwCnt;                                    // pass current total draws out
    }
    else
    {
        // If we ever get here, caller forgot to reshuffle/reset dPos
        rank = 1;                                           // safe default Ace
        suit = 'H';                                         // safe default suit
    }
}

//===========================================================================================================

void dlrIni(int &dTot, int &dAce, int &uRnk, char &uSut, int &hRnk, char &hSut,
            const int dckRnk[], const char dckSut[], int n, int &dPos, int &tDrw)
{
    dTot = 0;                                               // reset dealer total
    dAce = 0;                                               // reset dealer ace count

    dckDrw(dckRnk, dckSut, n, dPos, uRnk, uSut, tDrw);       // dealer up card
    cardVal(uRnk, dTot, dAce);                               // add value

    dckDrw(dckRnk, dckSut, n, dPos, hRnk, hSut, tDrw);       // dealer hole card
    cardVal(hRnk, dTot, dAce);                               // add value
}

//===========================================================================================================

void dlrTrn(int &dTot, int &dAce,
            const int dckRnk[], const char dckSut[], int n, int &dPos, int &tDrw)
{
    int  rnk = 0;                                            // drawn rank
    char sut = 'H';                                          // drawn suit

    while (dTot < 17)                                        // dealer hits under 17
    {
        dckDrw(dckRnk, dckSut, n, dPos, rnk, sut, tDrw);      // draw from deck
        showCrd(rnk, sut);                                    // show card
        cardVal(rnk, dTot, dAce);                             // update total
        cout << endl << "Dealer Total: " << dTot << endl << endl;
    }
}

//===========================================================================================================

void plyTrn(int &pTot, int &pAce, int &bj, int &bst,
            const int dckRnk[], const char dckSut[], int n, int &dPos, int &tDrw)
{
    int  rnk = 0;                                            // drawn rank
    char sut = 'H';                                          // drawn suit

    pTot = 0;                                                // reset player total
    pAce = 0;                                                // reset ace count
    bj   = 0;                                                // blackjack flag
    bst  = 0;                                                // bust flag

    for (int i = 0; i < 2; i++)                              // deal 2 cards
    {
        dckDrw(dckRnk, dckSut, n, dPos, rnk, sut, tDrw);      // draw from deck
        showCrd(rnk, sut);                                    // show card
        cardVal(rnk, pTot, pAce);                             // add to total
        cout << endl;
    }

    cout << "Player Total = " << pTot << endl << endl;

    if (pTot == 21)                                          // blackjack on first 2 cards
    {
        bj = 1;                                              // mark blackjack
    }
    else
    {
        char act  = 'S';                                     // action input
        int  done = 0;                                       // 0=play,1=stop

        while (done == 0)                                    // hit/stand loop
        {
            if (pTot > 21)                                   // bust ends
            {
                bst  = 1;                                    // mark bust
                done = 1;                                    // stop loop
            }
            else
            {
                cout << "Hit or Stand? (H/S): ";
                cin  >> act;
                cout << endl;

                if (act == 'H' || act == 'h')
                {
                    dckDrw(dckRnk, dckSut, n, dPos, rnk, sut, tDrw); // draw from deck
                    showCrd(rnk, sut);                              // show card
                    cardVal(rnk, pTot, pAce);                       // update total
                    cout << endl << "Player Total: " << pTot << endl << endl;
                }
                else if (act == 'S' || act == 's')
                {
                    done = 1;                                       // stand ends
                }
                else
                {
                    cout << "Bad input." << endl;                   // invalid choice
                }
            }
        }
    }
}