/*   
    Author:    Josue E. Martinez
    Date:      16th February 2026
    Purpose:   BlackJack
*/

//System Libraries
#include <iostream>
#include <iomanip>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <string>
#include <ctime>

using namespace std;


// Function Prototypes

//Card / Stats 
string suitNam(char suit);
string rankNam(int rank);
void showCrd(int rank, char suit);
void cardVal(int rank, int &total, int &aces);
void update(int &win, int &los, int &push);
void results(int win, int los, int push);

//Menu Modes
void soloGo();                                       // Solo (Proj1-style stats)
void casiGo();                                       // Casino (Proj2)

//Casino helpers
int  tblSel(const int tblMin[], int tCnt);           // table select (returns index)
int  plySel();                                       // choose number of players
void plySet(string pName[], float pBank[], int pCnt);// set names + starting bank
int  betGet(float bank, int minBet, float &bet);     // get validated bet (1=ok,0=bad)

//Deck (Proj2 arrays + static) 
void dckIni(int dckRnk[], char dckSut[], int n);     // build ordered deck
void dckShf(int dckRnk[], char dckSut[], int n);     // shuffle deck
void dckDrw(const int dckRnk[], const char dckSut[], int n, int &dPos,
            int &rank, char &suit, int &tDrw);       // draw 1 card (static count)

//Table round: one dealer per round
void dlrIni(int &dTot, int &dAce, int &uRnk, char &uSut, int &hRnk, char &hSut,
            const int dckRnk[], const char dckSut[], int n, int &dPos, int &tDrw);

void dlrTrn(int &dTot, int &dAce,
            const int dckRnk[], const char dckSut[], int n, int &dPos, int &tDrw);

void plyTrn(int &pTot, int &pAce, int &bj, int &bst, float bet, float bank,
            const int dckRnk[], const char dckSut[], int n, int &dPos, int &tDrw);

int  setlRd(int pTot, int bj, int bst, int dTot, int dBj, float bet, float &bank);

void rndTbl(const string pName[], float pBank[], const float pBet[],
            int pWin[], int pLos[], int pPsh[], int pCnt, int minB,
            int dckRnk[], char dckSut[], int n, int &dPos, int &tDrw);

//Execution Begins Here
int main(int argc,char **argv){
    srand(static_cast<unsigned int>(time(0)));       // seed RNG once

    int opt = 0;                                     // menu option (1..3)

    while (opt != 3)                                 // loop until quit chosen
    {
        cout << endl;
        cout << "1) Solo Mode" << endl;     // solo round + file stats
        cout << "2) Casino Multiplayer Mode" << endl;         // table + multiplayer + betting
        cout << "3) Quit" << endl;
        cout << "Select: ";
        cin  >> opt;

        if (opt == 1)      soloGo();                 // run solo mode
        else if (opt == 2) casiGo();                 // run casino mode
        else if (opt == 3) {}
        else cout << "Bad option." << endl;          // invalid menu input
    }

    return 0;
}

// Solo Mode: uses same shared-dealer engine but 1 player, bet=0 (stats-only)
//===========================================================================================================

