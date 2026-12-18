// merkle.cpp - Part 6: Merkle root (Member 1)
// The Merkle root is ONE hash that represents all transactions of a block.
// Steps: hash every transaction, then hash the hashes in pairs, again and again, until one is left.
// ODD NUMBER RULE: if a level has an odd number of hashes, the LAST hash is used twice.
#include <string>
#include "functions.h"
using namespace std;

string merkleRoot(Transaction txs[], int count) {
    if (count == 0) {
        return hashText("EMPTY");
    }

    string level[MAX_TX + 1];             // the hashes of the current level
    int n = count;
    for (int i = 0; i < n; i++) {
        level[i] = hashTransaction(txs[i]);
    }

    while (n > 1) {
        if (n % 2 == 1) {                 // odd number: copy the last hash
            level[n] = level[n - 1];
            n++;
        }
        int m = 0;                        // number of hashes in the next level
        for (int i = 0; i < n; i = i + 2) {
            level[m] = hashText(level[i] + level[i + 1]);   // hash a pair
            m++;
        }
        n = m;
    }
    return level[0];
}
