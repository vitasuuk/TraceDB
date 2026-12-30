#ifndef COMMON_IDS_H_
#define COMMON_IDS_H_

#include <cstdint>
#include <limits>

// A page in the database file.
using PageID = std::uint32_t;
inline constexpr PageID INVALID_PAGE_ID = std::numeric_limits<PageID>::max();

// An in-memory frame in the buffer pool.
using FrameID = std::uint16_t;
inline constexpr FrameID INVALID_FRAME_ID = std::numeric_limits<FrameID>::max();

// The slot holding a record on a record page.
struct RecordID {
  PageID page_id;
  std::uint16_t slot;
};

#endif  // COMMON_IDS_H_