void soloGo()
{
    int win = 0;                                     // wins from file
    int los = 0;                                     // losses from file
    int push = 0;                                    // pushes from file

    update(win, los, push);                          // load stats

    char rst = 'N';                                  // reset choice
    cout << endl << "Reset previous stats? (Y/N): ";
    cin  >> rst;

    if (rst == 'Y' || rst == 'y')
    {
        win = 0;                                     // clear win
        los = 0;                                     // clear loss
        push = 0;                                    // clear push
        results(win, los, push);                     // save cleared file
        cout << "Stats reset." << endl;
    }

    //One-player table arrays
    const int MXPLY = 1;                             // one player
    string pName[MXPLY];                             // player name
    float  pBank[MXPLY];                             // bank (unused for solo stats)
    float  pBet[MXPLY];                              // bet (0.0 for stats-only)
    int    pWin[MXPLY];                              // local win count
    int    pLos[MXPLY];                              // local loss count
    int    pPsh[MXPLY];                              // local push count

    pName[0] = "Player";                             // set label
    pBank[0] = 0.0f;                                 // no bank changes in solo
    pBet[0]  = 0.0f;                                 // no betting in solo
    pWin[0]  = 0;                                    // clear local
    pLos[0]  = 0;                                    // clear local
    pPsh[0]  = 0;                                    // clear local

    //Deck for the round
    const int DCKCNT = 52;                           // deck size
    int  dckRnk[DCKCNT];                             // deck ranks
    char dckSut[DCKCNT];                             // deck suits
    int  dPos = 0;                                   // deck position
    int  tDrw = 0;                                   // total draws (static output)

    dckIni(dckRnk, dckSut, DCKCNT);                  // build deck
    dckShf(dckRnk, dckSut, DCKCNT);                  // shuffle deck

    //Play one table round
    rndTbl(pName, pBank, pBet, pWin, pLos, pPsh, 1, 0, dckRnk, dckSut, DCKCNT, dPos, tDrw);

    //Apply local results to file stats
    win  = win  + pWin[0];                           // add win
    los  = los  + pLos[0];                           // add loss
    push = push + pPsh[0];                           // add push

    results(win, los, push);                         // save stats
}

// Casino Mode (table mins + multiplayer + betting) - no duplicate dealer per player
//===========================================================================================================

void casiGo()
{
    //Table mins (1D array)
    const int TBLCNT = 4;                            // number of tables
    int tblMin[TBLCNT] = {5, 10, 25, 50};            // table minimums

    //Players (parallel arrays)
    const int MXPLY = 4;                             // max players
    string pName[MXPLY];                             // names
    float  pBank[MXPLY];                             // bankrolls
    float  pBet[MXPLY];                              // bets
    int    pWin[MXPLY];                              // wins
    int    pLos[MXPLY];                              // losses
    int    pPsh[MXPLY];                              // pushes

    // init stats arrays
    for (int i = 0; i < MXPLY; i++)
    {
        pName[i] = "P";                              // placeholder name
        pBank[i] = 0.0f;                             // clear bank
        pBet[i]  = 0.0f;                             // clear bet
        pWin[i]  = 0;                                // clear wins
        pLos[i]  = 0;                                // clear losses
        pPsh[i]  = 0;                                // clear pushes
    }

    int tIdx = tblSel(tblMin, TBLCNT);               // choose table index
    int minB = tblMin[tIdx];                         // chosen min bet

    int pCnt = plySel();                             // choose player count
    plySet(pName, pBank, pCnt);                      // set names + banks

    cout << endl << "Table Min Bet is $" << minB << endl;

    //Deck (shared for entire session)
    const int DCKCNT = 52;                           // deck size
    int  dckRnk[DCKCNT];                             // deck ranks
    char dckSut[DCKCNT];                             // deck suits
    int  dPos = 0;                                   // deck position
    int  tDrw = 0;                                   // total draws (static output)

    dckIni(dckRnk, dckSut, DCKCNT);                  // build deck
    dckShf(dckRnk, dckSut, DCKCNT);                  // shuffle deck

    int run = 1;                                     // 1=keep playing,0=stop

    while (run == 1)
    {
        // check if anyone can play min bet
        int any = 0;                                 // 1=someone active
        for (int i = 0; i < pCnt; i++)
        {
            if (pBank[i] >= static_cast<float>(minB)) any = 1; // active player found
        }

        if (any == 0)
        {
            cout << endl << "All players below table min. Session ends." << endl;
            run = 0;                                 // stop session
        }
        else
        {
            // get bets for all active players
            for (int i = 0; i < pCnt; i++)
            {
                pBet[i] = 0.0f;                      // clear bet each round

                cout << endl << "=== " << pName[i] << " ===" << endl;

                if (pBank[i] < static_cast<float>(minB))
                {
                    cout << "Bank too low for min bet. Skipping." << endl;
                }
                else
                {
                    int ok = 0;                      // bet ok flag

                    while (ok == 0)
                    {
                        ok = betGet(pBank[i], minB, pBet[i]); // validate bet
                    }
                }
            }

            // play shared-dealer round for all players
            rndTbl(pName, pBank, pBet, pWin, pLos, pPsh, pCnt, minB, dckRnk, dckSut, DCKCNT, dPos, tDrw);

            // ask to keep playing
            char agn = 'N';                          // play again choice
            cout << endl << "Play another round? (Y/N): ";
            cin  >> agn;

            if (agn == 'Y' || agn == 'y') run = 1;   // continue
            else run = 0;                             // stop
        }
    }

    // ---- End-of-session summary ----
    cout << endl << "=== Session Summary ===" << endl;
    for (int i = 0; i < pCnt; i++)
    {
        cout << pName[i] << "  ";
        cout << "Bank $" << fixed << setprecision(2) << pBank[i] << "  ";
        cout << "W " << pWin[i] << "  ";
        cout << "L " << pLos[i] << "  ";
        cout << "P " << pPsh[i] << endl;
    }

    cout << endl << "Total Cards Drawn: " << tDrw << endl;  // static counter output
}

