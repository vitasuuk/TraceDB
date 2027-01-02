#ifndef SCHEMA_H_
#define SCHEMA_H_

#include "column.h"
#include "record_layout.h"

#include <string_view>
#include <vector>

class Schema {
 public:
  explicit Schema(std::vector<Column> columns);

  size_t GetColumnCount() const;

  const Column& GetColumn(size_t column_index) const;

  size_t GetColumnIndex(std::string_view name) const;

  const RecordLayout& GetLayout() const;
 
 private:
  std::vector<Column> columns_;
  RecordLayout layout_;
};

#endif // SCHEMA_H_
