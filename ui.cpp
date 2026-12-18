// ui.cpp - the menu, input checking and the blockchain explorer (Member 3)
#include <iostream>
#include <string>
#include <cstdlib>
#include "functions.h"
using namespace std;

// ---------------------------------------------------------------- reading input safely
// asks for a whole number between low and high and repeats until the user types a valid one
int readInt(string prompt, int low, int high) {
    int x;
    while (true) {
        cout << prompt;
        cin >> x;
        if (cin.eof()) {                    // input ended (for example a closed file): leave cleanly
            freeChain();
            exit(0);
        }
        if (cin.fail()) {                   // the user typed letters instead of a number
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "  Please type a whole number." << endl;
        } else {
            cin.ignore(1000, '\n');
            if (x >= low && x <= high) {
                return x;
            }
            cout << "  The number must be from " << low << " to " << high << "." << endl;
        }
    }
}

// asks for one word (no spaces)
string readWord(string prompt) {
    string word;
    cout << prompt;
    cin >> word;
    if (cin.eof()) {
        freeChain();
        exit(0);
    }
    cin.ignore(1000, '\n');
    if (word.length() > 20) {
        word = word.substr(0, 20);
    }
    return word;
}

// ---------------------------------------------------------------- printing helpers
string statusText(int status) {
    if (status == CONFIRMED) return "confirmed";
    if (status == REJECTED) return "rejected";
    return "pending";
}

// one line that describes a transaction
string describeTx(Transaction t) {
    if (t.type == TX_COIN) {
        if (t.senderID == -1) {
            return "REWARD/GRANT: " + to_string(t.amount) + " coins to " + walletName(t.receiverID);
        }
        return walletName(t.senderID) + " sends " + to_string(t.amount) + " coins to " + walletName(t.receiverID) +
               " (fee " + to_string(t.fee) + ")";
    }
    return walletName(t.senderID) + " sells item " + to_string(t.itemID) + " to " + walletName(t.receiverID) +
           " for " + to_string(t.amount) + " coins (fee " + to_string(t.fee) + ")";
}

// prints everything about one block
void showBlock(Block *b) {
    cout << "\n----- BLOCK " << b->index << " -----" << endl;
    cout << "Timestamp   : " << b->timestamp << endl;
    cout << "Prev hash   : " << b->prevHash << endl;
    cout << "Merkle root : " << b->merkleRoot << endl;
    cout << "Hash        : " << b->hash << endl;
    cout << "Nonce       : " << b->nonce << "   Difficulty: " << b->difficulty << endl;
    if (b->message != "-") {
        string text = b->message;
        for (int i = 0; i < (int)text.length(); i++) {
            if (text[i] == '_') {
                text[i] = ' ';              // show underscores as spaces
            }
        }
        cout << "Message     : " << text << endl;
    }
    cout << "Transactions (" << b->txCount << "):" << endl;
    for (int i = 0; i < b->txCount; i++) {
        cout << "   [" << i << "] tx " << b->txs[i].id << ": " << describeTx(b->txs[i])
             << " [" << statusText(b->txs[i].status) << "]" << endl;
    }
}

// ---------------------------------------------------------------- menu actions
// 1. Create wallet
void createWalletMenu() {
    string name = readWord("Username (one word): ");
    int id = createWallet(name);
    if (id == -1) {
        cout << "  No more wallets can be created." << endl;
        return;
    }
    cout << "  Wallet created!  ID: " << id << "  Address: " << wallets[id].address << endl;
    cout << "  Public key: " << wallets[id].publicKey << "   Balance: 0 coins (ask someone to send you some)" << endl;
}

