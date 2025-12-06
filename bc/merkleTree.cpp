#include "merkleTree.h"
#include "blockChain.h"
#include "sha256.h"

#include <sstream>
#include <iomanip>
#include <cstring>

using namespace std;

MerkleTree::MerkleTree(const vector<Activity> &activities)
{
  merkle_root = buildMerkleRoot(activities);
}

string MerkleTree::getRoot() const
{
  return merkle_root;
}

const vector<string> &MerkleTree::getNodeHashes() const
{
  return nodes;
}

string MerkleTree::serializeActivity(const Activity &a) const
{
  string s;
  s.reserve(200);

  s += a.activityType + "|";
  s += a.user + "|";
  s += a.content + "|";

  for (const auto &t : a.tags)
  {
    s += t + ",";
  }

  s += "|";
  s += to_string(a.timestamp);

  return s;
}

string MerkleTree::sha256_string(const string &data) const
{
  SHA256_CTX ctx;
  BYTE hash[SHA256_BLOCK_SIZE];

  sha256_init(&ctx);
  sha256_update(&ctx,
                reinterpret_cast<const BYTE *>(data.data()),
                data.size());
  sha256_final(&ctx, hash);

  return toHex(reinterpret_cast<const uint8_t *>(hash));
}

string MerkleTree::toHex(const uint8_t hash[32]) const
{
  stringstream ss;
  ss << hex << setfill('0');

  for (int i = 0; i < 32; i++)
    ss << setw(2) << static_cast<int>(hash[i]);

  return ss.str();
}

string MerkleTree::buildMerkleRoot(const vector<Activity> &acts)
{
  vector<string> leaves;

  for (const auto &a : acts)
    leaves.push_back(sha256_string(serializeActivity(a)));

  if (leaves.empty())
  {
    string h = sha256_string("");
    nodes = {h};
    return h;
  }

  if (leaves.size() % 2 == 1 && leaves.size() > 1)
    leaves.push_back(leaves.back());

  vector<vector<string>> levels;
  levels.push_back(leaves);

  vector<string> current = leaves;

  while (current.size() > 1)
  {
    vector<string> parent;
    parent.reserve((current.size() + 1) / 2);

    for (size_t i = 0; i < current.size(); i += 2)
    {
      const string &left = current[i];
      const string &right = (i + 1 < current.size())
                                ? current[i + 1]
                                : current[i];

      string combined = left + right;
      parent.push_back(sha256_string(combined));
    }

    if (parent.size() % 2 == 1 && parent.size() > 1)
      parent.push_back(parent.back());

    levels.push_back(parent);
    current = parent;
  }

  int totalSize = 0;
  for (const auto &lvl : levels)
    totalSize += lvl.size();

  nodes.clear();
  nodes.resize(totalSize);

  int idx = 0;
  for (int i = static_cast<int>(levels.size()) - 1; i >= 0; --i)
    for (const auto &h : levels[i])
      nodes[idx++] = h;

  return current[0];
}