// Casino helpers
//===========================================================================================================

int tblSel(const int tblMin[], int tCnt)
{
    int pick = 0;                                      // user table pick
    int ok   = 0;                                      // 1=valid,0=bad

    while (ok == 0)
    {
        cout << endl << "Choose a table:" << endl;
        for (int i = 0; i < tCnt; i++)
        {
            cout << (i + 1) << ") Min Bet $" << tblMin[i] << endl;
        }
        cout << "Select (1-" << tCnt << "): ";
        cin  >> pick;

        if (pick >= 1 && pick <= tCnt) ok = 1;
        else cout << "Bad table." << endl;
    }

    return pick - 1;                                   // return index
}

int plySel()
{
    int pCnt = 0;                                      // player count
    int ok   = 0;                                      // 1=valid, 0=bad

    while (ok == 0)
    {
        cout << endl << "How many players (1-4): ";
        cin  >> pCnt;

        if (pCnt >= 1 && pCnt <= 4) ok = 1;
        else cout << "Bad count." << endl;
    }

    return pCnt;
}

void plySet(string pName[], float pBank[], int pCnt)
{
    for (int i = 0; i < pCnt; i++)
    {
        cout << "Player " << (i + 1) << " name: ";
        cin  >> pName[i];                               // store name
        pBank[i] = 500.0f;                              // starting bank
    }
}

int betGet(float bank, int minBet, float &bet)
{
    int ok = 0;                                         // 1=good bet,0=bad

    cout << "Bank: $" << fixed << setprecision(2) << bank << endl;
    cout << "Min : $" << minBet << endl;
    cout << "Bet : $";
    cin  >> bet;

    if (bet >= static_cast<float>(minBet) && bet <= bank) ok = 1;
    else cout << "Bad bet." << endl;

    return ok;
}

// Deck (parallel arrays) + static draw counter
//===========================================================================================================

void dckIni(int dckRnk[], char dckSut[], int n)
{
    int idx = 0;                                        // deck index

    for (int s = 0; s < 4; s++)                         // 4 suits
    {
        char sut = 'H';                                 // suit char

        if (s == 0) sut = 'H';                          // Hearts
        if (s == 1) sut = 'D';                          // Diamonds
        if (s == 2) sut = 'C';                          // Clubs
        if (s == 3) sut = 'S';                          // Spades

        for (int r = 1; r <= 13; r++)                   // ranks 1-13
        {
            if (idx < n)
            {
                dckRnk[idx] = r;                        // store rank
                dckSut[idx] = sut;                      // store suit
                idx = idx + 1;                          // next slot
            }
        }
    }
}

void dckShf(int dckRnk[], char dckSut[], int n)
{
    for (int i = 0; i < n; i++)
    {
        int j = rand() % n;                              // swap index

        int  tr = dckRnk[i];                             // temp rank
        char ts = dckSut[i];                             // temp suit

        dckRnk[i] = dckRnk[j];                           // swap rank
        dckSut[i] = dckSut[j];                           // swap suit

        dckRnk[j] = tr;                                  // restore temp
        dckSut[j] = ts;                                  // restore temp
    }
}

