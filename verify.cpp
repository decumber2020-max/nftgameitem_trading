// verify.cpp - Part 10: checks the whole chain (Member 3)
// We walk from the genesis block to the last block with a pointer. For each block we check:
//   (a) the hash is correct   (b) the previous-hash link   (c) proof of work
//   (d) transaction hashes and Merkle root   (e) signatures
//   (f) balances and NFT owners (no negative balance, no double spending, no selling by a non-owner)
// We stop at the FIRST problem and say which block and why.
// (The smart rules blacklist and daily limit are checked when a transaction is created and mined.)
#include <iostream>
#include <string>
#include "functions.h"
using namespace std;

// remembers where and why the check failed
bool failAt(int block, string why, int &badBlock, string &reason) {
    badBlock = block;
    reason = why;
    return false;
}

// Replays ONE transaction on the replay arrays balance[] and owner[].
// Returns false (with a reason) if the transaction would be impossible.
bool replayTransaction(Transaction t, int balance[], int owner[], string &reason) {
    if (t.amount <= 0 || t.fee < 0) {
        reason = "impossible amount or fee";
        return false;
    }
    if (!walletExists(t.receiverID)) {
        reason = "receiver wallet " + to_string(t.receiverID) + " does not exist";
        return false;
    }

    if (t.type == TX_COIN) {
        if (t.senderID != -1) {
            if (!walletExists(t.senderID)) {
                reason = "sender wallet " + to_string(t.senderID) + " does not exist";
                return false;
            }
            if (balance[t.senderID] < t.amount + t.fee) {
                reason = walletName(t.senderID) + " would get a negative balance (has " + to_string(balance[t.senderID]) +
                         ", spends " + to_string(t.amount + t.fee) + "). Double spending?";
                return false;
            }
            balance[t.senderID] = balance[t.senderID] - t.amount - t.fee;
        }
        balance[t.receiverID] = balance[t.receiverID] + t.amount;
        return true;
    }

    if (t.type == TX_NFT) {
        if (!walletExists(t.senderID)) {
            reason = "seller wallet " + to_string(t.senderID) + " does not exist";
            return false;
        }
        int i = findNFT(t.itemID);
        if (i == -1) {
            reason = "item " + to_string(t.itemID) + " does not exist";
            return false;
        }
        if (owner[i] != t.senderID) {
            reason = walletName(t.senderID) + " did not own item " + to_string(t.itemID) + " at this point (owner was " +
                     walletName(owner[i]) + "). Sold twice or sold by a non-owner!";
            return false;
        }
        if (balance[t.receiverID] < t.amount || balance[t.senderID] < t.fee) {
            reason = "a balance would become negative in this NFT sale";
            return false;
        }
        balance[t.receiverID] = balance[t.receiverID] - t.amount;
        balance[t.senderID] = balance[t.senderID] + t.amount - t.fee;
        owner[i] = t.receiverID;
        return true;
    }

    reason = "unknown transaction type";
    return false;
}

