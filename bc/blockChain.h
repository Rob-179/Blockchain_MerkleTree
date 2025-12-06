
#define BLOCKCHAIN_H__

#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <string>
#include "merkleTree.h"

using namespace std;
/*

General structure of a block is a linked list

Starting with one block that can hold multiple acitivites

*/


// represents a single user action stored in the blockchain
struct Activity
{

  string activityType;
  string user;
  string content;
  vector<string> tags;
  time_t timestamp;

  // double payment
  // time_t timestamp;
};

// stores metadata needed to uniquely identify a block
struct BlockHeader
{
  unsigned int index;
  time_t timestamp;

  string prev_block_hash;  // hash of prev block header
  string merkle_root_hash; // root of merkle tree of today's activity

  string block_hash;  // hash of this block header (not of activites)
  unsigned int nonce; // option/ proof of work
};


// the unit stored inside the blockchain vector

struct Block
{
  BlockHeader header;
  vector<Activity> activities;
};

class BlockChain
{
public:
  //initializes a new blockchain by automatically creating the genesis block
  BlockChain();

  // creates a new block using the prev block's hash, provided list of activities,
  // new merkle tree to computer merkle root hash
  // new block header hash, then appends the block to the chain
  // this is where new data is added to the block
  void addBlock(const vector<Activity> &activities);

  // returns a reference to the most recently added block
  const Block &getLastBlock() const;

  //returns entire blockchaina as a vector of blocks

  const vector<Block> &getChain() const;


  // verifies the blockchain by checking the following:
  // genesis block is correct
  // every block's index is incremented correctly
  // prev_block_hash matches the hash of the prev block
  // every merkle root recomputes correctly
  // every block has recomputes correctly

  // as a whole this ensures integrity against tampering
  bool isValid() const;

  // serializes the block header fields intoa  single string
  // returns the hash as a hex string
  // defines identity of each block
  string computeBlockHash(const BlockHeader &header) const;

private:

  vector<Block> chain;
  // builds first block in the chain
  // index = 0, includes timestamp, "0" as prev hash,
  // merkle root is computed from an empty activity list
  // computes its own block hash
  Block createGenesisBlock();
};