void dckDrw(const int dckRnk[], const char dckSut[], int n, int &dPos,
            int &rank, char &suit, int &tDrw)
{
    static int drwCnt = 0;                               // static draw counter

    if (dPos >= 0 && dPos < n)
    {
        rank = dckRnk[dPos];                             // output rank
        suit = dckSut[dPos];                             // output suit
        dPos = dPos + 1;                                 // advance deck position

        drwCnt = drwCnt + 1;                             // increment static
        tDrw   = drwCnt;                                 // output current draws
    }
    else
    {
        rank = 1;                                        // safe default
        suit = 'H';                                      // safe default
    }
}

// Shared Dealer: init / turn / player turn / settle / table round
//===========================================================================================================

void dlrIni(int &dTot, int &dAce, int &uRnk, char &uSut, int &hRnk, char &hSut,
            const int dckRnk[], const char dckSut[], int n, int &dPos, int &tDrw)
{
    dTot = 0;                                            // reset dealer total
    dAce = 0;                                            // reset dealer ace count

    dckDrw(dckRnk, dckSut, n, dPos, uRnk, uSut, tDrw);    // up card
    cardVal(uRnk, dTot, dAce);                            // add value

    dckDrw(dckRnk, dckSut, n, dPos, hRnk, hSut, tDrw);    // hole card
    cardVal(hRnk, dTot, dAce);                            // add value
}

void dlrTrn(int &dTot, int &dAce,
            const int dckRnk[], const char dckSut[], int n, int &dPos, int &tDrw)
{
    int  rnk = 0;                                         // drawn rank
    char sut = 'H';                                       // drawn suit

    while (dTot < 17)
    {
        dckDrw(dckRnk, dckSut, n, dPos, rnk, sut, tDrw);   // draw from deck
        showCrd(rnk, sut);                                 // show card
        cardVal(rnk, dTot, dAce);                          // update total
        cout << endl << "Dealer Total: " << dTot << endl << endl;
    }
}

void plyTrn(int &pTot, int &pAce, int &bj, int &bst, float &bet, float bank,
            const int dckRnk[], const char dckSut[], int n, int &dPos, int &tDrw)
{
    int  rnk = 0;                                         // drawn rank
    char sut = 'H';                                       // drawn suit

    pTot = 0;                                             // reset total
    pAce = 0;                                             // reset aces as 11 count
    bj   = 0;                                             // blackjack flag
    bst  = 0;                                             // bust flag

    for (int i = 0; i < 2; i++)                           // deal 2 cards
    {
        dckDrw(dckRnk, dckSut, n, dPos, rnk, sut, tDrw);   // draw from deck
        showCrd(rnk, sut);                                 // show card
        cardVal(rnk, pTot, pAce);                          // update total
        cout << endl;
    }

    cout << "Player Total = " << pTot << endl << endl;

    if (pTot == 21)                                       // blackjack only on 2 cards
    {
        bj = 1;                                           // mark blackjack
    }
    else
    {
        char act  = 'S';                                  // action input
        int  done = 0;                                    // 0=play,1=stop

        while (done == 0)
        {
            if (pTot > 21)
            {
                bst  = 1;                                 // mark bust
                done = 1;                                 // stop loop
            }
            else
            {
                int fst  = 1;                                         // first decision flag (1=yes,0=no)
                int canD = 0;                                         // can double? (1=yes,0=no)

                // double allowed only if player can afford 2x bet
                if (bank >= (bet * 2.0f)) canD = 1;                   // enough bankroll for double

                // NOTE: blackjack already handled above; only normal hands reach here
                while (done == 0)
                {
                    if (pTot > 21)
                    {
                        bst  = 1;                                     // mark bust
                        done = 1;                                     // stop loop
                    }
                    else
                    {
                        // show correct prompt based on double eligibility + first decision
                        if (fst == 1 && canD == 1)
                        {
                            cout << "Hit, Stand, or Double? (H/S/D): "; // allow double first move
                        }
                        else
                        {
                            cout << "Hit or Stand? (H/S): ";            // normal prompt
                        }

                        cin  >> act;                                   // read action
                        cout << endl;

                        if (act == 'H' || act == 'h')
                        {
                            dckDrw(dckRnk, dckSut, n, dPos, rnk, sut, tDrw); // draw from deck
                            showCrd(rnk, sut);                               // show card
                            cardVal(rnk, pTot, pAce);                        // update total
                            cout << endl << "Player Total: " << pTot << endl << endl;

                            fst = 0;                                         // no longer first move
                        }
                        else if (act == 'S' || act == 's')
                        {
                            done = 1;                                        // stand ends
                        }
                        else if ((act == 'D' || act == 'd') && fst == 1 && canD == 1)
                        {
                            bet = bet * 2.0f;                                // double the bet
                            cout << "[Double Down] New Bet = $" << fixed << setprecision(2) << bet << endl;

                            dckDrw(dckRnk, dckSut, n, dPos, rnk, sut, tDrw);  // draw exactly one card
                            showCrd(rnk, sut);                                // show card
                            cardVal(rnk, pTot, pAce);                         // update total
                            cout << endl << "Player Total: " << pTot << endl << endl;

                            done = 1;                                         // auto-stand after 1 card
                            fst  = 0;                                         // first move done
                        }
                        else
                        {
                            cout << "Bad input." << endl;                     // invalid choice
                        }
                    }
                }
            }
        }
    }
}