// Checks the whole chain. Returns true if it is valid.
// If not: badBlock = the first bad block (-1 = the wallets/NFT lists, not one block), reason = why.
bool verifyChain(int &badBlock, string &reason) {
    badBlock = -1;
    reason = "";
    if (chain.genesis == NULL) {
        reason = "The chain is empty";
        return false;
    }

    // arrays used to replay the history from the start
    int balance[MAX_WALLETS];
    int owner[MAX_NFTS];
    for (int i = 0; i < walletCount; i++) {
        balance[i] = 0;                          // everybody starts with 0 coins (genesis gives the coins)
    }
    for (int i = 0; i < nftCount; i++) {
        owner[i] = nfts[i].creatorID;            // every NFT starts with its creator
    }

    Block *prev = NULL;
    Block *b = chain.genesis;
    int position = 0;

    while (b != NULL) {
        string where = "Block " + to_string(position) + ": ";

        if (b->index != position) {
            return failAt(position, where + "the index says " + to_string(b->index) + " but the block is number " + to_string(position), badBlock, reason);
        }
        if (b->txCount < 1 || b->txCount > MAX_TX) {
            return failAt(position, where + "impossible number of transactions", badBlock, reason);
        }

        // (a) recalculate the block hash and compare it with the stored one
        string newHash = hashBlock(b);
        if (newHash != b->hash) {
            return failAt(position, where + "(a) HASH MISMATCH. Stored " + b->hash + ", recalculated " + newHash +
                          ". The block data was changed.", badBlock, reason);
        }

        // (b) the previous hash must be the hash of the block before
        if (position == 0) {
            if (b->prevHash != "0000") {
                return failAt(position, where + "(b) the genesis block must have previous hash 0000", badBlock, reason);
            }
        } else if (b->prevHash != prev->hash) {
            return failAt(position, where + "(b) PREVIOUS HASH MISMATCH. It stores " + b->prevHash + " but block " +
                          to_string(position - 1) + " has hash " + prev->hash + ". An earlier block was changed.", badBlock, reason);
        }

        // (c) proof of work (the genesis block is not mined)
        if (position > 0 && (b->difficulty < 1 || !hasLeadingZeros(b->hash, b->difficulty))) {
            return failAt(position, where + "(c) PROOF OF WORK is not satisfied: hash " + b->hash + " does not start with " +
                          to_string(b->difficulty) + " zeros", badBlock, reason);
        }

        // (d) every transaction hash, then the Merkle root
        for (int i = 0; i < b->txCount; i++) {
            string h = hashTransaction(b->txs[i]);
            if (h != b->txs[i].hash) {
                return failAt(position, where + "(d) TRANSACTION #" + to_string(i) + " (id " + to_string(b->txs[i].id) +
                              ") WAS MODIFIED: stored hash " + b->txs[i].hash + ", its data gives " + h, badBlock, reason);
            }
        }
        string root = merkleRoot(b->txs, b->txCount);
        if (root != b->merkleRoot) {
            return failAt(position, where + "(d) MERKLE ROOT MISMATCH. Stored " + b->merkleRoot + ", recalculated " + root, badBlock, reason);
        }

        // (e) signatures (the miner's reward and the genesis coins have no signature)
        for (int i = 0; i < b->txCount; i++) {
            if (b->txs[i].senderID >= 0 && !checkSignature(b->txs[i])) {
                return failAt(position, where + "(e) INVALID SIGNATURE on transaction #" + to_string(i) + " (id " +
                              to_string(b->txs[i].id) + ") from " + walletName(b->txs[i].senderID), badBlock, reason);
            }
        }

        // (f) replay the transactions: balances and NFT owners
        string why;
        if (position == 0) {
            for (int i = 0; i < b->txCount; i++) {
                if (!replayTransaction(b->txs[i], balance, owner, why)) {
                    return failAt(position, where + "(f) transaction #" + to_string(i) + ": " + why, badBlock, reason);
                }
            }
        } else {
            if (b->txs[0].senderID != -1 || b->txs[0].type != TX_COIN) {
                return failAt(position, where + "(f) the first transaction must be the miner's reward", badBlock, reason);
            }
            int fees = 0;
            for (int i = 1; i < b->txCount; i++) {
                if (b->txs[i].senderID < 0) {
                    return failAt(position, where + "(f) transaction #" + to_string(i) + " creates coins from nothing", badBlock, reason);
                }
                if (!replayTransaction(b->txs[i], balance, owner, why)) {
                    return failAt(position, where + "(f) transaction #" + to_string(i) + " (id " + to_string(b->txs[i].id) +
                                  "): " + why, badBlock, reason);
                }
                fees = fees + b->txs[i].fee;
            }
            if (b->txs[0].amount != chain.reward + fees) {
                return failAt(position, where + "(f) the miner's reward is " + to_string(b->txs[0].amount) +
                              " but reward + fees = " + to_string(chain.reward + fees), badBlock, reason);
            }
            if (!replayTransaction(b->txs[0], balance, owner, why)) {
                return failAt(position, where + "(f) miner's reward: " + why, badBlock, reason);
            }
        }

        prev = b;
        b = b->next;
        position++;
    }

    if (chain.length != position || chain.latest != prev) {
        return failAt(position - 1, "The chain length or the latest pointer is wrong", badBlock, reason);
    }

    // at the end the stored balances and owners must match the replayed history
    for (int i = 0; i < walletCount; i++) {
        if (wallets[i].balance != balance[i]) {
            return failAt(-1, "WALLET LIST: " + walletName(i) + " is stored with " + to_string(wallets[i].balance) +
                          " coins but the blockchain history gives " + to_string(balance[i]) +
                          ". The balance was edited outside the blockchain.", badBlock, reason);
        }
    }
    for (int i = 0; i < nftCount; i++) {
        if (nfts[i].ownerID != owner[i]) {
            return failAt(-1, "NFT LIST: item " + to_string(nfts[i].itemID) + " (" + nfts[i].itemName + ") is stored as owned by " +
                          walletName(nfts[i].ownerID) + " but the blockchain history says " + walletName(owner[i]) +
                          ". The owner was edited outside the blockchain.", badBlock, reason);
        }
    }
    return true;
}
