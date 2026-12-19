# Chain Reaper - NFT Gaming Universe (CS 110 Semester Project)

A console blockchain simulator in C++. Only basic C++ is used: structs, functions, `if`/`else`, loops,
arrays, pointers for the block list, `rand`/`srand`, `ctime`, `cstdlib`, `iostream`
(plus `string` and `fstream` for text and for saving/loading files).

## 1. Files and who owns them

| 1 - data model, cryptography | `structs.h`, `functions.h`, `hash.cpp`, `wallet.cpp`, `merkle.cpp`, `genesis.cpp`, `storage.cpp` |
| 2 - NFTs, transactions, rules, mempool | `assets.cpp`, `transaction.cpp`, `rules.cpp`, `mempool.cpp`, `stats.cpp` |
| 3 - mining, chain, verification, interface | `mining.cpp`, `chain.cpp`, `verify.cpp`, `tamper.cpp`, `ui.cpp`, `main.cpp` |
 
## 2. How to compile and run

first EXTRACT the zip (right-click > Extract All), then add all cpp files in source files in visual studio and then build solution , then run windows debugger 
OR
Simply click exe file uploaded along the zip folder and program runs and shows output.
## 3. Menu

| # | Option |
| 1 | Create wallet |
Includes public key ,address ,balance starts with 0 ,wallet id and need to enter username
 | 2 | View wallet ( balance and its NFTs )|
| 3 | Create NFT (name, type, owner,will also allot nft id) |
| 4 | View all NFTs |
| 5 | Create transaction: send coins or sell an NFT |(you need senders and recievers wallet id and nft id(only for opt 2))
| 6 | View transactions (pending and confirmed) |
| 7 | Mine block (proof of work, reward + fees) |
| 8 | Explore blockchain (blocks, NFT history, wallet history) |
| 9 | Verify blockchain |
| 10 | Demonstrate tampering (5 attacks, each undone afterwards) |
| 11 | Save blockchain to a file |
| 12 | Load blockchain from a file (verifies automatically) |
| 13 | Statistics |
| 14 | Blacklist a wallet |(can also remove from blacklist)
| 15 | Hash avalanche demo |
0 for exiting the program

Start wallets: 0 Admin (10000 coins), 1 Manahil, 2 Maryam, 3 Umber (1000 coins each). Founder NFTs 1-6 belong to the founders.

1. In order to increase coins , you can start mining and will receive rewards .
2. After a wallet is blacklisted it cannot participate in trade.
3. In order to create transaction ,first start with option 5 which sends it to mempool and then mining allows to pass transaction. And it is added to a block
4. If you save a file the entire blocks created their history is saved and next time you start it contains data from previous blocks history. 


## 4. Sample session

```
if  Admin sends 100 coins to Manahil (fee 2)  -> pending in the mempool
7 -> 0                  mine a block (miner = wallet 0)           -> transaction confirmed + reward.
9                       VERIFICATION PASSED
5 -> 2 -> 3,1,2,50,1    Umber tries to sell Shield (not his):     [REJECTED] Ownership rule
5 -> 1 -> 1,2,900,1     Manahil sends 900 coins:                  [REJECTED] Daily limit rule
14 -> 2, 1              admin blacklists Maryam
5 -> 1 -> 2,3,10,1      Maryam tries to send coins:               [REJECTED] Blacklist rule
10 -> 1 -> 1,1,9999     change an amount: TAMPERING DETECTED, block 1, transaction modified
11 -> chain.txt         save
(edit chain.txt by hand in Notepad)  12 -> chain.txt    the loader reports the block and the reason
```

## 5. Design summary

* **Theme:** NFT game items. **Twist:** smart rules - ownership, escrow, blacklist, daily spending limit (a "day" = 5 blocks).
* **Hash:** 64-bit. Per character: XOR, multiply by a prime, rotate. Then a NAND step and a final mix. SEED = team names + roll numbers 587634, 599590, 600155. Output = 16 hex digits.
* **Signatures:** toy RSA with small primes: `sign = hash^d mod n`, `verify = sig^17 mod n == hash`. The seller signs an NFT sale.
* **Merkle root:** hashes are combined in pairs with arrays. An odd last hash is used twice.
* **Escrow:** when an NFT sale is applied the buyer's coins are locked, the NFT moves, then the coins are released to the seller.
* **Miner reward:** the first transaction of every block is the coinbase (reward + fees). The verifier checks its amount.
* **Verification:** (a) hash, (b) previous-hash link, (c) proof of work, (d) transaction hashes and Merkle root, (e) signatures, (f) replay of balances and NFT owners. It stops at the first failure and prints the block and the reason.
* **Memory:** blocks are created with `new` and linked with `next`. `freeChain()` deletes all of them before the program ends.

## 6. Limits 

* The signature scheme is a toy and not secure. Public keys are stored in the save file, not on the chain.
* The wallet list and NFT list live outside the blocks. The verifier recalculates them from the blocks and complains if they differ.
* The blacklist and the daily limit are checked when a transaction is created and when it is mined, not by the verifier.
* Maximum sizes are fixed arrays: 20 wallets, 100 NFTs, 12 transactions per block, 30 pending transactions. 500 coins daily spending limit