int setlRd(int pTot, int bj, int bst, int dTot, int dBj, float bet, float &bank)
{
    int res = 2;                                                   // default push

    if (bst == 1)                                                  // player bust
    {
        bank = bank - bet;                                         // lose bet
        res  = 0;                                                  // loss
    }
    else if (bj == 1)                                              // player blackjack
    {
        if (dBj == 1) res = 2;                                     // push
        else
        {
            bank = bank + (bet * 1.5f);                            // 3:2 profit
            res  = 1;                                              // win
        }
    }
    else if (dBj == 1)                                             // dealer blackjack only
    {
        bank = bank - bet;                                         // lose bet
        res  = 0;                                                  // loss
    }
    else if (dTot > 21)                                            // dealer bust
    {
        bank = bank + bet;                                         // win 1:1
        res  = 1;                                                  // win
    }
    else if (pTot > dTot)                                          // higher total
    {
        bank = bank + bet;                                         // win 1:1
        res  = 1;                                                  // win
    }
    else if (pTot < dTot)                                          // lower total
    {
        bank = bank - bet;                                         // lose bet
        res  = 0;                                                  // loss
    }
    else
    {
        res = 2;                                                   // push
    }

    return res;
}

void rndTbl(const string pName[], float pBank[], const float pBet[],
            int pWin[], int pLos[], int pPsh[], int pCnt, int minB,
            int dckRnk[], char dckSut[], int n, int &dPos, int &tDrw)
{
    // reshuffle if getting low (keeps game running)
    if (dPos > 45)
    {
        dckShf(dckRnk, dckSut, n);                                  // reshuffle
        dPos = 0;                                                   // reset position
        cout << endl << "[Deck Reshuffled]" << endl;
    }

    // per-player round arrays (fixed max 4 to avoid dynamic)
    const int MXPLY = 4;                                             // max players
    int pTotA[MXPLY];                                                // totals
    int pBjA[MXPLY];                                                 // blackjack flags
    int pBstA[MXPLY];                                                // bust flags
    int pActA[MXPLY];                                                // active flags

    for (int i = 0; i < MXPLY; i++)
    {
        pTotA[i] = 0;                                                // clear total
        pBjA[i]  = 0;                                                // clear bj
        pBstA[i] = 0;                                                // clear bust
        pActA[i] = 0;                                                // clear active
    }

    // dealer hand (shared)
    int  dTot = 0;                                                   // dealer total
    int  dAce = 0;                                                   // dealer aces as 11
    int  uRnk = 0;                                                   // up rank
    char uSut = 'H';                                                 // up suit
    int  hRnk = 0;                                                   // hole rank
    char hSut = 'H';                                                 // hole suit

    dlrIni(dTot, dAce, uRnk, uSut, hRnk, hSut, dckRnk, dckSut, n, dPos, tDrw);

    cout << endl << "=== Dealer Up Card ===" << endl;
    showCrd(uRnk, uSut);                                             // show up card
    cout << endl << "[Hole Card Hidden]" << endl << endl;

    // player turns
    for (int i = 0; i < pCnt; i++)
    {
        cout << endl << "=== " << pName[i] << " ===" << endl;

        if (pBank[i] < static_cast<float>(minB))
        {
            cout << "Bank too low for min bet. Skipping." << endl;
        }
        else
        {
            int pTot = 0;                                            // player total
            int pAce = 0;                                            // player aces
            int bj   = 0;                                            // bj flag
            int bst  = 0;                                            // bust flag

            plyTrn(pTot, pAce, bj, bst, pBet[i], pBank[i], dckRnk, dckSut, n, dPos, tDrw); // pass bet by ref

            pTotA[i] = pTot;                                         // store total
            pBjA[i]  = bj;                                           // store bj
            pBstA[i] = bst;                                          // store bust
            pActA[i] = 1;                                            // mark active
        }
    }

    // reveal dealer and maybe play
    cout << endl << "=== Dealer Reveal ===" << endl;
    showCrd(hRnk, hSut);                                             // reveal hole
    cout << endl << "Dealer Total = " << dTot << endl << endl;

    int dBj = 0;                                                     // dealer blackjack
    if (dTot == 21) dBj = 1;                                         // 2-card bj

    int need = 0;                                                    // need dealer play 
    for (int i = 0; i < pCnt; i++)
    {
        if (pActA[i] == 1 && pBstA[i] == 0 && pBjA[i] == 0) need = 1; // normal hand exists
    }

    if (dBj == 0 && need == 1)
    {
        cout << "*=== Dealer Turn ===*" << endl;
        dlrTrn(dTot, dAce, dckRnk, dckSut, n, dPos, tDrw);            // dealer hits
    }

    // settle each player vs same dealer
    for (int i = 0; i < pCnt; i++)
    {
        if (pActA[i] == 1)
        {
            int res = setlRd(pTotA[i], pBjA[i], pBstA[i], dTot, dBj, pBet[i], pBank[i]);

            if (res == 1) pWin[i] = pWin[i] + 1;                     // win count
            if (res == 0) pLos[i] = pLos[i] + 1;                     // loss count
            if (res == 2) pPsh[i] = pPsh[i] + 1;                     // push count
        }
    }
}

