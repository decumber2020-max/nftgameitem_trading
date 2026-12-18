// assets.cpp - Part 3: NFT management (Member 2)
#include <iostream>
#include <string>
#include "functions.h"
using namespace std;

// looks for an NFT by its id. Returns its position in nfts[] or -1 if not found.
int findNFT(int itemID) {
    for (int i = 0; i < nftCount; i++) {
        if (nfts[i].itemID == itemID) {
            return i;
        }
    }
    return -1;
}

// adds a new NFT. The owner is also the creator. Returns false if something is wrong.
bool createNFT(int itemID, string name, string type, int owner) {
    if (nftCount >= MAX_NFTS || findNFT(itemID) != -1 || !walletExists(owner)) {
        return false;
    }
    nfts[nftCount].itemID = itemID;
    nfts[nftCount].itemName = name;
    nfts[nftCount].itemType = type;
    nfts[nftCount].ownerID = owner;
    nfts[nftCount].creatorID = owner;
    nftCount++;
    return true;
}

// the next free item id (biggest id + 1)
int nextNFTId() {
    int biggest = 0;
    for (int i = 0; i < nftCount; i++) {
        if (nfts[i].itemID > biggest) {
            biggest = nfts[i].itemID;
        }
    }
    return biggest + 1;
}

void showNFT(int position) {
    cout << "   item " << nfts[position].itemID << ": " << nfts[position].itemName
         << " (" << nfts[position].itemType << ") owner: " << walletName(nfts[position].ownerID) << endl;
}

// prints only the NFTs of one wallet
void showNFTsOf(int walletId) {
    bool found = false;
    for (int i = 0; i < nftCount; i++) {
        if (nfts[i].ownerID == walletId) {
            showNFT(i);
            found = true;
        }
    }
    if (!found) {
        cout << "   (no NFTs)" << endl;
    }
}
