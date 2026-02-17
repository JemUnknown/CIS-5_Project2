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
#include <vector>

using namespace std;


// Function Prototypes

//Card / Stats 
string suitNam(char suit);
string rankNam(int rank);
void showCrd(int rank, char suit);
void cardVal(int rank, int &total, int &aces);
void update(int &win, int &los, int &push);
void results(int win, int los, int push);                                // default stats file
void results(int win, int los, int push, const string &fn);                  // overload (custom file)


//Checklist Finishers (Logs/2D/Sort/Search)
void shwLog(const vector<string> &log, int lim = 25);                // print round log (default arg)
void shwTab(const char tab[][4], const int dTab[], int rCnt, int pCnt, const string pName[]); // print 2D table

void cpyArr(const string sIn[], const float bIn[], const int wIn[], const int lIn[], const int pIn[],
            string sOut[], float bOut[], int wOut[], int lOut[], int pOut[], int n);          // copy stats

void swpAll(string pName[], float pBank[], int pWin[], int pLos[], int pPsh[], int i, int j); // swap parallel
void bubSor(string pName[], float pBank[], int pWin[], int pLos[], int pPsh[], int n);        // bubble sort by bank
void selSor(string pName[], float pBank[], int pWin[], int pLos[], int pPsh[], int n);        // selection sort by wins

int  linSrc(const string pName[], int n, const string key);                                    // linear search
int  binSrc(const string pName[], int n, const string key);                                    // binary search (sorted names)
void nmSor(string pName[], float pBank[], int pWin[], int pLos[], int pPsh[], int n);          // sort by name (for binary)
//Menu Modes
void soloGo();                                       // Solo 
void casiGo();                                       // Casino 

//Casino helpers
int  tblSel(const int tblMin[], int tCnt);           // table select (returns index)
int  plySel();                                       // choose number of players
void plySet(string pName[], float pBank[], int pCnt);// set names + starting bank
int  betGet(float bank, int minBet, float &bet);     // get validated bet (1=ok,0=bad)

//Deck 
void dckIni(int dckRnk[], char dckSut[], int n);     // build ordered deck
void dckShf(int dckRnk[], char dckSut[], int n);     // shuffle deck
void dckDrw(const int dckRnk[], const char dckSut[], int n, int &dPos,
            int &rank, char &suit, int &tDrw);       // draw 1 card (static count)

//Table round: one dealer per round
void dlrIni(int &dTot, int &dAce, int &uRnk, char &uSut, int &hRnk, char &hSut,
            const int dckRnk[], const char dckSut[], int n, int &dPos, int &tDrw);

void dlrTrn(int &dTot, int &dAce,
            const int dckRnk[], const char dckSut[], int n, int &dPos, int &tDrw);

void plyTrn(int &pTot, int &pAce, int &bj, int &bst, float &bet, float bank,
            int r1, char s1, int r2, char s2, int bjOk,
            const int dckRnk[], const char dckSut[], int n, int &dPos, int &tDrw);

int  setlRd(int pTot, int bj, int bst, int dTot, int dBj, float bet, float &bank);

void rndTbl(const string pName[], float pBank[], const float pBet[],
            int pWin[], int pLos[], int pPsh[], int pCnt, int minB,
            int dckRnk[], char dckSut[], int n, int &dPos, int &tDrw, char rRes[], int &dOut);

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

        switch (opt)                                  // switch required by checklist
        {
            case 1: soloGo(); break;                   // solo mode
            case 2: casiGo(); break;                   // casino mode
            case 3: exit(0);                           // exit() required by checklist
            default: cout << "Invalid option." << endl; // invalid menu input
        }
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

    //Round log + 2D table
    vector<string> log;                             // vector round history
    const int MAXRND = 25;                           // max rounds to store
    char tab[MAXRND][4];                             // 2D results table (W/L/P/-) up to 4 players
    int  dTab[MAXRND];                               // dealer totals per round
    int  rCnt = 0;                                   // rounds stored

    for (int r = 0; r < MAXRND; r++)                 // init table
    {
        dTab[r] = 0;                                 // clear dealer total
        for (int c = 0; c < 4; c++) tab[r][c] = '-'; // clear cell
    }

    //Play one table round
        char rRes[4] = {'-','-','-','-'};             // round result
    int  dOut = 0;                                    // dealer total
    rndTbl(pName, pBank, pBet, pWin, pLos, pPsh, 1, 0, dckRnk, dckSut, DCKCNT, dPos, tDrw, rRes, dOut);

    //Apply local results to file stats
    win  = win  + pWin[0];                           // add win
    los  = los  + pLos[0];                           // add loss
    push = push + pPsh[0];                           // add push

    results(win, los, push);                         // save stats
}

