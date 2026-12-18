// storage.cpp - Part 11: save and load everything with files (Member 1)
// The file is plain text: numbers and words separated by spaces.
// Order in the file: settings, wallets, NFTs, blocks (each with its transactions), mempool.
#include <iostream>
#include <fstream>
#include <string>
#include "functions.h"
using namespace std;

// writes one transaction as one line
void writeTx(ofstream &file, Transaction t) {
    file << t.id << " " << t.type << " " << t.senderID << " " << t.receiverID << " " << t.itemID << " "
         << t.amount << " " << t.fee << " " << t.timestamp << " " << t.signature << " "
         << t.hash << " " << t.status << endl;
}

// reads one transaction line (returns false if it is damaged)
bool readTx(ifstream &file, Transaction &t) {
    file >> t.id >> t.type >> t.senderID >> t.receiverID >> t.itemID >> t.amount >> t.fee
         >> t.timestamp >> t.signature >> t.hash >> t.status;
    if (file.fail()) {
        return false;
    }
    if (t.type < 0 || t.type > 1 || t.status < 0 || t.status > 2) {
        return false;
    }
    return true;
}

bool saveChain(string filename) {
    ofstream file(filename);
    if (!file) {
        return false;
    }

    file << "CHAINREAPER" << endl;
    file << chain.difficulty << " " << chain.reward << " " << nextTxId << " " << mempool.maxSize << endl;

    file << walletCount << endl;
    for (int i = 0; i < walletCount; i++) {
        file << wallets[i].userID << " " << wallets[i].username << " " << wallets[i].publicKey << " "
             << wallets[i].privateKey << " " << wallets[i].address << " " << wallets[i].balance << " "
             << wallets[i].blacklisted << " " << wallets[i].spentToday << " " << wallets[i].dayNumber << endl;
    }

    file << nftCount << endl;
    for (int i = 0; i < nftCount; i++) {
        file << nfts[i].itemID << " " << nfts[i].itemName << " " << nfts[i].itemType << " "
             << nfts[i].ownerID << " " << nfts[i].creatorID << endl;
    }

    file << chain.length << endl;
    Block *b = chain.genesis;
    while (b != NULL) {
        file << b->index << " " << b->timestamp << " " << b->prevHash << " " << b->merkleRoot << " "
             << b->hash << " " << b->nonce << " " << b->difficulty << " " << b->message << " "
             << b->txCount << endl;
        for (int i = 0; i < b->txCount; i++) {
            writeTx(file, b->txs[i]);
        }
        b = b->next;
    }

    file << mempool.count << endl;
    for (int i = 0; i < mempool.count; i++) {
        writeTx(file, mempool.pending[i]);
    }

    file.close();
    return true;
}

// Loads a saved file. Returns 0 = ok, 1 = cannot open the file (nothing changed),
// 2 = the file is damaged (everything was cleared, the caller starts a new chain).
int loadChain(string filename) {
    ifstream file(filename);
    if (!file) {
        return 1;
    }

    // clear the current data first
    freeChain();
    walletCount = 0;
    nftCount = 0;
    mempool.count = 0;
    rejectCount = 0;
    blocksMined = 0;
    totalAttempts = 0;
    totalMiningSeconds = 0;

    string word;
    file >> word;
    if (word != "CHAINREAPER") {
        return 2;
    }
    file >> chain.difficulty >> chain.reward >> nextTxId >> mempool.maxSize;
    if (file.fail() || mempool.maxSize < 1 || mempool.maxSize > MAX_MEMPOOL) {
        return 2;
    }

    int count;
    file >> count;
    if (file.fail() || count < 0 || count > MAX_WALLETS) {
        return 2;
    }
    for (int i = 0; i < count; i++) {
        int blacklisted;
        file >> wallets[i].userID >> wallets[i].username >> wallets[i].publicKey >> wallets[i].privateKey
             >> wallets[i].address >> wallets[i].balance >> blacklisted >> wallets[i].spentToday
             >> wallets[i].dayNumber;
        if (file.fail()) {
            return 2;
        }
        wallets[i].blacklisted = (blacklisted != 0);
        walletCount++;
    }

    file >> count;
    if (file.fail() || count < 0 || count > MAX_NFTS) {
        return 2;
    }
    for (int i = 0; i < count; i++) {
        file >> nfts[i].itemID >> nfts[i].itemName >> nfts[i].itemType >> nfts[i].ownerID >> nfts[i].creatorID;
        if (file.fail()) {
            return 2;
        }
        nftCount++;
    }

    int blockCount;
    file >> blockCount;
    if (file.fail() || blockCount < 0 || blockCount > 10000) {
        return 2;
    }
    for (int k = 0; k < blockCount; k++) {
        Block *b = new Block;              // a new block in memory for every block in the file
        b->next = NULL;
        file >> b->index >> b->timestamp >> b->prevHash >> b->merkleRoot >> b->hash >> b->nonce
             >> b->difficulty >> b->message >> b->txCount;
        if (file.fail() || b->txCount < 0 || b->txCount > MAX_TX) {
            delete b;
            return 2;
        }
        for (int i = 0; i < b->txCount; i++) {
            if (!readTx(file, b->txs[i])) {
                delete b;
                return 2;
            }
        }
        addBlock(b);
    }

    file >> count;
    if (file.fail() || count < 0 || count > mempool.maxSize) {
        return 2;
    }
    for (int i = 0; i < count; i++) {
        if (!readTx(file, mempool.pending[i])) {
            return 2;
        }
        mempool.count++;
    }

    file.close();
    return 0;
}
