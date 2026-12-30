<div align="center">

# TraceDB

**A transactional database engine, built from scratch so you can see inside it.**

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![Stage 1 of 2](https://img.shields.io/badge/stage_1_of_2-in_progress-bc4c00?style=flat-square)

[Architecture](#architecture) · [Page formats](#page-formats) · [Roadmap](#roadmap) · [Building](#building)

</div>

Databases hide most of their work: a single insert can split tree nodes, evict cached pages, and move records around on disk. TraceDB aims to make each of those steps visible.

| | Stage | What it is |
|:-:|---|---|
| **1** | **Database engine** (in progress) | Page storage, buffer pool, records, B+ tree index, and transactions, written in C++ |
| **2** | **Visual debugger** (planned) | An app for running operations and stepping through what each one changed inside the database |

> [!NOTE]
> Stage 1 is at an early point. The storage and page layers are written, but they aren't connected into a database you can run yet.

## Architecture

Everything in the database lives in 4 KB pages, and **every page has a place on disk**. To use a page, the engine first needs a copy of it in memory, in the buffer pool. The buffer pool only has room for some of the pages, so it has to choose which ones to keep.

The steps below follow a lookup of key 42 in a tiny example database. Its buffer pool has room for only 4 pages, to keep the pictures small; the real size is set when the pool is created. In each picture, the left side shows what the pages contain and the right side shows where they are. Click a step to open it.

| In the pictures | Meaning |
|---|---|
| **Pins** | How many operations are using the page right now. A pinned page can't be evicted (removed from memory). |
| **Dirty** | The page was changed in memory and the change isn't on disk yet. |
| **LRU list** | Pages with 0 pins, least recently used first. When memory is full, the first one is evicted. |
| **Free pages** | Deleted pages. Their space is reused before the file grows. |

<details open>
<summary><b>Step 1.</b> Search the index for key 42</summary>
<br>

<img src="docs/lookup-1.svg" alt="The search goes from page 5 to page 8, both already in memory" width="100%">

The index is a B+ tree, and each of its nodes is a page. 42 is between 40 and 80, so the search follows the middle pointer from page 5 to page 8. Copies of both are already in memory, so nothing is read from disk. Using them moves them to the end of the LRU list, with page 8 last because it was used most recently.

</details>

<details>
<summary><b>Step 2.</b> Get the record's address</summary>
<br>

<img src="docs/lookup-2.svg" alt="The entry for key 42 points to page 3, slot 1. Page 3 is only on disk, and memory is full" width="100%">

The index doesn't hold the record itself, only its address: a `RecordID` made of a page ID and a slot number. This one points to page 3, which has no copy in memory. The example's buffer pool is full, so one page has to go: page 4, the first in the LRU list.

</details>

<details>
<summary><b>Step 3.</b> Copy page 3 from disk into memory</summary>
<br>

<img src="docs/lookup-3.svg" alt="Page 4 is saved to disk, then page 3 is copied into its place in memory" width="100%">

Page 4 is dirty, so it is saved to disk before its place is reused. A clean page would simply be replaced. Page 3 is then copied in and pinned, which keeps it off the LRU list.

</details>

<details>
<summary><b>Step 4.</b> Read the record</summary>
<br>

<img src="docs/lookup-4.svg" alt="Slot 1 of page 3 points to the bytes of record 1" width="100%">

With page 3 in memory, slot 1 gives the position and length of the record's bytes. When the lookup is done, page 3 is unpinned and joins the end of the LRU list. It stays in memory, so the next lookup that needs it can skip the disk.

</details>

This is how the finished engine will work. The page formats, buffer pool, and disk access exist today, but the index search doesn't yet.

### Components

| Component | Responsibility |
|---|---|
| [`BPlusInternalPage`](index/bplus_internal_page.h), [`BPlusLeafPage`](index/bplus_leaf_page.h) | Read and write B+ tree nodes stored in pages. Leaves link to both neighbors for range scans. |
| [`RecordPage`](record/record_page.h) | Inserts, updates, and deletes variable-length records, and closes the gaps they leave. |
| [`RecordManager`](record/record_manager.h) | Remembers how much room each record page has left, to find a page for a new record. |
| [`BufferPool`](storage/buffer_pool.h) | Maps pages to memory frames, counts pins, and writes dirty pages back before reusing their frames. |
| [`LRUReplacer`](storage/lru_replacer.h) | Chooses which unpinned frame to evict: the least recently used one. |
| [`DiskManager`](storage/disk_manager.h) | Reads and writes pages in the database file, and reuses the IDs of deleted pages. |

### Design choices

- **Stable record addresses.** Deleting or resizing a record moves its neighbors' bytes, but only their slots are updated. A `RecordID` stored in the index stays valid.
- **Duplicate keys without special cases.** The index orders entries by `(key, RecordID)`, so every entry is unique even when many records share a key.
- **Pages are plain bytes.** Classes such as `RecordPage` are thin views over a raw 4 KB page. What's in memory is exactly what's on disk.

## Page formats

Every page is 4096 bytes, and its first byte is the page type. Sizes below are in bytes.

<details>
<summary><b>Record page</b>: 7-byte header, 4 bytes per slot</summary>

| Header field | Size |
|---|--:|
| Page type | 1 |
| Slot count, including free slots | 2 |
| Live record count | 2 |
| End of free space | 2 |

Each slot holds a data offset (2) and a data length (2). A length of 0 marks a free slot. Slots grow from the front of the page and record data grows from the back.

</details>

<details>
<summary><b>B+ tree leaf page</b>: 15-byte header, room for 291 entries</summary>

| Header field | Size |
|---|--:|
| Page type | 1 |
| Entry count | 2 |
| Parent page ID | 4 |
| Next leaf page ID | 4 |
| Previous leaf page ID | 4 |

Each 14-byte entry holds a key (8) and a `RecordID`: page ID (4) and slot (2).

</details>

<details>
<summary><b>B+ tree internal page</b>: 11-byte header, room for 226 keys and 227 children</summary>

| Header field | Size |
|---|--:|
| Page type | 1 |
| Key count | 2 |
| Parent page ID | 4 |
| First child page ID | 4 |

Each 18-byte entry holds a key (8), a `RecordID` that orders equal keys (6), and the page ID of the child to its right (4).

</details>

## Roadmap

**Stage 1: database engine**

- [x] Page layout and disk manager
- [x] Buffer pool with LRU eviction
- [x] Slotted record pages and free-space tracking
- [x] B+ tree leaf and internal page formats
- [ ] B+ tree search, insert, and delete, with splits and merges
- [ ] Metadata page, so allocator and free-space state survive a restart
- [ ] Database class that connects the layers
- [ ] Transactions and crash recovery
- [ ] Build setup and tests

**Stage 2: visual debugger**

- [ ] UI for working with the database
- [ ] Step-by-step view of what each action changed
- [ ] Live views of the index, pages, and buffer pool

## Building

There is nothing to run yet, but you can check that the sources compile. From the project root, with a C++17 compiler:

```bash
g++ -std=c++17 -Wall -Wextra -fsyntax-only */*.cc
```
