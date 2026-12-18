// tamper.cpp - Part 10: tampering demonstration (Member 3)
// We change one value in the REAL chain, run the verifier, then put the old value back.
#include <iostream>
#include <string>
#include "functions.h"
using namespace std;

// runs the verifier and prints what it found
void checkAndReport() {
    int badBlock;
    string reason;
    cout << "\nRunning the verifier..." << endl;
    if (verifyChain(badBlock, reason)) {
        cout << "  Tampering was NOT detected (this should never happen)" << endl;
    } else {
        cout << "  TAMPERING DETECTED!" << endl;
        if (badBlock >= 0) {
            cout << "  First bad block : " << badBlock << endl;
        } else {
            cout << "  First bad place : the wallet / NFT lists" << endl;
        }
        cout << "  Reason          : " << reason << endl;
    }
}

// asks for a block that has at least one normal transaction (slot 0 is the miner's reward)
Block *askForBlock() {
    int number = readInt("Block number (1 to " + to_string(chain.length - 1) + "): ", 1, chain.length - 1);
    Block *b = getBlock(number);
    if (b->txCount < 2) {
        cout << "  That block only has the miner's reward. Choose another block." << endl;
        return NULL;
    }
    for (int i = 1; i < b->txCount; i++) {
        cout << "   [" << i << "] " << describeTx(b->txs[i]) << endl;
    }
    return b;
}

void tamperMenu() {
    if (chain.length < 2) {
        cout << "Mine at least one block first (create a transaction with option 5, then mine it with option 7)." << endl;
        return;
    }
    cout << "\n=== TAMPERING DEMONSTRATION ===" << endl;
    cout << " 1. Change a transaction amount" << endl;
    cout << " 2. Change the owner of an NFT" << endl;
    cout << " 3. Forge a signature" << endl;
    cout << " 4. Change a previous hash" << endl;
    cout << " 5. Change one character of the genesis message" << endl;
    cout << " 0. Back" << endl;
    int choice = readInt("Choose an attack: ", 0, 5);

    if (choice == 1) {
        Block *b = askForBlock();
        if (b == NULL) return;
        int t = readInt("Transaction number: ", 1, b->txCount - 1);
        int oldAmount = b->txs[t].amount;
        b->txs[t].amount = readInt("New amount: ", 0, 1000000);
        cout << ">> Amount changed from " << oldAmount << " to " << b->txs[t].amount << endl;
        checkAndReport();
        b->txs[t].amount = oldAmount;                 // undo the change
        cout << "(the change was undone)" << endl;
    }
    else if (choice == 2) {
        int id = readInt("NFT item id: ", 1, 100000);
        int i = findNFT(id);
        if (i == -1) {
            cout << "  That NFT does not exist." << endl;
            return;
        }
        int oldOwner = nfts[i].ownerID;
        int thief = readInt("New (stolen) owner wallet id: ", 0, walletCount - 1);
        nfts[i].ownerID = thief;
        cout << ">> Owner of item " << id << " changed from wallet " << oldOwner << " to wallet " << thief << endl;
        checkAndReport();
        nfts[i].ownerID = oldOwner;                   // undo
        cout << "(the change was undone)" << endl;
    }
    else if (choice == 3) {
        Block *b = askForBlock();
        if (b == NULL) return;
        int t = readInt("Transaction number: ", 1, b->txCount - 1);
        long long oldSignature = b->txs[t].signature;
        b->txs[t].signature = oldSignature + 1;
        cout << ">> Signature of the transaction changed" << endl;
        checkAndReport();
        b->txs[t].signature = oldSignature;           // undo
        cout << "(the change was undone)" << endl;
    }
    else if (choice == 4) {
        int number = readInt("Block number (1 to " + to_string(chain.length - 1) + "): ", 1, chain.length - 1);
        Block *b = getBlock(number);
        string oldPrev = b->prevHash;
        if (b->prevHash[0] == '0') {
            b->prevHash[0] = '1';
        } else {
            b->prevHash[0] = '0';
        }
        cout << ">> One character of the previous hash of block " << number << " was changed" << endl;
        checkAndReport();
        b->prevHash = oldPrev;                        // undo
        cout << "(the change was undone)" << endl;
    }
    else if (choice == 5) {
        string oldMessage = chain.genesis->message;
        if (chain.genesis->message[0] == 'X') {
            chain.genesis->message[0] = 'Y';
        } else {
            chain.genesis->message[0] = 'X';
        }
        cout << ">> One character of the genesis message was changed" << endl;
        checkAndReport();
        chain.genesis->message = oldMessage;          // undo
        cout << "(the change was undone)" << endl;
    }
}
