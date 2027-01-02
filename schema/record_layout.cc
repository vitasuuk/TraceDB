#include "record_layout.h"

#include <stdexcept>

RecordLayout::RecordLayout(const std::vector<Column>& columns)
    : column_offsets_(columns.size()) {

  size_t offset = 0;

  // Lambda method to validate no overflow occurs
  auto ReserveBytes = [&offset](size_t width) {
    if (width > UINT16_MAX - offset) {
      throw std::length_error("Record layout exceeds 16-bit offsets.");
    }

    const auto start = static_cast<uint16_t>(offset);

    offset += width;
    return start;
  };

  // Fixed-length fields
  for (size_t i = 0; i < columns.size(); i++) {
    if (columns[i].type != DataType::STRING) {
      column_offsets_[i] = ReserveBytes(TypeToSize(columns[i].type));
    }
  }

  var_metadata_offsets_ = static_cast<uint16_t>(offset);

  // Variable-length field metadata
  for (size_t i = 0; i < columns.size(); i++) {
    if (columns[i].type == DataType::STRING) {
      column_offsets_[i] = ReserveBytes(sizeof(uint16_t));
    }
  }

  var_data_offsets_ = static_cast<uint16_t>(offset);
}

uint16_t RecordLayout::GetColumnOffset(size_t column_index) const {
  return column_offsets_.at(column_index);
}

uint16_t RecordLayout::GetVariableDataOffset() const {
  return var_data_offsets_;
}

uint16_t RecordLayout::GetVariableMetadataOffset() const {
  return var_metadata_offsets_;
}