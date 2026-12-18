// mining.cpp - Part 7: creating blocks and proof of work (Member 3)
#include <iostream>
#include <string>
#include <ctime>
#include "functions.h"
using namespace std;

// does the hash start with "difficulty" zeros?
bool hasLeadingZeros(string hash, int difficulty) {
    if (difficulty < 0 || difficulty > (int)hash.length()) {
        return false;
    }
    for (int i = 0; i < difficulty; i++) {
        if (hash[i] != '0') {
            return false;
        }
    }
    return true;
}

// Mines one block. The miner (wallet minerId) gets the reward + all fees.
// Returns the new block, or NULL if it could not be mined (message says why).
Block *mineBlock(int minerId, string &message) {
    message = "";
    if (!walletExists(minerId)) {
        message = "Miner wallet " + to_string(minerId) + " does not exist";
        return NULL;
    }

    int blockNumber = chain.length;         // index of the new block
    Block *b = new Block;
    b->txCount = 1;                         // slot 0 is kept free for the miner's reward
    int fees = 0;

    // A) take transactions from the mempool, highest fee first
    while (b->txCount < MAX_TX) {
        Transaction t;
        if (!takeHighestFee(t)) {
            break;                          // the mempool is empty
        }
        string reason;
        if (validateTransaction(t, blockNumber, reason)) {   // check again: things may have changed
            applyTransaction(t, blockNumber);
            t.status = CONFIRMED;
            b->txs[b->txCount] = t;
            b->txCount++;
            fees = fees + t.fee;
        } else {
            t.status = REJECTED;
            addReject(t.id, reason);
            message = message + "  Rejected while mining: tx " + to_string(t.id) + " - " + reason + "\n";
        }
    }

    // B) miner reward (coinbase transaction): reward + fees, from nobody (-1) to the miner
    Transaction reward = emptyTransaction();
    reward.id = nextTxId;
    nextTxId++;
    reward.type = TX_COIN;
    reward.senderID = -1;
    reward.receiverID = minerId;
    reward.amount = chain.reward + fees;
    reward.timestamp = (long)time(0);
    reward.status = CONFIRMED;
    reward.hash = hashTransaction(reward);
    applyTransaction(reward, blockNumber);
    b->txs[0] = reward;

    // C) fill in the block data
    b->index = blockNumber;
    b->timestamp = (long)time(0);
    b->prevHash = chain.latest->hash;       // the link to the previous block
    b->merkleRoot = merkleRoot(b->txs, b->txCount);
    b->difficulty = chain.difficulty;
    b->message = "-";
    b->next = NULL;

    // D) proof of work: try nonce 0, 1, 2 ... until the hash starts with enough zeros
    clock_t start = clock();
    int attempts = 0;
    b->nonce = 0;
    b->hash = hashBlock(b);
    attempts++;
    while (!hasLeadingZeros(b->hash, b->difficulty)) {
        b->nonce++;
        b->hash = hashBlock(b);
        attempts++;
    }
    double seconds = (double)(clock() - start) / CLOCKS_PER_SEC;

    blocksMined++;
    totalAttempts = totalAttempts + attempts;
    totalMiningSeconds = totalMiningSeconds + seconds;
    message = message + "  Attempts: " + to_string(attempts) + ", time: " + to_string(seconds) + " seconds\n";

    addBlock(b);
    return b;
}