// 2. View wallet / balance
void viewWalletMenu() {
    cout << "  (type -1 to see all wallets)" << endl;
    int id = readInt("Wallet ID: ", -1, 1000);
    for (int i = 0; i < walletCount; i++) {
        if (id == -1 || id == i) {
            cout << "\nWallet " << wallets[i].userID << ": " << wallets[i].username << endl;
            cout << "   Address    : " << wallets[i].address << endl;
            cout << "   Public key : " << wallets[i].publicKey << endl;
            cout << "   Balance    : " << wallets[i].balance << " coins";
            if (wallets[i].blacklisted) {
                cout << "   ** BLACKLISTED **";
            }
            cout << endl;
            cout << "   NFTs:" << endl;
            showNFTsOf(i);
        }
    }
    if (id >= walletCount) {
        cout << "  That wallet does not exist." << endl;
    }
}

// 3. Create NFT
void createNFTMenu() {
    string name = readWord("Item name (one word): ");
    cout << "  1 Avatar   2 Weapon   3 Skin   4 Accessory   5 Land" << endl;
    int t = readInt("Item type (1-5): ", 1, 5);
    string type = "Avatar";
    if (t == 2) type = "Weapon";
    if (t == 3) type = "Skin";
    if (t == 4) type = "Accessory";
    if (t == 5) type = "Land";
    int owner = readInt("Owner wallet ID: ", 0, 1000);
    int id = nextNFTId();
    if (createNFT(id, name, type, owner)) {
        cout << "  NFT created with item ID " << id << " and given to " << walletName(owner) << endl;
    } else {
        cout << "  Could not create the NFT (wallet does not exist or the NFT list is full)." << endl;
    }
}

// 4. View NFTs
void viewNFTsMenu() {
    cout << "All NFTs (" << nftCount << "):" << endl;
    for (int i = 0; i < nftCount; i++) {
        showNFT(i);
    }
}

// 5. Create transaction
void createTransactionMenu() {
    cout << "  1. Send coins" << endl;
    cout << "  2. Sell an NFT" << endl;
    int choice = readInt("Choose: ", 1, 2);
    string reason;
    bool ok;
    if (choice == 1) {
        int sender = readInt("Sender wallet ID: ", -1000, 1000);
        int receiver = readInt("Receiver wallet ID: ", -1000, 1000);
        int amount = readInt("Amount: ", -1000000, 1000000);
        int fee = readInt("Fee: ", -1000, 1000);
        ok = sendCoins(sender, receiver, amount, fee, reason);
    } else {
        int seller = readInt("Seller wallet ID (the sender, signs the sale): ", -1000, 1000);
        int buyer = readInt("Buyer wallet ID (pays): ", -1000, 1000);
        int item = readInt("NFT item ID: ", -1000, 100000);
        int price = readInt("Price in coins: ", -1000000, 1000000);
        int fee = readInt("Fee (paid by the seller): ", -1000, 1000);
        ok = sellNFT(seller, buyer, item, price, fee, reason);
    }
    if (ok) {
        cout << "  [OK] Transaction signed and added to the mempool (pending)." << endl;
    } else {
        cout << "  [REJECTED] " << reason << endl;
    }
}

// 6. View transactions: pending ones first, then the confirmed ones from the chain
void viewTransactionsMenu() {
    showMempool();
    cout << "\nConfirmed transactions in the blockchain:" << endl;
    Block *b = chain.genesis;
    while (b != NULL) {
        for (int i = 0; i < b->txCount; i++) {
            cout << "   block " << b->index << ", tx " << b->txs[i].id << ": " << describeTx(b->txs[i]) << endl;
        }
        b = b->next;
    }
}

// 7. Mine a block
void mineMenu() {
    int badBlock;
    string why;
    if (!verifyChain(badBlock, why)) {
        cout << "  Refusing to mine: the chain is not valid (" << why << ")" << endl;
        return;
    }
    int miner = readInt("Miner wallet ID (gets the reward): ", 0, 1000);
    string message;
    cout << "  Mining (the hash must start with " << chain.difficulty << " zeros)..." << endl;
    Block *b = mineBlock(miner, message);
    if (b == NULL) {
        cout << "  " << message << endl;
        return;
    }
    cout << "  Block " << b->index << " mined!  Nonce: " << b->nonce << endl;
    cout << "  Hash: " << b->hash << endl;
    cout << "  Transactions: " << b->txCount - 1 << " + reward of " << b->txs[0].amount << " coins to " << walletName(miner) << endl;
    cout << message;
}

