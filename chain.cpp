// chain.cpp - the linked chain of blocks and memory handling (Member 3)
#include <iostream>
#include <string>
#include "functions.h"
using namespace std;

// sets the chain and all the global variables to their starting values
void startChain() {
    chain.genesis = NULL;
    chain.latest = NULL;
    chain.length = 0;
    chain.difficulty = 3;          // a block hash must start with 3 zeros
    chain.reward = 50;             // coins the miner gets per block
    walletCount = 0;
    nftCount = 0;
    nextTxId = 1;
    mempool.count = 0;
    mempool.maxSize = 30;
    rejectCount = 0;
    blocksMined = 0;
    totalAttempts = 0;
    totalMiningSeconds = 0;
}

// puts a new block at the END of the linked list
void addBlock(Block *b) {
    b->next = NULL;
    if (chain.genesis == NULL) {
        chain.genesis = b;                 // first block ever
        chain.latest = b;
    } else {
        chain.latest->next = b;            // the old last block points to the new block
        chain.latest = b;                  // the new block is now the last one
    }
    chain.length++;
}

// finds a block by its index (walks along the list)
Block *getBlock(int index) {
    Block *p = chain.genesis;
    while (p != NULL && p->index != index) {
        p = p->next;
    }
    return p;
}

// gives ALL blocks back to the computer (we used "new", so we must use "delete")
void freeChain() {
    Block *p = chain.genesis;
    while (p != NULL) {
        Block *after = p->next;            // remember the next block BEFORE deleting this one
        delete p;
        p = after;
    }
    chain.genesis = NULL;
    chain.latest = NULL;
    chain.length = 0;
}
