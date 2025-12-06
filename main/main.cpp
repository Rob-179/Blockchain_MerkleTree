#include "../bc/sha256.h"
#include "../bc/merkleTree.h"
#include "../bc/blockChain.h"
#include <ctime>
#include <iostream>

using namespace std;

void printBlock(const Block &b);
void printMerkleTree(const vector<Activity> &acts);
void printChain(const BlockChain &bc);

int main()
{

  BlockChain bc;

  Activity a1{"post", "alice", "hello world", {"tag1"}, time(nullptr)};
  Activity a2{"image", "bob", "picture.jpg", {"photo"}, time(nullptr)};
  Activity a3{"post", "carol", "nice day", {"tag2"}, time(nullptr)};

  vector<Activity> acts = {a1, a2, a3};

  bc.addBlock(acts);

  const Block &last = bc.getLastBlock();
  printChain(bc);

  cout << "\n=== Merkle Tree (from Activities) ===\n";
  printMerkleTree(acts);

  cout << "\nBlockchain valid? "
       << (bc.isValid() ? "YES" : "NO") << "\n";

  return 0;
}

void printBlock(const Block &b)
{
  cout << "----------------------------------------\n";
  cout << "Block Index:      " << b.header.index << "\n";
  cout << "Timestamp:        " << b.header.timestamp << "\n";
  cout << "Prev Block Hash:  " << b.header.prev_block_hash << "\n";
  cout << "Merkle Root:      " << b.header.merkle_root_hash << "\n";
  cout << "Block Hash:       " << b.header.block_hash << "\n";
  cout << "Activities Count: " << b.activities.size() << "\n";
}

void printMerkleTree(const vector<Activity> &acts)
{
  MerkleTree mt(acts);

  cout << "Merkle Root: " << mt.getRoot() << "\n\n";

  const vector<string> &nodes = mt.getNodeHashes();

  cout << "Merkle Tree Nodes (level order):\n";
  for (size_t i = 0; i < nodes.size(); i++)
  {
    cout << "Node[" << i << "]: " << nodes[i] << "\n";
  }

  cout << "\nLeaf Hashes (activity hashes):\n";
  for (const Activity &a : acts)
  {
    MerkleTree temp({a});
    cout << "- " << temp.getRoot()
         << "   (hash of serialized activity)\n";
  }
}

void printChain(const BlockChain &bc)
{
  cout << "\n=== Full Blockchain ===\n";
  const vector<Block> &chain = bc.getChain();

  for (const Block &b : chain)
  {
    printBlock(b);
    cout << "\n";
  }
}
