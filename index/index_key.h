#ifndef INDEX_KEY_H_
#define INDEX_KEY_H_

#include "../common/ids.h"

#include <cstdint>
#include <tuple>

using Key = std::uint64_t;

// Equal values are ordered by record location in both leaves and separators.
struct IndexKey {
  Key key;
  RecordID record;

 private:
  auto AsTuple() const {
    return std::tie(key, record.page_id, record.slot);
  }

 public:
  bool operator<(const IndexKey& other) const {
    return AsTuple() < other.AsTuple();
  }

  bool operator==(const IndexKey& other) const {
    return AsTuple() == other.AsTuple();
  }
};

#endif  // INDEX_KEY_H_
