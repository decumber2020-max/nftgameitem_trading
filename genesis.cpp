// genesis.cpp - Part 8: Block 0, the first block of the chain (Member 1)
// It holds our team name, member names, a message, the first coins and creates the founder NFTs.
#include <iostream>
#include <string>
#include <ctime>
#include "functions.h"
using namespace std;

// gives starting coins to a wallet. The coins are a transaction inside the genesis block.
void giveCoins(Block *b, int walletId, int coins) {
    Transaction t = emptyTransaction();
    t.id = nextTxId;
    nextTxId++;
    t.type = TX_COIN;
    t.senderID = -1;                       // -1 = created from nothing (only allowed in genesis)
    t.receiverID = walletId;
    t.amount = coins;
    t.timestamp = (long)time(0);
    t.status = CONFIRMED;
    t.hash = hashTransaction(t);
    applyTransaction(t, 0);                // really add the coins to the wallet
    b->txs[b->txCount] = t;
    b->txCount++;
}

void createGenesis() {
    // the four founder wallets (wallet 0 is the admin)
    createWallet("Admin");
    createWallet("Manahil");
    createWallet("Maryam");
    createWallet("Umber");

    Block *b = new Block;                  // "new" creates a block in memory (we free it at the end)
    b->index = 0;
    b->timestamp = (long)time(0);
    b->prevHash = "0000";                  // the genesis block has no previous block
    b->nonce = 0;
    b->difficulty = chain.difficulty;
    b->txCount = 0;
    b->next = NULL;
    // (underscores are shown as spaces when printed)
    b->message = "TEAM:CHAIN_REAPER|MEMBERS:MANAHIL,UMBER,MARYAM|MESSAGE:Every_asset_has_a_shadow._Every_trade_leaves_a_trace.";

    // starting coins
    giveCoins(b, 0, 10000);
    giveCoins(b, 1, 1000);
    giveCoins(b, 2, 1000);
    giveCoins(b, 3, 1000);

    // founder NFTs
    createNFT(1, "Sword",       "Weapon",    1);
    createNFT(2, "Shield",      "Weapon",    2);
    createNFT(3, "Dragon_Skin", "Skin",      3);
    createNFT(4, "Crown",       "Accessory", 0);
    createNFT(5, "Hero_Avatar", "Avatar",    1);
    createNFT(6, "Castle_Plot", "Land",      3);

    b->merkleRoot = merkleRoot(b->txs, b->txCount);
    b->hash = hashBlock(b);
    addBlock(b);
}
