// wallet.cpp - Part 2 and 5: wallets and toy digital signatures (Member 1)
// Toy RSA with small prime numbers:
//   public key n, private key d, and the public number e = 17 (PUBLIC_E)
//   sign:   signature = (hash of the transaction) ^ d  mod n
//   verify: signature ^ e  mod n  must equal the hash   (only the PUBLIC key is needed)
// It is NOT secure (the numbers are tiny) but it shows how signatures work.
#include <iostream>
#include <string>
#include <cstdlib>
#include "functions.h"
using namespace std;

// is n a prime number?
bool isPrime(int n) {
    if (n < 2) {
        return false;
    }
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            return false;
        }
    }
    return true;
}

// picks a random prime number between 1000 and 2999
int randomPrime() {
    while (true) {
        int x = 1000 + rand() % 2000;
        if (isPrime(x)) {
            return x;
        }
    }
}

// calculates (base ^ exp) % mod quickly
long long powerMod(long long base, long long exp, long long mod) {
    long long result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exp = exp / 2;
    }
    return result;
}

// Creates a wallet with a new key pair. It starts with 0 coins.
// Returns the wallet id, or -1 if there is no space left.
int createWallet(string name) {
    if (walletCount >= MAX_WALLETS) {
        return -1;
    }
    int id = walletCount;

    // pick two different primes p and q (phi must not be divisible by 17)
    long long p, q, phi;
    do {
        p = randomPrime();
        q = randomPrime();
        phi = (p - 1) * (q - 1);
    } while (p == q || phi % PUBLIC_E == 0);

    // private key d: the number where (17 * d) % phi == 1
    long long d = 1;
    while ((PUBLIC_E * d) % phi != 1) {
        d++;
    }

    wallets[id].username = name;
    wallets[id].userID = id;
    wallets[id].publicKey = p * q;
    wallets[id].privateKey = d;
    wallets[id].address = "CR" + hashText(to_string(p * q)).substr(0, 8);   // address made from the public key
    wallets[id].balance = 0;
    wallets[id].blacklisted = false;
    wallets[id].spentToday = 0;
    wallets[id].dayNumber = 0;
    walletCount++;
    return id;
}

bool walletExists(int id) {
    return id >= 0 && id < walletCount;
}

// text for printing a wallet, example "#2 Maryam"
string walletName(int id) {
    if (id < 0) {
        return "SYSTEM";
    }
    if (!walletExists(id)) {
        return "#" + to_string(id) + " (unknown)";
    }
    return "#" + to_string(id) + " " + wallets[id].username;
}

// Signs a transaction with the PRIVATE key of the sender
long long signTransaction(Transaction t) {
    long long n = wallets[t.senderID].publicKey;
    long long d = wallets[t.senderID].privateKey;
    long long m = (long long)(hashNumber(transactionText(t)) % (unsigned long long)n);
    return powerMod(m, d, n);
}

// Checks the signature using only the PUBLIC key of the sender
bool checkSignature(Transaction t) {
    if (!walletExists(t.senderID)) {
        return false;
    }
    long long n = wallets[t.senderID].publicKey;
    if (n < 2 || t.signature < 0 || t.signature >= n) {
        return false;                    // impossible values (for example after a file was edited)
    }
    long long m = (long long)(hashNumber(transactionText(t)) % (unsigned long long)n);
    return powerMod(t.signature, PUBLIC_E, n) == m;
}
