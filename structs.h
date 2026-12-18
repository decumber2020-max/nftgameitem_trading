// structs.h - all structs, constants and global variables (Member 1)
// Every .cpp file includes this file, so everybody uses the same data.
#ifndef STRUCTS_H
#define STRUCTS_H

#include <string>
using namespace std;

// ---------- maximum sizes (we use arrays, so we need fixed sizes) ----------
const int MAX_WALLETS = 20;
const int MAX_NFTS    = 100;
const int MAX_TX      = 12;      // max transactions in one block (slot 0 is the miner's reward)
const int MAX_MEMPOOL = 30;
const int MAX_REJECTS = 50;

// ---------- game settings ----------
const int ADMIN_ID    = 0;       // wallet 0 is the game admin (can blacklist wallets)
const int DAY_LENGTH  = 5;       // one "day" = 5 blocks (a simulation has no real days)
const int DAILY_LIMIT = 500;     // a wallet may spend at most 500 coins per "day"
const long long PUBLIC_E = 17;   // public number used by our toy signature scheme

// ---------- names for numbers (easier to read than 0, 1, 2) ----------
const int TX_COIN = 0;           // transaction type: send coins
const int TX_NFT  = 1;           // transaction type: sell an NFT
const int PENDING   = 0;         // transaction status
const int CONFIRMED = 1;
const int REJECTED  = 2;

// A wallet is like a bank account of one player. userID = position in the wallets array.
struct Wallet {
    string    username;
    int       userID;
    long long publicKey;         // toy RSA: public key = n
    long long privateKey;        // toy RSA: private key = d
    string    address;           // made from the public key
    int       balance;           // coins
    bool      blacklisted;       // true = flagged by the admin, cannot trade
    int       spentToday;        // coins spent in the current "day"
    int       dayNumber;         // which "day" spentToday belongs to
};

// An NFT = one game item (sword, skin, land ...)
struct NFT {
    int    itemID;
    string itemName;
    string itemType;             // Avatar, Weapon, Skin, Accessory or Land
    int    ownerID;              // wallet that owns it now
    int    creatorID;            // wallet that owned it first (needed to re-check the history)
};

// A transaction. TX_COIN: sender pays "amount" coins to receiver. senderID = -1 is the miner's reward.
//                TX_NFT : sender SELLS item "itemID" to receiver, receiver pays "amount" coins.
struct Transaction {
    int       id;
    int       type;              // TX_COIN or TX_NFT
    int       senderID;
    int       receiverID;
    int       itemID;            // -1 for coin transfers
    int       amount;
    int       fee;               // paid by the sender to the miner
    long      timestamp;
    long long signature;         // made with the sender's private key
    string    hash;              // hash of the fields above
    int       status;            // PENDING, CONFIRMED or REJECTED
};

// A block. "next" points to the following block (linked list).
struct Block {
    int         index;
    long        timestamp;
    string      prevHash;        // hash of the previous block
    string      merkleRoot;      // one hash for all transactions of the block
    string      hash;            // hash of this block
    int         nonce;           // the number we change until the hash starts with zeros
    int         difficulty;      // how many zeros the hash must start with
    string      message;         // genesis block: team, members, message. Other blocks: "-"
    Transaction txs[MAX_TX];
    int         txCount;
    Block      *next;
};

// Transactions waiting to be mined
struct Mempool {
    Transaction pending[MAX_MEMPOOL];
    int         count;
    int         maxSize;
};

// The chain: pointers to the first and last block
struct Blockchain {
    Block *genesis;
    Block *latest;
    int    length;
    int    difficulty;
    int    reward;               // coins the miner gets for each block
};

// ---------- global variables (created in main.cpp, used by every file) ----------
extern Blockchain chain;
extern Mempool    mempool;
extern Wallet     wallets[MAX_WALLETS];
extern int        walletCount;
extern NFT        nfts[MAX_NFTS];
extern int        nftCount;
extern int        nextTxId;
extern string     rejectReasons[MAX_REJECTS];
extern int        rejectCount;
// statistics collected while mining
extern int        blocksMined;
extern int        totalAttempts;
extern double     totalMiningSeconds;

#endif