// Casino Mode (table mins + multiplayer + betting)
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

    //Round log + 2D table 
    vector<string> log;                              // vector round history
    const int MAXRND = 25;                           // max rounds to store
    char tab[MAXRND][4];                             // 2D results table (W/L/P/-) up to 4 players
    int  dTab[MAXRND];                               // dealer totals per round
    int  rCnt = 0;                                   // rounds stored

    for (int r = 0; r < MAXRND; r++)                 // init table
    {
        dTab[r] = 0;                                 // clear dealer total
        for (int c = 0; c < 4; c++) tab[r][c] = '-'; // clear cell
    }

    int run = 1;                                     // 1=keep playing, 0=stop

    while (run == 1)
    {
        // check if anyone can play min bet
        int any = 0;                                 // 1 = someone active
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
                        char rRes[4] = {'-','-','-','-'};       // per-player round result
            int  dOut = 0;                              // dealer total this round
            rndTbl(pName, pBank, pBet, pWin, pLos, pPsh, pCnt, minB, dckRnk, dckSut, DCKCNT, dPos, tDrw, rRes, dOut);

            // store log + 2D table (up to MAXRND)
            if (rCnt < MAXRND)
            {
                dTab[rCnt] = dOut;                      // save dealer total
                for (int i = 0; i < pCnt; i++) tab[rCnt][i] = rRes[i]; // save results

                // build one-line log entry
                string ln = "R" + to_string(rCnt + 1) + ": D=" + to_string(dOut) + " | ";
                for (int i = 0; i < pCnt; i++)
                {
                    ln += pName[i] + ":";
                    ln += rRes[i];
                    if (i < pCnt - 1) ln += " ";
                }
                log.push_back(ln);                      // add to vector

                rCnt = rCnt + 1;                         // next round
            }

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
        cout << "Bank: " << fixed << setprecision(2) << setw(8) << "$" << pBank[i] << "  ||  ";
        cout << setw(2) << "W: " << setw(2) << pWin[i] << "  ||  ";
        cout << setw(2) << "L: " << setw(2) << pLos[i] << "  ||  ";
        cout << setw(2) << "P: " << setw(2) << pPsh[i] << endl;
    }

    cout << endl << "Total Cards Drawn: " << tDrw << endl;  // static counter output

    //Checklist Menu (view log/table/leaderboards/search)
    int opt = 0;                                       // menu option
    while (opt != 6)
    {
        cout << endl << "=== Stats Menu ===" << endl;
        cout << "1) View Round Log" << endl;
        cout << "2) View Round Table (2D)" << endl;
        cout << "3) Leaderboard by Bank (Bubble)" << endl;
        cout << "4) Leaderboard by Wins (Selection)" << endl;
        cout << "5) Find Player (Linear/Binary)" << endl;
        cout << "6) Exit to Main Menu" << endl;
        cout << "Select: ";
        cin  >> opt;

        if (opt == 1)
        {
            shwLog(log);                                 // vector print
        }
        else if (opt == 2)
        {
            shwTab(tab, dTab, rCnt, pCnt, pName);         // 2D table print
        }
        else if (opt == 3)
        {
            string n2[4]; float b2[4]; int w2[4]; int l2[4]; int p2[4]; // copies
            cpyArr(pName, pBank, pWin, pLos, pPsh, n2, b2, w2, l2, p2, pCnt);
            bubSor(n2, b2, w2, l2, p2, pCnt);              // bubble sort by bank

            cout << endl << "=== Bank Leaderboard ===" << endl;
            for (int i = 0; i < pCnt; i++)
            {
                cout << (i + 1) << ") " << n2[i] << "  $" << fixed << setprecision(2) << b2[i] << endl;
            }
        }
        else if (opt == 4)
        {
            string n2[4]; float b2[4]; int w2[4]; int l2[4]; int p2[4]; // copies
            cpyArr(pName, pBank, pWin, pLos, pPsh, n2, b2, w2, l2, p2, pCnt);
            selSor(n2, b2, w2, l2, p2, pCnt);              // selection sort by wins

            cout << endl << "=== Wins Leaderboard ===" << endl;
            for (int i = 0; i < pCnt; i++)
            {
                cout << (i + 1) << ") " << n2[i] << "  W " << w2[i] << "  L " << l2[i] << "  P " << p2[i] << endl;
            }
        }
        else if (opt == 5)
        {
            string key;                                    // search key
            cout << "Enter name: ";
            cin  >> key;

            int idx = linSrc(pName, pCnt, key);            // linear search
            if (idx >= 0)
            {
                cout << "Linear: " << key << " found. Bank $" << fixed << setprecision(2) << pBank[idx]
                     << "  W " << pWin[idx] << "  L " << pLos[idx] << "  P " << pPsh[idx] << endl;
            }
            else
            {
                cout << "Linear: not found." << endl;
            }

            // binary search requires sorted-by-name copy
            string n2[4]; float b2[4]; int w2[4]; int l2[4]; int p2[4];
            cpyArr(pName, pBank, pWin, pLos, pPsh, n2, b2, w2, l2, p2, pCnt);
            nmSor(n2, b2, w2, l2, p2, pCnt);               // sort by name

            int jdx = binSrc(n2, pCnt, key);               // binary search
            if (jdx >= 0)
            {
                cout << "Binary: " << key << " found. Bank $" << fixed << setprecision(2) << b2[jdx]
                     << "  W " << w2[jdx] << "  L " << l2[jdx] << "  P " << p2[jdx] << endl;
            }
            else
            {
                cout << "Binary: not found." << endl;
            }
        }
        else if (opt == 6)
        {
            // exit menu
        }
        else
        {
            cout << "Invalid option." << endl;
        }
    }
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
        else cout << "Invalid table." << endl;
    }

    return pick - 1;                                   // return index
}

