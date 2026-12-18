// hash.cpp - Part 1: our own hash function (Member 1)
// A hash turns any text into a short code.
//   - the same text always gives the same code
//   - changing ONE character gives a completely different code
#include <iostream>
#include <string>
#include "functions.h"
using namespace std;

// Turns a name and a roll number into one big number. We use it to build our SEED.
unsigned long long nameToNumber(string name, int rollNo) {
    unsigned long long n = 0;      // "unsigned long long" = big whole number (64 bits), never negative
    int len = (int)name.length();
    for (int i = 0; i < len; i++) {
        char c = name[i];
        if (c >= 'A' && c <= 'Z') {
            c = c + 32;            // make the letter lowercase
        }
        n = n * 31 + c;            // mix the letter into the number
    }
    return n * 1000003 + rollNo;   // finally mix in the roll number
}

// The hash as a number.
// Steps: SEED -> for every character: XOR, multiply, rotate -> NAND -> final mixing
unsigned long long hashNumber(string text) {
    // SEED: unique to our team (names + roll numbers 587634, 599590, 600155)
    unsigned long long seed = nameToNumber("manahil", 587634)
                            ^ (nameToNumber("maryam", 599590) << 7)
                            ^ (nameToNumber("umber", 600155) << 13);

    int len = (int)text.length();
    unsigned long long h = seed + len;    // starting value
    h = h * 81;                           // formula from our slide: (SEED + value) * 81

    // go through the text one character at a time
    for (int i = 0; i < len; i++) {
        unsigned char c = text[i];
        h = h ^ c;                        // XOR the character into the hash
        h = h * 1099511628211ULL;         // multiply by a big prime number
        h = (h << 13) | (h >> 51);        // rotate the bits 13 places to the left
    }

    // NAND step from our slide: ~(A & B).
    // We split the hash into two halves (hi = top 32 bits, lo = bottom 32 bits).
    // A = hi, B = a rotated copy of hi. The NAND result is XORed into lo.
    // (Using a half only for the NAND means no information is lost, so different texts stay different.)
    unsigned long long hi = h >> 32;
    unsigned long long lo = h & 0xFFFFFFFFULL;
    unsigned long long rotated = ((hi << 7) | (hi >> 25)) & 0xFFFFFFFFULL;   // rotate hi inside 32 bits
    lo = lo ^ ((~(hi & rotated)) & 0xFFFFFFFFULL);
    h = (hi << 32) | lo;

    // final mixing, so even the last character changes all the bits
    h = h ^ (h >> 33);
    h = h * 0xFF51AFD7ED558CCDULL;
    h = h ^ (h >> 33);
    h = h * 0xC4CEB9FE1A85EC53ULL;
    h = h ^ (h >> 33);
    return h;
}

// Converts the hash number into text: 16 hex characters (0-9 and a-f)
string hashText(string text) {
    unsigned long long h = hashNumber(text);
    string digits = "0123456789abcdef";
    string result = "";
    for (int i = 15; i >= 0; i--) {
        int part = (int)((h >> (i * 4)) & 15);   // take 4 bits = one hex digit
        result = result + digits[part];
    }
    return result;
}

// Puts ALL fields of a transaction (except signature, hash and status) into one text
string transactionText(Transaction t) {
    return to_string(t.id) + "|" + to_string(t.type) + "|" + to_string(t.senderID) + "|" +
           to_string(t.receiverID) + "|" + to_string(t.itemID) + "|" + to_string(t.amount) + "|" +
           to_string(t.fee) + "|" + to_string(t.timestamp);
}

string hashTransaction(Transaction t) {
    return hashText(transactionText(t));
}

// Hash of a block. It contains prevHash, so changing an old block breaks the link.
string hashBlock(Block *b) {
    string text = to_string(b->index) + "|" + to_string(b->timestamp) + "|" + b->prevHash + "|" +
                  b->merkleRoot + "|" + to_string(b->nonce) + "|" + to_string(b->difficulty) + "|" + b->message;
    return hashText(text);
}

// Avalanche demo: shows both hashes and counts how many of the 64 bits are different
void hashDemo(string a, string b) {
    cout << "  \"" << a << "\" -> " << hashText(a) << endl;
    cout << "  \"" << b << "\" -> " << hashText(b) << endl;
    unsigned long long x = hashNumber(a) ^ hashNumber(b);   // XOR: a 1 marks a different bit
    int different = 0;
    for (int i = 0; i < 64; i++) {
        if ((x >> i) & 1) {
            different++;
        }
    }
    cout << "  Bits that changed: " << different << " out of 64" << endl;
}