// Card naming / printing / value
//===========================================================================================================

string suitNam(char suit)
{
    if (suit == 'H') return "Hearts";
    if (suit == 'D') return "Diamonds";
    if (suit == 'C') return "Clubs";
    return "Spades";
}

string rankNam(int rank)
{
    if (rank == 1)  return "Ace";
    if (rank == 11) return "Jack";
    if (rank == 12) return "Queen";
    if (rank == 13) return "King";
    return to_string(rank);
}

void showCrd(int rank, char suit)
{
    cout << rankNam(rank) << " of " << suitNam(suit);                // show card
}

void cardVal(int rank, int &total, int &aces)
{
    int val = rank;                                                  // default

    if (rank > 10) val = 10;                                         // face cards
    if (rank == 1)                                                   // ace
    {
        val = 11;                                                    // start as 11
        aces = aces + 1;                                             // track ace-as-11
    }

    total = total + val;                                             // add to total

    while (total > 21 && aces > 0)                                   // convert ace 11->1 as needed
    {
        total = total - 10;                                          // reduce total by 10
        aces  = aces - 1;                                            // one ace converted
    }
}


//===========================================================================================================

void update(int &win, int &los, int &push)
{
    ifstream fin("stats.txt");                                       // open file
    if (fin)
    {
        fin >> win >> los >> push;                                   // read stats
    }
    fin.close();                                                     // close file
}

void results(int win, int los, int push)
{
    ofstream fout("stats.txt");                                      // write file
    fout << win << " " << los << " " << push;                        // save stats
    fout.close();                                                    // close file
}