int plySel()
{
    int pCnt = 0;                                      // player count

    do                                                  // do-while required by checklist
    {
        cout << endl << "How many players (1-4): ";
        cin  >> pCnt;

        if (pCnt < 1 || pCnt > 4) cout << "Invalid count." << endl;
    }
    while (pCnt < 1 || pCnt > 4);                       // repeat until valid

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
    else cout << "Invalid bet." << endl;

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
            int r1, char s1, int r2, char s2, int bjOk,
            const int dckRnk[], const char dckSut[], int n, int &dPos, int &tDrw)
{
    int  rnk = 0;                                         // drawn rank
    char sut = 'H';                                       // drawn suit

    pTot = 0;                                             // reset total
    pAce = 0;                                             // reset ace count
    bj   = 0;                                             // blackjack flag
    bst  = 0;                                             // bust flag

    // show + count the two starting cards (already dealt by caller)
    showCrd(r1, s1);                                      // show card 1
    cout << endl;
    cardVal(r1, pTot, pAce);                              // add card 1

    showCrd(r2, s2);                                      // show card 2
    cout << endl;
    cardVal(r2, pTot, pAce);                              // add card 2

    cout << "Player Total = " << pTot << endl << endl;

    // blackjack only if allowed (normal hand only; split hands pass bjOk=0)
    if (bjOk == 1 && pTot == 21)
    {
        bj = 1;                                           // mark blackjack
    }
    else
    {
        char act  = 'S';                                  // action input
        int  done = 0;                                    // 0=play,1=stop
        int  fst  = 1;                                    // first decision flag
        int  canD = 0;                                    // can double? (1=yes,0=no)

        // can double only if player can cover adding one more bet
        if (bank >= (bet * 2.0f)) canD = 1;               // enough bank for double

        while (done == 0)
        {
            if (pTot > 21)
            {
                bst  = 1;                                 // bust
                done = 1;                                 // stop
            }
            else
            {
                // first move + can double => show D option
                if (fst == 1 && canD == 1)
                {
                    cout << "Hit, Stand, or Double? (H/S/D): ";
                }
                else
                {
                    cout << "Hit or Stand? (H/S): ";
                }

                cin  >> act;
                cout << endl;

                if (act == 'H' || act == 'h')
                {
                    dckDrw(dckRnk, dckSut, n, dPos, rnk, sut, tDrw);   // draw
                    showCrd(rnk, sut);                                 // show
                    cout << endl;
                    cardVal(rnk, pTot, pAce);                          // update
                    cout << "Player Total: " << pTot << endl << endl;

                    fst = 0;                                           // not first move now
                }
                else if (act == 'S' || act == 's')
                {
                    done = 1;                                          // stand ends
                }
                else if ((act == 'D' || act == 'd') && fst == 1 && canD == 1)
                {
                    bet = bet * 2.0f;                                  // double bet
                    cout << "[Double Down] New Bet = $" << fixed << setprecision(2) << bet << endl;

                    dckDrw(dckRnk, dckSut, n, dPos, rnk, sut, tDrw);    // draw one card
                    showCrd(rnk, sut);                                  // show card
                    cout << endl;
                    cardVal(rnk, pTot, pAce);                           // update total
                    cout << "Player Total: " << pTot << endl << endl;

                    done = 1;                                           // auto-stand
                    fst  = 0;                                           // first move done
                }
                else
                {
                    cout << "Invalid input." << endl;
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
            int dckRnk[], char dckSut[], int n, int &dPos, int &tDrw, char rRes[], int &dOut)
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
    const int HMAX = 2;                                             // max hands (split)
    int   pTotA[MXPLY][HMAX];                                       // totals per hand
    int   pBjA[MXPLY][HMAX];                                        // bj flags per hand
    int   pBstA[MXPLY][HMAX];                                       // bust flags per hand
    float pBetA[MXPLY][HMAX];                                       // bet per hand
    int   hCntA[MXPLY];                                             // number of hands (1 or 2)
    int   pActA[MXPLY];                                             // active player flag
    
    for (int i = 0; i < MXPLY; i++)
    {
        pActA[i] = 0;                                               // inactive by default
        hCntA[i] = 0;                                               // no hands yet

        for (int h = 0; h < HMAX; h++)
        {
            pTotA[i][h] = 0;                                        // clear total
            pBjA[i][h]  = 0;                                        // clear bj
            pBstA[i][h] = 0;                                        // clear bust
            pBetA[i][h] = 0.0f;                                     // clear bet
        }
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

            //deal the player's first two cards (needed for split check)
            int  r1 = 0; char s1 = 'H';                                     // card 1
            int  r2 = 0; char s2 = 'H';                                     // card 2

            dckDrw(dckRnk, dckSut, n, dPos, r1, s1, tDrw);                  // draw card 1
            dckDrw(dckRnk, dckSut, n, dPos, r2, s2, tDrw);                  // draw card 2

            // base bet for this player this round (may change with double/split)
            float bet0 = pBet[i];                                           // start bet
            int   spl  = 0;                                                 // split? (1=yes,0=no)

            // can split only if ranks match AND player can cover 2nd bet
            if (r1 == r2 && pBank[i] >= (bet0 * 2.0f))                   // can split? (same ranks + can cover 2 bets)
            {
                // show the two cards before asking
                cout << "Your cards:" << endl;
                showCrd(r1, s1);                                         // first card
                cout << endl;
                showCrd(r2, s2);                                         // second card
                cout << endl << endl;

                char sp = 'N';                                           // split choice
                cout << "Split available. Split? (Y/N): ";
                cin  >> sp;
                cout << endl;

                if (sp == 'Y' || sp == 'y') spl = 1;                     // accept split
            }

            if (spl == 0)
            {
                //one hand only
                int pTot = 0, pAce = 0, bj = 0, bst = 0;                    // hand data
                float bet = bet0;                                           // bet may double

                plyTrn(pTot, pAce, bj, bst, bet, pBank[i],
                    r1, s1, r2, s2, 1,                                   // bjOk=1 normal hand
                    dckRnk, dckSut, n, dPos, tDrw);

                hCntA[i]     = 1;                                           // one hand
                pTotA[i][0]  = pTot;                                        // store total
                pBjA[i][0]   = bj;                                          // store bj
                pBstA[i][0]  = bst;                                         // store bust
                pBetA[i][0]  = bet;                                         // store (possibly doubled) bet
                pActA[i]     = 1;                                           // active
            }
            else
            {
                //split into two hands
                // each hand starts with one original card + one new drawn card
                int  nr1 = 0; char ns1 = 'H';                               // new card for hand 1
                int  nr2 = 0; char ns2 = 'H';                               // new card for hand 2

                dckDrw(dckRnk, dckSut, n, dPos, nr1, ns1, tDrw);            // draw 1 for hand 1
                dckDrw(dckRnk, dckSut, n, dPos, nr2, ns2, tDrw);            // draw 1 for hand 2

                float b1 = bet0;                                            // bet hand 1
                float b2 = bet0;                                            // bet hand 2

                //play hand 1 (bank available excludes other hand bet)
                int t1 = 0, a1 = 0, bj1 = 0, bs1 = 0;
                plyTrn(t1, a1, bj1, bs1, b1, (pBank[i] - b2),
                    r1, s1, nr1, ns1, 0,                                 // bjOk=0 on split hand
                    dckRnk, dckSut, n, dPos, tDrw);

                //play hand 2 (other bet may have changed if hand 1 doubled)
                int t2 = 0, a2 = 0, bj2 = 0, bs2 = 0;
                plyTrn(t2, a2, bj2, bs2, b2, (pBank[i] - b1),
                    r2, s2, nr2, ns2, 0,                                 // bjOk=0 on split hand
                    dckRnk, dckSut, n, dPos, tDrw);

                hCntA[i]     = 2;                                           // two hands
                pTotA[i][0]  = t1;  pBjA[i][0]  = bj1;  pBstA[i][0] = bs1;  pBetA[i][0] = b1;
                pTotA[i][1]  = t2;  pBjA[i][1]  = bj2;  pBstA[i][1] = bs2;  pBetA[i][1] = b2;

                pActA[i]     = 1;                                           // active
            }                                          // mark active
        }
    }

    // reveal dealer and maybe play
    cout << endl << "=== Dealer Reveal ===" << endl;
    showCrd(hRnk, hSut);                                             // reveal hole
    cout << endl << "Dealer Total = " << dTot << endl << endl;

    int dBj = 0;                                                     // dealer blackjack
    if (dTot == 21) dBj = 1;                                         // 2-card bj

    int need = 0;                                                     // need dealer play?

    for (int i = 0; i < pCnt; i++)
    {
        if (pActA[i] == 1)                                            // player active?
        {
            for (int h = 0; h < hCntA[i]; h++)                        // check each hand
            {
                if (pBstA[i][h] == 0 && pBjA[i][h] == 0)              // not bust, not blackjack
                {
                    need = 1;                                         // at least one live hand
                }
            }
        }
    }

    if (dBj == 0 && need == 1)
    {
        cout << "*=== Dealer Turn ===*" << endl;
        dlrTrn(dTot, dAce, dckRnk, dckSut, n, dPos, tDrw);            // dealer hits to 17+
    }
    dOut = dTot;                                                      // output dealer total for history
    // settle each player vs same dealer
    for (int i = 0; i < pCnt; i++)
    {
        if (pActA[i] == 1)
        {
                        int rw = 0;                          // round wins for this player
            int rl = 0;                          // round losses
            int rp = 0;                          // round pushes

for (int h = 0; h < hCntA[i]; h++)
            {
                int res = setlRd(pTotA[i][h], pBjA[i][h], pBstA[i][h],
                                dTot, dBj, pBetA[i][h], pBank[i]);          // use per-hand bet

                if (res == 1)
                {
                    pWin[i] = pWin[i] + 1;                     // win count
                    rw = rw + 1;                               // round win
                }                       // round win                         // win
                if (res == 0)
                {
                    pLos[i] = pLos[i] + 1;                     // loss count
                    rl = rl + 1;                               // round loss
                }                       // round loss                         // loss
                if (res == 2)
                {
                    pPsh[i] = pPsh[i] + 1;                     // push count
                    rp = rp + 1;                               // round push
                }                       // round push                         // push
            }
        
            // decide one-letter round result for this player
            if (rw > 0 && rl > 0) rRes[i] = 'M';          // mixed results across split hands
            else if (rw > 0)        rRes[i] = 'W';        // at least one win and no losses
            else if (rl > 0)        rRes[i] = 'L';        // at least one loss and no wins
            else                    rRes[i] = 'P';        // all pushes
}
    }
}

// Card naming / printing / value
//===========================================================================================================

string suitNam(char suit)
{
    return (suit == 'H') ? "Hearts" : (suit == 'D') ? "Diamonds" : (suit == 'C') ? "Clubs" : "Spades"; // ternary required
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
    results(win, los, push, "stats.txt");                               // call overloaded version
}

void results(int win, int los, int push, const string &fn)
{
    ofstream fout(fn.c_str());                                      // write file
    fout << win << " " << los << " " << push;                        // save stats
    fout.close();                                                    // close file
}

// Checklist Finishers (Vector log, 2D table, sorts, searches)
//===========================================================================================================

void shwLog(const vector<string> &log, int lim)
{
    cout << endl << "=== Round Log ===" << endl;

    int st = 0;                                                     // start index
    if (lim < static_cast<int>(log.size())) st = static_cast<int>(log.size()) - lim;

    for (int i = st; i < static_cast<int>(log.size()); i++)
    {
        cout << log[i] << endl;                                     // print each log line
    }
}

void shwTab(const char tab[][4], const int dTab[], int rCnt, int pCnt, const string pName[])
{
    cout << endl << "=== Round Table ===" << endl;

    cout << setw(6) << "Rnd" << setw(8) << "Deal";            // headers
    for (int i = 0; i < pCnt; i++)
    {
        cout << setw(8) << pName[i];                          // player name header
    }
    cout << endl;

    for (int r = 0; r < rCnt; r++)
    {
        cout << setw(6) << (r + 1) << setw(8) << dTab[r];     // round + dealer total
        for (int c = 0; c < pCnt; c++)
        {
            cout << setw(8) << tab[r][c];                     // W/L/P/M
        }
        cout << endl;
    }
}

void cpyArr(const string sIn[], const float bIn[], const int wIn[], const int lIn[], const int pIn[],
            string sOut[], float bOut[], int wOut[], int lOut[], int pOut[], int n)
{
    for (int i = 0; i < n; i++)
    {
        sOut[i] = sIn[i];                                     // copy name
        bOut[i] = bIn[i];                                     // copy bank
        wOut[i] = wIn[i];                                     // copy wins
        lOut[i] = lIn[i];                                     // copy losses
        pOut[i] = pIn[i];                                     // copy pushes
    }
}

void swpAll(string pName[], float pBank[], int pWin[], int pLos[], int pPsh[], int i, int j)
{
    string ts = pName[i];                                     // temp name
    pName[i] = pName[j];
    pName[j] = ts;

    float tb = pBank[i];                                      // temp bank
    pBank[i] = pBank[j];
    pBank[j] = tb;

    int tw = pWin[i];                                         // temp wins
    pWin[i] = pWin[j];
    pWin[j] = tw;

    int tl = pLos[i];                                         // temp losses
    pLos[i] = pLos[j];
    pLos[j] = tl;

    int tp = pPsh[i];                                         // temp pushes
    pPsh[i] = pPsh[j];
    pPsh[j] = tp;
}

void bubSor(string pName[], float pBank[], int pWin[], int pLos[], int pPsh[], int n)
{
    for (int pass = 0; pass < n - 1; pass++)
    {
        for (int i = 0; i < n - 1 - pass; i++)
        {
            if (pBank[i] < pBank[i + 1])                       // descending bank
            {
                swpAll(pName, pBank, pWin, pLos, pPsh, i, i + 1);
            }
        }
    }
}

void selSor(string pName[], float pBank[], int pWin[], int pLos[], int pPsh[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int best = i;                                          // best index (most wins)
        for (int j = i + 1; j < n; j++)
        {
            if (pWin[j] > pWin[best]) best = j;                // more wins found
        }
        if (best != i)                                         // swap into position
        {
            swpAll(pName, pBank, pWin, pLos, pPsh, i, best);
        }
    }
}

int linSrc(const string pName[], int n, const string key)
{
    for (int i = 0; i < n; i++)
    {
        if (pName[i] == key) return i;                          // found
    }
    return -1;                                                  // not found
}

void nmSor(string pName[], float pBank[], int pWin[], int pLos[], int pPsh[], int n)
{
    // simple selection sort by name (A->Z) to enable binary search
    for (int i = 0; i < n - 1; i++)
    {
        int best = i;
        for (int j = i + 1; j < n; j++)
        {
            if (pName[j] < pName[best]) best = j;              // earlier name
        }
        if (best != i) swpAll(pName, pBank, pWin, pLos, pPsh, i, best);
    }
}

int binSrc(const string pName[], int n, const string key)
{
    int lo = 0;                                                 // low index
    int hi = n - 1;                                             // high index

    while (lo <= hi)
    {
        int mid = (lo + hi) / 2;                                // middle index

        if (pName[mid] == key) return mid;                      // found
        else if (pName[mid] < key) lo = mid + 1;                // search right
        else hi = mid - 1;                                      // search left
    }

    return -1;                                                  // not found
}