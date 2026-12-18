// transaction.cpp - Part 4: creating, checking, signing and applying transactions (Member 2)
#include <iostream>
#include <string>
#include <ctime>
#include "functions.h"
using namespace std;

// a transaction with safe starting values
Transaction emptyTransaction() {
    Transaction t;
    t.id = 0;
    t.type = TX_COIN;
    t.senderID = -1;
    t.receiverID = -1;
    t.itemID = -1;
    t.amount = 0;
    t.fee = 0;
    t.timestamp = 0;
    t.signature = 0;
    t.hash = "-";
    t.status = PENDING;
    return t;
}

// Basic checks + the smart rules. (The signature is checked in validateTransaction.)
// blockNumber = the block this transaction would go into.
bool checkTransaction(Transaction t, int blockNumber, string &reason) {
    if (t.fee < 0) {
        reason = "The fee cannot be negative";
        return false;
    }

    if (t.type == TX_COIN) {
        if (t.senderID != -1 && !walletExists(t.senderID)) {
            reason = "Sender wallet " + to_string(t.senderID) + " does not exist";
            return false;
        }
        if (!walletExists(t.receiverID)) {
            reason = "Receiver wallet " + to_string(t.receiverID) + " does not exist";
            return false;
        }
        if (t.amount <= 0) {
            reason = "The amount must be positive";
            return false;
        }
        if (t.senderID == -1) {
            return true;                       // coinbase or genesis coins
        }
        if (t.senderID == t.receiverID) {
            reason = "You cannot send coins to yourself";
            return false;
        }
        if (!blacklistRule(t, reason)) return false;
        if (!dailyLimitRule(t, blockNumber, reason)) return false;
        if (wallets[t.senderID].balance < t.amount + t.fee) {
            reason = "Not enough balance: " + walletName(t.senderID) + " has " + to_string(wallets[t.senderID].balance) +
                     " coins but needs " + to_string(t.amount + t.fee) + " (amount + fee)";
            return false;
        }
        return true;
    }

    if (t.type == TX_NFT) {
        if (!walletExists(t.senderID)) {
            reason = "Seller wallet " + to_string(t.senderID) + " does not exist";
            return false;
        }
        if (!walletExists(t.receiverID)) {
            reason = "Buyer wallet " + to_string(t.receiverID) + " does not exist";
            return false;
        }
        if (t.senderID == t.receiverID) {
            reason = "Seller and buyer cannot be the same wallet";
            return false;
        }
        if (t.amount <= 0) {
            reason = "The price must be positive";
            return false;
        }
        if (!ownershipRule(t, reason)) return false;
        if (!blacklistRule(t, reason)) return false;
        if (!dailyLimitRule(t, blockNumber, reason)) return false;
        if (!escrowRule(t, reason)) return false;
        if (wallets[t.senderID].balance < t.fee) {
            reason = "The seller " + walletName(t.senderID) + " cannot pay the fee of " + to_string(t.fee);
            return false;
        }
        return true;
    }

    reason = "Unknown transaction type";
    return false;
}

// What a transaction must pass before it may enter the mempool: checks + signature
bool validateTransaction(Transaction t, int blockNumber, string &reason) {
    if (t.senderID < 0) {
        reason = "Only miners can create coinbase transactions";
        return false;
    }
    if (!checkTransaction(t, blockNumber, reason)) {
        return false;
    }
    if (!checkSignature(t)) {
        reason = "Invalid signature from " + walletName(t.senderID);
        return false;
    }
    return true;
}

// starts a new "day" for a wallet when the block number moves into a new day
void resetDay(int walletId, int blockNumber) {
    int today = blockNumber / DAY_LENGTH;
    if (wallets[walletId].dayNumber != today) {
        wallets[walletId].dayNumber = today;
        wallets[walletId].spentToday = 0;
    }
}

// Changes balances and owners. Only call it after checkTransaction returned true.
void applyTransaction(Transaction t, int blockNumber) {
    if (t.type == TX_COIN) {
        if (t.senderID == -1) {
            wallets[t.receiverID].balance += t.amount;   // coinbase: new coins for the miner
            return;
        }
        resetDay(t.senderID, blockNumber);
        wallets[t.senderID].balance -= t.amount + t.fee; // the miner gets the fee in the coinbase
        wallets[t.receiverID].balance += t.amount;
        wallets[t.senderID].spentToday += t.amount;
    }
    else if (t.type == TX_NFT) {
        resetDay(t.receiverID, blockNumber);
        // ESCROW in 3 steps:
        wallets[t.receiverID].balance -= t.amount;       // 1) buyer's coins are locked...
        int escrow = t.amount;                           //    ...and held here
        wallets[t.senderID].balance -= t.fee;            // the seller pays the fee
        int i = findNFT(t.itemID);
        nfts[i].ownerID = t.receiverID;                  // 2) the NFT moves to the buyer
        wallets[t.senderID].balance += escrow;           // 3) transfer confirmed: coins go to the seller
        escrow = 0;
        wallets[t.receiverID].spentToday += t.amount;
    }
}

// Fills in time, hash and signature, checks the transaction and puts it in the mempool.
// Returns false (and remembers the reason) if it is rejected.
bool submitTransaction(Transaction &t, string &reason) {
    t.id = nextTxId;
    t.timestamp = (long)time(0);
    t.status = PENDING;
    t.hash = hashTransaction(t);
    if (walletExists(t.senderID)) {
        t.signature = signTransaction(t);                // sign with the sender's private key
    }

    if (!validateTransaction(t, chain.length, reason)) {
        t.status = REJECTED;
        addReject(t.id, reason);
        return false;
    }
    if (!addToMempool(t, reason)) {
        t.status = REJECTED;
        addReject(t.id, reason);
        return false;
    }
    nextTxId++;
    return true;
}

// sender pays "amount" coins to receiver
bool sendCoins(int sender, int receiver, int amount, int fee, string &reason) {
    Transaction t = emptyTransaction();
    t.type = TX_COIN;
    t.senderID = sender;
    t.receiverID = receiver;
    t.amount = amount;
    t.fee = fee;
    return submitTransaction(t, reason);
}

// the seller sells an NFT to the buyer for "price" coins
bool sellNFT(int seller, int buyer, int itemID, int price, int fee, string &reason) {
    Transaction t = emptyTransaction();
    t.type = TX_NFT;
    t.senderID = seller;
    t.receiverID = buyer;
    t.itemID = itemID;
    t.amount = price;
    t.fee = fee;
    return submitTransaction(t, reason);
}