// 8. Explore the blockchain
void exploreMenu() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n--- BLOCKCHAIN EXPLORER ---" << endl;
        cout << " 1. List all blocks" << endl;
        cout << " 2. Show one block" << endl;
        cout << " 3. History of one NFT" << endl;
        cout << " 4. History of one wallet" << endl;
        cout << " 0. Back" << endl;
        choice = readInt("Choose: ", 0, 4);
        if (choice == 1) {
            Block *b = chain.genesis;
            while (b != NULL) {
                cout << "Block " << b->index << "   txs: " << b->txCount << "   nonce: " << b->nonce
                     << "   hash: " << b->hash << "   prev: " << b->prevHash << endl;
                b = b->next;
            }
        }
        else if (choice == 2) {
            int number = readInt("Block number: ", 0, chain.length - 1);
            showBlock(getBlock(number));
        }
        else if (choice == 3) {
            int id = readInt("NFT item ID: ", 1, 100000);
            int i = findNFT(id);
            if (i == -1) {
                cout << "  That NFT does not exist." << endl;
            } else {
                showNFT(i);
                cout << "   History: created for " << walletName(nfts[i].creatorID) << endl;
                Block *b = chain.genesis;
                while (b != NULL) {
                    for (int k = 0; k < b->txCount; k++) {
                        if (b->txs[k].type == TX_NFT && b->txs[k].itemID == id) {
                            cout << "   block " << b->index << ": sold by " << walletName(b->txs[k].senderID) << " to "
                                 << walletName(b->txs[k].receiverID) << " for " << b->txs[k].amount << " coins" << endl;
                        }
                    }
                    b = b->next;
                }
            }
        }
        else if (choice == 4) {
            int id = readInt("Wallet ID: ", 0, 1000);
            if (!walletExists(id)) {
                cout << "  That wallet does not exist." << endl;
            } else {
                cout << "  History of " << walletName(id) << ":" << endl;
                Block *b = chain.genesis;
                while (b != NULL) {
                    for (int k = 0; k < b->txCount; k++) {
                        if (b->txs[k].senderID == id || b->txs[k].receiverID == id) {
                            cout << "   block " << b->index << ": " << describeTx(b->txs[k]) << endl;
                        }
                    }
                    b = b->next;
                }
            }
        }
    }
}

// 9. Verify the blockchain
void verifyMenu() {
    int badBlock;
    string reason;
    if (verifyChain(badBlock, reason)) {
        cout << "  VERIFICATION PASSED: all " << chain.length << " blocks are valid." << endl;
    } else {
        cout << "  VERIFICATION FAILED - the blockchain is INVALID" << endl;
        if (badBlock >= 0) {
            cout << "  First bad block : " << badBlock << endl;
        } else {
            cout << "  First bad place : the wallet / NFT lists" << endl;
        }
        cout << "  Reason          : " << reason << endl;
    }
}

// 11. Save
void saveMenu() {
    string name = readWord("File name (example chain.txt): ");
    if (saveChain(name)) {
        cout << "  Saved wallets, NFTs, blocks and mempool to " << name << endl;
    } else {
        cout << "  Could not write the file." << endl;
    }
}

// 12. Load (and verify straight away)
void loadMenu() {
    string name = readWord("File name (example chain.txt): ");
    int result = loadChain(name);
    if (result == 1) {
        cout << "  Cannot open the file " << name << ". Nothing was changed." << endl;
        return;
    }
    if (result == 2) {
        cout << "  The file is damaged and could not be read. Starting a new chain." << endl;
        freeChain();
        startChain();
        createGenesis();
        return;
    }
    cout << "  Loaded " << chain.length << " blocks, " << walletCount << " wallets, " << nftCount << " NFTs. Verifying..." << endl;
    verifyMenu();
}

