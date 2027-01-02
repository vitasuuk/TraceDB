#include "schema.h"

#include <utility>
#include <stdexcept>
#include <unordered_set>


// Performs validation of the schema to ensure it is not empty,
// consists of no duplicate or empty named columns.
Schema::Schema(std::vector<Column> columns)
    : columns_(std::move(columns)), layout_(columns_) {
  if (columns_.empty()) {
    throw std::invalid_argument("Schema must contain at least one column.");
  }

  std::unordered_set<std::string_view> names;

  for (const Column& column : columns_) {
    if (column.name.empty()) {
      throw std::invalid_argument("Column name cannot be empty.");
    }

    if (!names.insert(column.name).second) {
      throw std::invalid_argument("Duplicate column name: " + column.name);
    }
  }

}

size_t Schema::GetColumnCount() const {
  return columns_.size();
}

const Column& Schema::GetColumn(size_t column_index) const {
  return columns_.at(column_index);
}

size_t Schema::GetColumnIndex(std::string_view name) const {
  for (size_t i = 0; i < columns_.size(); i++) {
    if (columns_[i].name == name) {
      return i;
    }
  }

  return INVALID_COLUMN_INDEX;
}

const RecordLayout& Schema::GetLayout() const {
  return layout_;
}
