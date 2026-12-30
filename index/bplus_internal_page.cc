#include "bplus_internal_page.h"

#include <cstring>

// [METADATA region functionality]

uint16_t BPlusInternalPage::GetKeyCount() const {
  uint16_t key_count;

  std::memcpy(&key_count, page_.GetData() + KEY_COUNT_OFFSET, sizeof(uint16_t));
  return key_count;
}

void BPlusInternalPage::SetKeyCount(uint16_t key) {
  std::memcpy(page_.GetData() + KEY_COUNT_OFFSET, &key, sizeof(uint16_t));
}

PageID BPlusInternalPage::GetParentPageID() const {
  PageID parent_page;

  std::memcpy(&parent_page, page_.GetData() + PARENT_PAGE_ID_OFFSET,
      sizeof(PageID));
  return parent_page;
}

void BPlusInternalPage::SetParentPageID(PageID parent) {
  std::memcpy(page_.GetData() + PARENT_PAGE_ID_OFFSET, &parent, sizeof(PageID));
}

PageID BPlusInternalPage::GetFirstChildPageID() const {
  PageID first_child;
  
  std::memcpy(&first_child, page_.GetData() + FIRST_CHILD_PAGE_OFFSET,
      sizeof(PageID));
  return first_child;
}

void BPlusInternalPage::SetFirstChildPageID(PageID page_id) {
  std::memcpy(page_.GetData() + FIRST_CHILD_PAGE_OFFSET, &page_id, sizeof(PageID));
}

// [ENTRY region functionality]

IndexKey BPlusInternalPage::GetEntryKey(uint16_t entry_index) const {
  IndexKey key;
  const auto* entry = page_.GetData() + EntryOffset(entry_index);

  std::memcpy(&key.key, entry, sizeof(Key));
  std::memcpy(&key.record.page_id, entry + RECORD_PAGE_OFFSET, sizeof(PageID));
  std::memcpy(&key.record.slot, entry + RECORD_SLOT_OFFSET, sizeof(uint16_t));
  return key;
}

void BPlusInternalPage::SetEntryKey(uint16_t entry_index, const IndexKey& key) {
  auto* entry = page_.GetData() + EntryOffset(entry_index);

  std::memcpy(entry, &key.key, sizeof(Key));
  std::memcpy(entry + RECORD_PAGE_OFFSET, &key.record.page_id, sizeof(PageID));
  std::memcpy(entry + RECORD_SLOT_OFFSET, &key.record.slot, sizeof(uint16_t));
}

PageID BPlusInternalPage::GetEntryChildPageID(uint16_t entry_index) const {
  PageID child;
  const auto* entry = page_.GetData() + EntryOffset(entry_index);
  std::memcpy(&child, entry + CHILD_OFFSET, sizeof(PageID));
  return child;
}

void BPlusInternalPage::SetEntryChildPageID(uint16_t entry_index,
                                            PageID page_id) {
  auto* entry = page_.GetData() + EntryOffset(entry_index);
  std::memcpy(entry + CHILD_OFFSET, &page_id, sizeof(PageID));
}

InternalEntry BPlusInternalPage::GetEntry(uint16_t entry_index) const {
  InternalEntry entry;

  entry.key = GetEntryKey(entry_index);
  entry.child = GetEntryChildPageID(entry_index);
  return entry;
}

void BPlusInternalPage::SetEntry(uint16_t entry_index,
                                 const InternalEntry& entry) {
  SetEntryKey(entry_index, entry.key);
  SetEntryChildPageID(entry_index, entry.child);
}
