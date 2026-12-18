// stats.cpp - Part 12: statistics (Member 2)
#include <iostream>
#include <string>
#include "functions.h"
using namespace std;

// remembers why a transaction was rejected
void addReject(int txId, string reason) {
    if (rejectCount < MAX_REJECTS) {
        rejectReasons[rejectCount] = "tx " + to_string(txId) + ": " + reason;
    }
    rejectCount++;
}

void showStats() {
    // count transactions and fees by walking through the chain
    int totalTx = 0;
    int totalFees = 0;
    Block *b = chain.genesis;
    while (b != NULL) {
        if (b->index > 0) {
            for (int i = 1; i < b->txCount; i++) {    // slot 0 is the miner's reward, so start at 1
                totalTx++;
                totalFees += b->txs[i].fee;
            }
        }
        b = b->next;
    }

    // richest wallet
    int richest = 0;
    for (int i = 1; i < walletCount; i++) {
        if (wallets[i].balance > wallets[richest].balance) {
            richest = i;
        }
    }

    cout << "\n========== STATISTICS ==========" << endl;
    cout << "Blocks in the chain (with genesis) : " << chain.length << endl;
    cout << "Blocks mined this session          : " << blocksMined << endl;
    cout << "Transactions in blocks             : " << totalTx << endl;
    cout << "Total hash attempts (session)      : " << totalAttempts << endl;
    if (blocksMined > 0) {
        cout << "Average mining time (session)      : " << totalMiningSeconds / blocksMined << " seconds" << endl;
    } else {
        cout << "Average mining time (session)      : no block mined yet" << endl;
    }
    cout << "Total fees collected               : " << totalFees << " coins" << endl;
    cout << "Richest wallet                     : " << walletName(richest) << " with " << wallets[richest].balance << " coins" << endl;
    cout << "Rejected transactions (session)    : " << rejectCount << endl;
    int shown = rejectCount;
    if (shown > MAX_REJECTS) {
        shown = MAX_REJECTS;
    }
    for (int i = 0; i < shown; i++) {
        cout << "   - " << rejectReasons[i] << endl;
    }
    cout << "================================" << endl;
}
