/*
Basic Sha256 implementation
*/

#include <iostream>
#include <string>
#include <cstring>
#include <sstream>
#include <iomanip>

using namespace std;

class SHA256
{

public:
  // constructor; resets internal state for a new hash
  // when I make a new instance of sha-256 this calls reset
  // sets up the internal state registers to sha-256's fixed, standardized initial constants
  // clears the buffer, data length counter and bit counter
  SHA256() { reset(); };

  /*
      feeds raw bytes into the hash algorithm
      - addds incoming bytes to the internal 64-byte bufer
      - when the buffer reaches 64 bytes (512 bits) it calls transform
      - incrments butlen (total num of bits seen so far)
  */
  // feed raw bytes into the hash
  void update(const uint8_t *data, size_t length);

  // convenience overload, feed a string into the hash
  /*
      convenience overload
      -converts c++ string to bytes then calls the raw byte version above

  */
  void update(const string &data);

  // finalize and return the hash as a 64-character hex string
  /*
    - fianlizes the hash:
      - adds padding, including the 0x80 byte and---
      -- enough zeroes to reach 56 bytes mod 64
      - appends the 64-bit message length
      - processes the final padded block(s)
      - converts the 8 internal 32-bit state registers to a--
      - 64 character hex string

  */
  string digest();

  // static helper: hash an entire string in one call

  /*
    - one-shot helper
    - makes it easy to get a hash

    string x = SHA256::hash("hello")
      -- internally creates an object, updates with data--
        --- then runs digest()
  */
  static string hash(const string &data)
  {
    SHA256 sha;
    sha.update(data);
    return sha.digest();
  }

private:
  // 8 internal 32-bit state registers used by sha256;
  // these store the working hash as the algorithm runs

  uint32_t state[8];

  // total number of messsage bits processed so far (used for padding)

  uint64_t bitlen;

  // 64-byte (512 bit) buffer for building message blocks
  // sha-256 processes the message 512 bits at a time

  uint8_t buffer[64];

  // how many bytes of the 64 byte buffer are currently filled

  size_t datalen;

  // Reset to initial SHA 256 constants and clear counters
  /*
      initializes sha-256 internal state registers to standard constants

      resets:
        - bitlen = 0
        - datalen = 0;
        - clears buffer

  */
  void reset();

  // core sha-256 compression function = processes one 512 bit block
  // this performs the 64 rounds of bitwise operations and mixes the state


  /*

    The heart of sha256

      - takes current 64-byte block from buffer
      - breaks it into 64 32-bit words, applying:
        -- butwise rotations, XORs, adds, etc
      - runs through 64 rounds mixing state values with round constants
      - modifies state[] as the running hash

      
  */
  void transform();
};
