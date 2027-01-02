#ifndef COLUMN_H_
#define COLUMN_H_

#include <cstddef>
#include <cstdint>
#include <string>

enum class DataType : uint8_t {
  UINT64,
  INT32,
  DOUBLE,
  BOOLEAN,
  STRING
};

constexpr uint16_t UINT64_S = sizeof(uint64_t);
constexpr uint16_t INT32_S = sizeof(int32_t);
constexpr uint16_t DOUBLE_S = sizeof(double);
constexpr uint16_t BOOLEAN_S = sizeof(bool);

constexpr size_t INVALID_COLUMN_INDEX = SIZE_MAX;

constexpr uint16_t TypeToSize(DataType type) {
  switch (type) {
    case DataType::UINT64:  return UINT64_S;
    case DataType::INT32:   return INT32_S;
    case DataType::DOUBLE:  return DOUBLE_S;
    case DataType::BOOLEAN: return BOOLEAN_S;
    case DataType::STRING:  return 0;
  }

  return 0;
}

struct Column {
  std::string name;
  DataType type;
  bool nullable = false;
};

#endif  // COLUMN_H_
