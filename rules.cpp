// rules.cpp - Part 9: our four smart rules (Member 2)
// Each rule returns true if the transaction is OK.
// If it breaks the rule it returns false and writes the reason into "reason".
#include <string>
#include "functions.h"
using namespace std;

// RULE 1 - OWNERSHIP: only the current owner can sell an NFT (the sender is the seller)
bool ownershipRule(Transaction t, string &reason) {
    if (t.type != TX_NFT) {
        return true;                          // the rule is only for NFT sales
    }
    int i = findNFT(t.itemID);
    if (i == -1) {
        reason = "Ownership rule: item " + to_string(t.itemID) + " does not exist";
        return false;
    }
    if (nfts[i].ownerID != t.senderID) {
        reason = "Ownership rule: " + walletName(t.senderID) + " does not own item " + to_string(t.itemID) +
                 " (" + nfts[i].itemName + "), the owner is " + walletName(nfts[i].ownerID);
        return false;
    }
    return true;
}

// RULE 2 - ESCROW: the buyer's payment is locked and only released to the seller after the
// NFT transfer. Before that we check that the buyer really has the coins to lock.
// (the locking and releasing itself happens in applyTransaction)
bool escrowRule(Transaction t, string &reason) {
    if (t.type != TX_NFT) {
        return true;
    }
    if (wallets[t.receiverID].balance < t.amount) {
        reason = "Escrow rule: buyer " + walletName(t.receiverID) + " has only " +
                 to_string(wallets[t.receiverID].balance) + " coins, cannot lock " + to_string(t.amount);
        return false;
    }
    return true;
}

// RULE 3 - BLACKLIST: flagged wallets cannot trade (checks both wallets)
bool blacklistRule(Transaction t, string &reason) {
    if (walletExists(t.senderID) && wallets[t.senderID].blacklisted) {
        reason = "Blacklist rule: " + walletName(t.senderID) + " is flagged and cannot trade";
        return false;
    }
    if (walletExists(t.receiverID) && wallets[t.receiverID].blacklisted) {
        reason = "Blacklist rule: " + walletName(t.receiverID) + " is flagged and cannot trade";
        return false;
    }
    return true;
}

// RULE 4 - DAILY SPENDING LIMIT: a "day" is DAY_LENGTH blocks.
// The wallet that PAYS coins is limited: the sender in a coin transfer, the buyer in an NFT sale.
bool dailyLimitRule(Transaction t, int blockNumber, string &reason) {
    int payer = t.senderID;
    if (t.type == TX_NFT) {
        payer = t.receiverID;
    }
    if (payer < 0) {
        return true;                          // coinbase
    }
    int today = blockNumber / DAY_LENGTH;     // which "day" is this block in?
    int spent = 0;
    if (wallets[payer].dayNumber == today) {
        spent = wallets[payer].spentToday;    // what the wallet already spent today
    }
    if (spent + t.amount > DAILY_LIMIT) {
        reason = "Daily limit rule: " + walletName(payer) + " already spent " + to_string(spent) +
                 " today, " + to_string(t.amount) + " more is over the limit of " + to_string(DAILY_LIMIT);
        return false;
    }
    return true;
}
