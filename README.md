I got my sha256 files/library from:

https://github.com/B-Con/crypto-algorithms/blob/master/sha256.h

Author: Robert Edwards
Class: CSPB 2270 - Data Structures
Instructor: Curry Guinn, CurryGuinnCSPB

1.) Backgorund
2.) How to run this program

Project Overview:

For this project I implemented a simplified blockchain system that uses a merkle tree inside each block to store and verify activity data. I used a sha256 hashing function for the merkle tree hash implementation and I implemented this github library for that:

https://github.com/B-Con/crypto-algorithms/blob/master/sha256.h

The two data structures I used are:

- Blockchain
- Merkle Tree

**Merkle Tree**

My merkle tree is a working binary tree but it is stored in a heap-style indexing, which follows the theme of bitcoin and most blockchain systems that use merkle tree. With that, this means the nodes are stored in a single vector where the root node is index 0 and the children are as follows:

left = 2*i + 1
right = 2*i + 2

This affords a more intuitive approach for implementation on my end end but also, blockchains in general require fast traversals, easy hashing, easy serialization, etc and the heap store beats a binary tree in those regards.

**Blockchain**

This project was inspired by my brother mentioning a book he had read that talked about a social media platform that allowed the user to control and make money off of their data. I thought it would be a fun idea to really challenge myself with a project so I could learn C++ better and become a better programmer, bitcoin and most cryptocurrency has also always been shrouded in mystery so I thought it would be cool to follow that style of implementation to learn even more.

I did only implement one block in my blockchain but it's setup so that it can be extended to multiple bloxks if I decided to continue to work on this after finishing up with the data structures class. The next steps I would take for that would be to passing the previous block's hash into the next block header, implementing an addBlock function and maintaining a vector of blocks.

There's a number of other things that don't make this a true copycat of bitcoin's blockchain and that includes proof of work, validation and automatic block timings to name a few. There's a lot that goes into a blockchain! Which I learned working on this project and it's pretty cool.

**Additional Discussion**

The most difficult portion of this project was definitely trying to implement sha256 myself, it is truly a beast and I spent a lot of time on it- much more than I wanted to so I folded and implemented a version I found on github so I could spend more time working on the main focus of the project- the merkle tree and the blockchain.

Reflecting back on the project as a whole, it took a lot of time **not** coding, so I could code this effectively and I was happy with that because it forced me to think in a true "I have to do this myself and I can plan/implement this how I see fit- knowing in the back of my mind that there is an efficient/effective way to implement it and a slower/less effective way and I had to make that distinction myself.

I did also spend some time implementing my merkle tree as a true tree data structure and then stumbled upon some resources that had it implemented as a binary heap and tht's how bitcoin does it and the latter half of this data structures course way more focused on pointers so i chose to get a refresher on heaps and learn a new way to implement them.

---

                    How to Run this File:

- Navigate to the project root directory:

  cd project_root
