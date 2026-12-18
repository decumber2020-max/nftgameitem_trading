// mempool.cpp - Part 5: the waiting room for transactions (Member 2)
#include <iostream>
#include <string>
#include "functions.h"
using namespace std;

// puts a transaction into the mempool (false if it is full)
bool addToMempool(Transaction t, string &reason) {
    if (mempool.count >= mempool.maxSize) {
        reason = "The mempool is full (maximum " + to_string(mempool.maxSize) + " transactions)";
        return false;
    }
    mempool.pending[mempool.count] = t;
    mempool.count++;
    return true;
}

// finds the transaction with the HIGHEST FEE, removes it from the mempool and gives it back.
// Returns false if the mempool is empty.
bool takeHighestFee(Transaction &result) {
    if (mempool.count == 0) {
        return false;
    }
    int best = 0;
    for (int i = 1; i < mempool.count; i++) {
        if (mempool.pending[i].fee > mempool.pending[best].fee) {
            best = i;
        }
    }
    result = mempool.pending[best];
    // close the gap: move everything after "best" one place to the left
    for (int i = best; i < mempool.count - 1; i++) {
        mempool.pending[i] = mempool.pending[i + 1];
    }
    mempool.count--;
    return true;
}

// prints the pending transactions, highest fee first (the order the miner takes them)
void showMempool() {
    cout << "Pending transactions: " << mempool.count << " / " << mempool.maxSize
         << " (the miner takes the highest fee first)" << endl;
    if (mempool.count == 0) {
        cout << "   (empty)" << endl;
        return;
    }
    bool shown[MAX_MEMPOOL] = { false };
    for (int round = 0; round < mempool.count; round++) {
        int best = -1;
        for (int i = 0; i < mempool.count; i++) {
            if (!shown[i] && (best == -1 || mempool.pending[i].fee > mempool.pending[best].fee)) {
                best = i;
            }
        }
        shown[best] = true;
        cout << "   tx " << mempool.pending[best].id << ": " << describeTx(mempool.pending[best])
             << " [pending]" << endl;
    }
}
