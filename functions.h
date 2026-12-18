// functions.h - list of every function, so every file can call every function
#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <string>
#include "structs.h"
using namespace std;

// ----- hash.cpp (Member 1) -----
unsigned long long hashNumber(string text);
string hashText(string text);                 // 16 hex characters
string transactionText(Transaction t);
string hashTransaction(Transaction t);
string hashBlock(Block *b);
void   hashDemo(string a, string b);
// ----- wallet.cpp (Member 1) -----
int       createWallet(string name);          // returns the id, or -1 if full
bool      walletExists(int id);
string    walletName(int id);                 // "#2 Maryam"
long long signTransaction(Transaction t);
bool      checkSignature(Transaction t);
// ----- merkle.cpp / genesis.cpp / storage.cpp (Member 1) -----
string merkleRoot(Transaction txs[], int count);
void   createGenesis();
bool   saveChain(string filename);
int    loadChain(string filename);            // 0 = ok, 1 = cannot open file, 2 = file damaged

// ----- assets.cpp (Member 2) -----
int    findNFT(int itemID);                   // position in nfts[] or -1
bool   createNFT(int itemID, string name, string type, int owner);
int    nextNFTId();
void   showNFT(int position);
void   showNFTsOf(int walletId);
// ----- rules.cpp (Member 2): true = OK, false = broken (reason says why) -----
bool   ownershipRule(Transaction t, string &reason);
bool   escrowRule(Transaction t, string &reason);
bool   blacklistRule(Transaction t, string &reason);
bool   dailyLimitRule(Transaction t, int blockNumber, string &reason);
// ----- transaction.cpp (Member 2) -----
Transaction emptyTransaction();
bool   checkTransaction(Transaction t, int blockNumber, string &reason);
bool   validateTransaction(Transaction t, int blockNumber, string &reason);
void   applyTransaction(Transaction t, int blockNumber);
bool   submitTransaction(Transaction &t, string &reason);
bool   sendCoins(int sender, int receiver, int amount, int fee, string &reason);
bool   sellNFT(int seller, int buyer, int itemID, int price, int fee, string &reason);
// ----- mempool.cpp (Member 2) -----
bool   addToMempool(Transaction t, string &reason);
bool   takeHighestFee(Transaction &result);
void   showMempool();
// ----- stats.cpp (Member 2) -----
void   addReject(int txId, string reason);
void   showStats();

// ----- chain.cpp (Member 3) -----
void   startChain();
void   addBlock(Block *b);
Block *getBlock(int index);
void   freeChain();
// ----- mining.cpp (Member 3) -----
bool   hasLeadingZeros(string hash, int difficulty);
Block *mineBlock(int minerId, string &message);
// ----- verify.cpp / tamper.cpp (Member 3) -----
bool   verifyChain(int &badBlock, string &reason);
void   tamperMenu();
// ----- ui.cpp (Member 3) -----
int    readInt(string prompt, int low, int high);
string readWord(string prompt);
string describeTx(Transaction t);
void   showBlock(Block *b);
void   runMenu();

#endif
