#include "blockChain.h"
#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include "merkleTree.h"
#include "sha256.h"
#include <iomanip>
#include <sstream>

using namespace std;

BlockChain::BlockChain()
{

  // creates genesis block
  chain.push_back(createGenesisBlock());
}

Block BlockChain::createGenesisBlock()
{
  Block genesis;

  genesis.header.index = 0;
  genesis.header.timestamp = time(nullptr);
  genesis.header.prev_block_hash = "0";

  MerkleTree mt({}); // initialize merkletree
  genesis.header.merkle_root_hash = mt.getRoot();

  genesis.header.nonce = 0;
  genesis.header.block_hash = computeBlockHash(genesis.header);

  return genesis;
}

void BlockChain::addBlock(const vector<Activity> &activities)
{
  Block newBlock;

  const Block &prev = chain.back();

  newBlock.header.index = prev.header.index + 1;
  newBlock.header.timestamp = time(nullptr);
  newBlock.header.prev_block_hash = prev.header.block_hash;

  newBlock.activities = activities;

  MerkleTree mt(activities);
  newBlock.header.merkle_root_hash = mt.getRoot();

  newBlock.header.nonce = 0;
  newBlock.header.block_hash = computeBlockHash(newBlock.header);

  chain.push_back(newBlock);
}

const Block &BlockChain::getLastBlock() const
{
  return chain.back();
}

const vector<Block> &BlockChain::getChain() const
{
  return chain;
}

bool BlockChain::isValid() const
{
  if (chain.empty())
  {
    return false;
  }

  const Block &genesis = chain[0];

  if (genesis.header.index != 0)
  {
    return false;
  }

  if (genesis.header.prev_block_hash != "0")
  {
    return false;
  }

  // recompute genesis merkle tree

  MerkleTree mt_gen(genesis.activities);

  if (mt_gen.getRoot() != genesis.header.merkle_root_hash)
  {
    return false;
  }

  // recompute genesis hash
  if (computeBlockHash(genesis.header) != genesis.header.block_hash)
  {
    return false;
  }

  // validate other blocks

  for (size_t i = 1; i < chain.size(); i++)
  {
    const Block &prev = chain[i - 1];
    const Block &curr = chain[i];

    // check block index

    if (curr.header.index != prev.header.index + 1)
    {
      return false;
    }

    if (curr.header.prev_block_hash != prev.header.block_hash)
    {
      return false;
    }

    MerkleTree mt(curr.activities);
    if (mt.getRoot() != curr.header.merkle_root_hash)
    {
      return false;
    }

    string recalculatedHash = computeBlockHash(curr.header);
    if (recalculatedHash != curr.header.block_hash)
    {
      return false;
    }
  }

  return true;
}

string BlockChain::computeBlockHash(const BlockHeader &header) const
{
  string data;

  data += to_string(header.index);
  data += "|";
  data += to_string(header.timestamp);
  data += "|";
  data += header.prev_block_hash;
  data += "|";
  data += header.merkle_root_hash;
  data += "|";
  data += to_string(header.nonce);

  SHA256_CTX ctx;
  BYTE hash[SHA256_BLOCK_SIZE];

  sha256_init(&ctx);
  sha256_update(&ctx, reinterpret_cast<const BYTE *>(data.c_str()), data.size());
  sha256_final(&ctx, hash);

  // Convert raw 32-byte digest → hex string
  stringstream ss;
  ss << hex << setfill('0');
  for (int i = 0; i < SHA256_BLOCK_SIZE; i++)
  {
    ss << setw(2) << static_cast<int>(hash[i]);
  }

  return ss.str();
}