// 14. Blacklist a wallet (only the admin may do this)
void blacklistMenu() {
    int id = readInt("Wallet ID to flag or unflag: ", 1, 1000);
    if (!walletExists(id)) {
        cout << "  That wallet does not exist." << endl;
        return;
    }
    int flag = readInt("1 = blacklist, 0 = remove from blacklist: ", 0, 1);
    wallets[id].blacklisted = (flag == 1);
    cout << "  " << walletName(id) << (flag == 1 ? " is now blacklisted." : " is no longer blacklisted.") << endl;
}

// 15. Hash demo
void hashMenu() {
    cout << "Avalanche demo: one changed character gives a totally different hash" << endl;
    hashDemo("Sword", "sword");
    hashDemo("Sword", "Sworf");
}

// 16. Quick demo: a few transactions and 2 mined blocks
void quickDemo() {
    if (chain.length != 1 || mempool.count != 0) {
        cout << "  The quick demo only works on a fresh chain (only the genesis block)." << endl;
        return;
    }
    string reason;
    string message;
    cout << "  Block 1: Maryam pays Umber, Maryam sells Shield to Manahil, Manahil sells Sword to Umber" << endl;
    sendCoins(2, 3, 100, 2, reason);
    sellNFT(2, 1, 2, 150, 5, reason);
    sellNFT(1, 3, 1, 200, 3, reason);
    mineBlock(3, message);
    cout << "  Block 2: Admin sells the Crown to Maryam" << endl;
    sellNFT(0, 2, 4, 300, 4, reason);
    mineBlock(1, message);
    cout << "  Done! The chain now has " << chain.length << " blocks. Try options 8, 9 and 10." << endl;
}

void showMenu() {
    cout << "\n===== NFT GAMING UNIVERSE - BLOCKCHAIN SIMULATOR =====" << endl;
    cout << " 1. Create Wallet" << endl;
    cout << " 2. View Wallet / Balance" << endl;
    cout << " 3. Create NFT" << endl;
    cout << " 4. View NFTs" << endl;
    cout << " 5. Create Transaction / Sell NFT" << endl;
    cout << " 6. View Transactions" << endl;
    cout << " 7. Mine Block" << endl;
    cout << " 8. Explore Blockchain" << endl;
    cout << " 9. Verify Blockchain" << endl;
    cout << "10. Demonstrate Tampering" << endl;
    cout << "11. Save Blockchain" << endl;
    cout << "12. Load Blockchain" << endl;
    cout << "13. View Statistics" << endl;
    cout << "14. Blacklist a Wallet (admin)" << endl;
    cout << "15. Hash Avalanche Demo" << endl;
    cout << "16. Quick Demo" << endl;
    cout << " 0. Exit" << endl;
}

// the main loop: show the menu, read the choice, call the right function, repeat
void runMenu() {
    cout << "Genesis block created. Wallets: 0 Admin, 1 Manahil, 2 Maryam, 3 Umber (NFT items 1-6)." << endl;
    int choice = -1;
    while (choice != 0) {
        showMenu();
        choice = readInt("Choose an option: ", 0, 16);
        if (choice == 1) createWalletMenu();
        else if (choice == 2) viewWalletMenu();
        else if (choice == 3) createNFTMenu();
        else if (choice == 4) viewNFTsMenu();
        else if (choice == 5) createTransactionMenu();
        else if (choice == 6) viewTransactionsMenu();
        else if (choice == 7) mineMenu();
        else if (choice == 8) exploreMenu();
        else if (choice == 9) verifyMenu();
        else if (choice == 10) tamperMenu();
        else if (choice == 11) saveMenu();
        else if (choice == 12) loadMenu();
        else if (choice == 13) showStats();
        else if (choice == 14) blacklistMenu();
        else if (choice == 15) hashMenu();
        else if (choice == 16) quickDemo();
    }
}
