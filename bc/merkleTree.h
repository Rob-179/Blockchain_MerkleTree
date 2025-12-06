#pragma once
#ifndef MERKLETREE_H__
#define MERKLETREE_H__

#include <string>
#include <vector>
#include <cstdint>

using namespace std;

struct Activity;

class MerkleTree
{
public:
  // Builds a merkle tree from a list of Acitivity objects
  // computes all leaf hashes, builds internal tree, stores merkle root
  MerkleTree(const vector<Activity> &activities);

  // returns final merkle root hash for tree
  string getRoot() const;

  // returns a vector containing each node in the merkle tree, level-order
  // index 0 = root, leaves appear at end
  const vector<string> &getNodeHashes() const;

private:
  vector<string> nodes;

  string merkle_root;

  // converts activity into a single string by concatening the activity type,
  // user, content, tags, timestamp so it can be hashed
  string serializeActivity(const Activity &a) const;

  // runs sha256 on the provided string and returns the result as a hex string
  // used for hashing both elaves and internal nodes
  string sha256_string(const string &data) const;

  // converts a raw 32-byte sha256 hash into a human readable hexadecimal string
  string toHex(const uint8_t hash[32]) const;

  // hashes all activities into leaf nodes
  // duplicates last leaf if there's an odd number
  // repeatedly hashes pairs of nodes upwards
  // stores all nodes in nodes using heap indexing
  // returns the final merkle root
  string buildMerkleRoot(const vector<Activity> &acts);
};

#endif
