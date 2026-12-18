// main.cpp - where the program starts (Member 3)
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include "functions.h"
using namespace std;

// ---------- the global variables (declared with "extern" in structs.h) ----------
Blockchain chain;
Mempool    mempool;
Wallet     wallets[MAX_WALLETS];
int        walletCount = 0;
NFT        nfts[MAX_NFTS];
int        nftCount = 0;
int        nextTxId = 1;
string     rejectReasons[MAX_REJECTS];
int        rejectCount = 0;
int        blocksMined = 0;
int        totalAttempts = 0;
double     totalMiningSeconds = 0;

int main() {
    srand((unsigned)time(0));     // makes rand() give different numbers every run (used for wallet keys)

    startChain();                 // set everything to the starting values
    createGenesis();              // create block 0
    runMenu();                    // show the menu until the user chooses 0

    freeChain();                  // give all block memory back before the program ends
    cout << "All memory released. Goodbye!" << endl;
    return 0;
}
