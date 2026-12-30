#ifndef BPLUS_INTERNAL_PAGE_H_
#define BPLUS_INTERNAL_PAGE_H_

#include "../storage/page.h"
#include "index_key.h"

/*
┌─────────┬──────────────┬──────────────┬──────────────┐
│ Child A │ 10 │ Child B │ 20 │ Child C │ 30 │ Child D │
└─────────┴──────────────┴──────────────┴──────────────┘
     ▲           ▲              ▲              ▲
     │           │              │              │
  Metadata    Entry 0        Entry 1        Entry 2
*/
struct InternalEntry {
  IndexKey key;  // Separator, including the RecordID tie-breaker.
  PageID child;  // Tree page to the right of the separator.
};

class BPlusInternalPage {
 public:
  explicit BPlusInternalPage(Page& page) : page_(page) {}

  // Interface responsible for accessing / modifying metadata region

  uint16_t GetKeyCount() const;
  void SetKeyCount(uint16_t count);

  PageID GetParentPageID() const;
  void SetParentPageID(PageID page_id);

  PageID GetFirstChildPageID() const;
  void SetFirstChildPageID(PageID page_id);

  // Interface responsible for accessing / modifying entry region

  IndexKey GetEntryKey(uint16_t entry_index) const;
  void SetEntryKey(uint16_t entry_index, const IndexKey& key);

  PageID GetEntryChildPageID(uint16_t entry_index) const;
  void SetEntryChildPageID(uint16_t entry_index, PageID page_id);

  InternalEntry GetEntry(uint16_t entry_index) const;
  void SetEntry(uint16_t entry_index, const InternalEntry& entry);

 private:
  // Internal page metadata offsets

  static constexpr size_t TYPE_OFFSET = 0;
  static constexpr size_t KEY_COUNT_OFFSET = TYPE_OFFSET + sizeof(PageType);
  static constexpr size_t PARENT_PAGE_ID_OFFSET = KEY_COUNT_OFFSET 
                                                + sizeof(uint16_t);
  static constexpr size_t FIRST_CHILD_PAGE_OFFSET = PARENT_PAGE_ID_OFFSET
                                                  + sizeof(PageID);
  // Internal page entry related data

  static constexpr size_t HEADER_SIZE = FIRST_CHILD_PAGE_OFFSET
                                      + sizeof(PageID);

  // Offsets within a serialized entry, excluding any C++ struct padding.
  static constexpr size_t RECORD_PAGE_OFFSET = sizeof(Key);
  static constexpr size_t RECORD_SLOT_OFFSET = RECORD_PAGE_OFFSET + sizeof(PageID);
  static constexpr size_t CHILD_OFFSET = RECORD_SLOT_OFFSET + sizeof(uint16_t);
  static constexpr size_t INTERNAL_ENTRY_SIZE = CHILD_OFFSET + sizeof(PageID);

  static constexpr size_t EntryOffset(uint16_t entry_index) {
    return HEADER_SIZE + entry_index * INTERNAL_ENTRY_SIZE;
  }

  Page& page_;
};

#endif  // BPLUS_INTERNAL_PAGE_H_
