#ifndef RECORD_LAYOUT_H_
#define RECORD_LAYOUT_H_

#include "column.h"

#include <cstdint>
#include <vector>

/**
 * Maps logical column indexes to byte positions in a serialized record.
 * All offsets are relative to the first byte of the record. The layout is
 * shared by every row with this schema. Each row stores its own string ends.
 *
 *   0                  var_metadata_offsets_     var_data_offsets_
 *   |                  |                         |
 *   v                  v                         v
 *   +------------------+-------------------------+-------------------+
 *   | Fixed-size values| uint16_t string ends    | String bytes      |
 *   +------------------+-------------------------+-------------------+
 *
 * Each region preserves the schema order of the columns it contains.
 * Use the same logical index i for the schema's Column and GetColumnOffset(i).
 * The column type tells the reader how to interpret the returned position p.
 *
 *   Fixed-size column
 *     Read TypeToSize(type) bytes starting at p.
 *
 *   STRING column
 *     Read the exclusive end from the two bytes at p. For the first string
 *     (p == var_metadata_offsets_), the start is var_data_offsets_. Otherwise
 *     read the preceding end at p - sizeof(uint16_t). This is the previous
 *     string's entry, even if a fixed-size column separates them in the schema.
 *     The value occupies [start, end). Equal boundaries mean an empty string.
 *
 * Example for (id UINT64, name STRING, age INT32, city STRING)
 *
 *   Logical column offsets = {0, 12, 8, 14}
 *
 *   Byte    0       8       12          14          16       21       27
 *           | id    | age   | name end  | city end  | name   | city   |
 *           | 1     | 25    | 21        | 27        | Alice  | London |
 *
 *   For city, p is 14. The ends stored at 12 and 14 give the range [21, 27).
 *
 * Readers must check that the directory fits in the record and that
 * var_data_offsets_ <= start <= end <= record size before using a range.
 * The current format reserves no space for a NULL bitmap.
 */

class RecordLayout {
 public:
  explicit RecordLayout(const std::vector<Column>& columns);

  // Position of the fixed-size value or the string's uint16_t end entry.
  uint16_t GetColumnOffset(size_t column_index) const;

  // First byte of string data, or the record size if there are no strings.
  uint16_t GetVariableDataOffset() const;

  // First byte of metadata region consisting of 2-byte end offsets per field
  uint16_t GetVariableMetadataOffset() const;

 private:
  // One position per column, indexed in logical schema order.
  std::vector<uint16_t> column_offsets_;

  uint16_t var_metadata_offsets_;  // Start of the string end directory.
  uint16_t var_data_offsets_;      // Start of the string bytes.
};

#endif  // RECORD_LAYOUT_H_
