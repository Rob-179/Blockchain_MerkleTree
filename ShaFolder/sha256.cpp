#include "mySha.h"

SHA256::SHA256()
{
  reset();
}

SHA256::~SHA256()
{
  // TODO
}

void SHA256::update(const uint8_t *data, size_t length)
{

  for (size_t i = 0; i < length; ++i)
  {
    buffer[datalen] = data[i];
    datalen = datalen + 1;

    if (datalen == 64)
    {
      transform();
    }
  }
}

void SHA256::update(const string &data)
{
  update(reinterpret_cast<const uint8_t *>(data.c_str()), data.size());
}
string SHA256::digest()
{
  // todo
}

string SHA256::hash(const string &data)
{
  // todo
}

// private members:

void SHA256::reset()
{
  // todo
}

void SHA256::transform()
{
  // to do
}
