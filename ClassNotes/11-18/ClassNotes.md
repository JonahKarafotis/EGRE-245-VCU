# Class Notes — November 18

## Hashing and Hash Tables

**Course:** EGRE 246 · **Instructor:** Dr. Weijun Xiao  
**Source:** [Hashing and Hash Table slides](../../../Canvas/EGRE246Hash.pdf), PDF pages 1–17.

These notes follow the slides. Sections labeled **Added explanation** expand the lecture with worked traces, performance details, or safer C implementation choices. Page references below refer to PDF pages.

### Contents

- [1. What hashing does](#1-what-hashing-does-pages-24)
- [2. Keys, hash functions, and tables](#2-keys-hash-functions-and-tables-pages-56)
- [3. Why use a hash table?](#3-why-use-a-hash-table-pages-78)
- [4. Computing a hash index](#4-computing-a-hash-index-pages-910)
- [5. Collisions](#5-collisions-pages-1112)
- [6. Collision resolution](#6-collision-resolution-page-13)
- [7. Separate chaining](#7-separate-chaining-pages-1415)
- [8. C representation and initialization](#8-c-representation-and-initialization-pages-1617)
- [9. Operation traces and performance](#9-operation-traces-and-performance-added-explanation)
- [10. Review and practice](#10-review-and-practice)

## 1. What hashing does (pages 2–4)

**Hashing** applies a deterministic function to a key or other input to produce a hash value. **Deterministic** means the same input, using the same function and configuration, produces the same output.

```text
Input / key                 Hash function                 Hash value
"ab"                 ──────>    h(key)     ──────────────>    3
```

The slides introduce two related uses of hashing. Their requirements differ:

| Use | Purpose | Important property |
| --- | --- | --- |
| Hashing for a hash table | Turn a key into a storage location | Fast calculation and a good distribution among buckets |
| Cryptographic hashing | Produce a fixed-size digest of data | Designed to resist finding an input from a digest or finding collisions |

**A hash value is not guaranteed to be unique.** If the input space is larger than the output space, different inputs must sometimes share an output. Hash tables explicitly handle this through collision resolution.

### Applications from the slides

- **Data retrieval:** use a key to find a record efficiently in a hash table.
- **Data integrity:** compare a newly calculated digest with a trusted expected digest to detect changes.
- **Digital signatures:** a digest is used in signing and verification. The slide's “encrypt with the private key” description is a simplification of signature algorithms.
- **Password verification and security:** hashing appears in security systems. A simple table hash such as `key % 7` is not a secure password storage method.

**Clarification:** hashing is not reversible encryption, and hashing alone does not prevent someone from modifying data or provide access control. The simple hash functions in this lecture are for organizing records.

### SHA-256 example (page 4)

SHA-256 produces **256 bits = 32 bytes**, commonly displayed as **64 hexadecimal characters**. A fixed-size output does not imply a fixed-size input.

**Verified correction to the slide:** the displayed output does not match the slide's input `Hello, World!`. Hashing exactly those characters, with no trailing newline, gives:

```text
Input:   Hello, World!
SHA-256: dffd6021bb2bd5b0af676290809ec3a53191dd81c7f70a4b28688a362182986f
```

Spaces, punctuation, capitalization, and newline characters are part of the input. Changing them changes the input being hashed.

## 2. Keys, hash functions, and tables (pages 5–6)

| Term | Meaning | Example |
| --- | --- | --- |
| **Key** | Information used to identify and locate an item | Student ID, name, integer, string |
| **Value** | Data associated with a key | A student's record |
| **Hash function** | Maps a key to a hash value/index | `h(key) = key % m` |
| **Hash table** | Array-based structure organizing items by hash index | An array of bucket pointers |
| **Bucket** | Location associated with one hash index | `bucket[2]` |
| **Collision** | Different keys map to the same bucket | `12 % 5 == 22 % 5` |

For a table with **m buckets**, valid indices are **0 through m − 1**. A hash table implementation must reduce its hash result to that range.

```text
Key                 Calculate index               Table / buckets
                                                    0 → ...
12 ───────────────> h(12) = 12 % 5 = 2 ────────────> 2 → record for 12
                                                    3 → ...
                                                    4 → ...
```

**Key idea:** a table position is not the same thing as the key. Store enough information to compare the actual key when looking through a bucket. Different keys can share that position.

The slide's integer implementation stores only an integer `data` field. It behaves like a set of integers unless extended with a separate associated value.

## 3. Why use a hash table? (pages 7–8)

Data management requires **storing, accessing, and processing** items. Important operations are insertion, search/retrieval, deletion, and update.

| Structure / search method | Search time | Conditions / tradeoffs |
| --- | --- | --- |
| Unsorted array, sequential search | O(n) | May examine every item |
| Sorted array, binary search | O(log n) | Requires sorted data; maintaining order can make insertion/deletion O(n) |
| Balanced binary search tree | O(log n) | Maintains key order |
| Hash table | Expected O(1) under suitable assumptions | Requires a good hash distribution and controlled bucket occupancy; worst case O(n) |

**Added explanation:** the goal is to calculate where to look instead of scanning all records or following a comparison path through a tree.

Advantages highlighted by the slides include efficient key-value access and fast insertion, search, and deletion. Keep these qualifications in mind:

- **Constant time is an expected result, not a guarantee.** A long collision chain takes longer to search.
- **Memory is a tradeoff.** Empty buckets and linked-list pointers take space; hashing does not automatically use less memory than another structure.
- **Growing data may require resizing.** Keeping the bucket count fixed while adding many records eventually increases chain lengths.
- **Hash tables do not maintain sorted order.** A BST remains useful for ordered traversal and range queries.
- **A normal hash table is not automatically a security feature.** Its hash function may prioritize speed over cryptographic properties.

## 4. Computing a hash index (pages 9–10)

### Integer keys: modulo (page 9)

The slide uses:

```text
Keys: 11, 12, 13, 14, 15
h(x) = x % 10

11 % 10 = 1     12 % 10 = 2     13 % 10 = 3
14 % 10 = 4     15 % 10 = 5

Index:  0    1    2    3    4    5    6    7    8    9
Data:  [ ] [11] [12] [13] [14] [15] [ ]  [ ]  [ ]  [ ]
```

`%` is the remainder operator in C. For nonnegative keys, `key % m` yields an index from `0` to `m - 1`, provided `m > 0`.

**Diagram clarification:** page 9 draws only indices 0–5. A complete table for `% 10` needs indices 0–9, even though only buckets 1–5 contain the example keys.

### String keys: sum the letter values (page 10)

The slide's teaching example assigns **a = 1, b = 2, …, z = 26**. These are assigned letter positions, not ASCII character codes.

For a table of size 7:

```text
h(string) = sum of assigned letter values % 7
```

| Key | Sum | Remainder | Bucket |
| --- | --- | --- | --- |
| `ab` | 1 + 2 = 3 | 3 % 7 = 3 | 3 |
| `cd` | 3 + 4 = 7 | 7 % 7 = 0 | 0 |
| `efg` | 5 + 6 + 7 = 18 | 18 % 7 = 4 | 4 |

```text
Index:    0     1     2     3     4     5     6
        +-----+-----+-----+-----+-----+-----+-----+
Key:    | cd  |     |     | ab  | efg |     |     |
        +-----+-----+-----+-----+-----+-----+-----+
```

**Search uses the same function as insertion.** To search for `efg`, calculate `18 % 7 = 4`, inspect bucket 4, and compare the stored key with `efg`.

## 5. Collisions (pages 11–12)

A **collision** occurs when two different keys have the same hash index:

```text
key1 ≠ key2, but h(key1) = h(key2)
```

The string-sum function ignores character order:

| Pair | Calculation | Result |
| --- | --- | --- |
| `ab`, `ba` | (1 + 2) % 7, (2 + 1) % 7 | Both map to 3 |
| `cd`, `be` | (3 + 4) % 7, (2 + 5) % 7 | Both map to 0 |

```text
"ab" ──> sum 3 ──> index 3 ──┐
                             ├── COLLISION: one bucket, two distinct keys
"ba" ──> sum 3 ──> index 3 ──┘
```

**Added example:** even different sums can collide after modulo. `a` has sum 1 and `h` has sum 8; both map to bucket 1 in a size-7 table.

### Why collisions matter

- **Insertion:** cannot simply overwrite the existing record; it belongs to a different key.
- **Search:** reaching the correct bucket does not prove a match. Compare actual keys.
- **Deletion:** remove only the matching key, preserving the other records in the bucket.
- **Update:** find the matching key before modifying its associated value.

A collision is normal and does not mean the table is broken. A good hash function spreads typical keys across buckets to reduce collisions; collision resolution preserves correctness when they occur.

**Collision vs. duplicate:** `12` and `22` colliding is different from inserting `12` twice. A set may reject a duplicate; a map may update the existing key's value. The implementation must choose its policy.

## 6. Collision resolution (page 13)

The slide's diagram divides collision handling into two families:

```text
Collision resolution
├── Separate chaining (OPEN HASHING)
│   └── Each bucket points to a collection, here a linked list
└── Open addressing (CLOSED HASHING)
    ├── Linear probing
    ├── Quadratic probing
    └── Double hashing
```

| Method | Where colliding records go |
| --- | --- |
| **Separate chaining** | Into the linked list for that bucket |
| **Open addressing** | Into other slots within the table, following a probe sequence |

**Terminology trap:** in these slides, **open hashing = separate chaining**, while **open addressing = closed hashing**. Do not confuse the two uses of “open.”

**Added overview:** linear probing checks successive slots; quadratic probing uses offsets based on squared probe counts; double hashing uses a second hash to determine the step. The deck names these methods but focuses its implementation on chaining.

## 7. Separate chaining (pages 14–15)

Each array entry stores the **head pointer of a linked list**. All records hashing to that index belong to that list. An empty bucket contains `NULL`.

```text
Array of head pointers          Separately allocated nodes
+-------+----------------+
| index | bucket[index]  |
+-------+----------------+
|   0   |  ───────────────────> [15 | next] ──> [25 | NULL]
|   1   |  NULL          |
|   2   |  ───────────────────> [12 | next] ──> [22 | NULL]
|   3   |  NULL          |
|   4   |  NULL          |
+-------+----------------+
```

This is the final state of **page 15**, using **h(key) = key % 5**.

### Follow the slide's insertions

| Step | Insert | Index | Bucket after insertion |
| --- | --- | --- | --- |
| 1 | Nothing yet | — | All five head pointers are `NULL` |
| 2 | 12 | 12 % 5 = 2 | `2 → 12 → NULL` |
| 3 | 22 | 22 % 5 = 2 | `2 → 12 → 22 → NULL` |
| 4 | 15 | 15 % 5 = 0 | `0 → 15 → NULL` |
| 5 | 25 | 25 % 5 = 0 | `0 → 15 → 25 → NULL` |

The slide appends new nodes to the chain. Head insertion is also valid, but would reverse the order within each bucket for the same sequence of insertions.

### How records can be ordered within a chain

The slides list order of insertion, key order, and frequency of access. The choice affects the work required to maintain a chain and which records are found sooner.

**Important:** the bucket array is not a sorted collection of keys. Even sorting each individual chain does not make a traversal of the whole table globally sorted.

### Chaining tradeoffs

- Multiple records can share a bucket without overwriting each other.
- The table can contain more records than buckets because nodes live outside the array.
- Each node requires extra pointer storage and dynamic allocation.
- A badly distributed hash can create a long chain and slow down operations.

## 8. C representation and initialization (pages 16–17)

### Node and table structures

The following corrects the slide's capitalization and naming inconsistencies: use lowercase `typedef`, one size name (`TAB_SIZE`), and one field name (`bucket`).

```c
#include <stddef.h>  // NULL
#include <stdlib.h>  // malloc, free

#define TAB_SIZE 5   // Positive number of buckets; matches page 15's example.

typedef struct node {
    int data;          // In this example, the integer itself is the key.
    struct node *next; // Address of the next colliding record, or NULL.
} Node;

typedef struct HashTable {
    Node *bucket[TAB_SIZE]; // Array of Node pointers, not an array of Nodes.
} HashTable;
```

- `Node` is an alias for `struct node`.
- `next` makes it possible to link nodes into a chain.
- `bucket[i]` is a `Node *`: it points to the first node in bucket `i`.
- `HashTable *table` points to the structure containing all the bucket pointers.
- `table->bucket[i]->data` accesses the first node's integer, **only if both pointers are valid**.

### Hash function

The slide uses `return key % TAB_SIZE;`. That works for nonnegative integer keys. **Added robustness:** C can produce a negative remainder for a negative key, so normalize it before indexing an array:

```c
int hashFunction(int key) {
    int index = key % TAB_SIZE;
    return (index < 0) ? index + TAB_SIZE : index;
}
```

For example, with size 5, `-1 % 5` is `-1`; normalization changes the result to bucket 4. Use this same function for every operation.

### Create a node

```c
Node *createNode(int data) {
    Node *newNode = malloc(sizeof *newNode);
    if (newNode == NULL) {
        return NULL; // Added allocation check: do not dereference NULL.
    }
    newNode->data = data;
    newNode->next = NULL; // New node initially has no successor.
    return newNode;
}
```

`malloc` reserves storage but does not initialize the fields. `sizeof *newNode` requests the size of a whole node, not the size of a pointer. In C, a cast of `malloc`'s return value is unnecessary.

### Create and initialize the hash table

```c
HashTable *createHashTable(void) {
    HashTable *table = malloc(sizeof *table);
    if (table == NULL) {
        return NULL;
    }
    for (int i = 0; i < TAB_SIZE; ++i) {
        table->bucket[i] = NULL; // Every chain starts empty.
    }
    return table;
}
```

**Slide correction:** page 17 switches to `TABLE_SIZE` and `buckets`, while page 16 declares `TAB_SIZE` and `bucket`. Mixing these names would fail to compile. The versions above consistently use the page 16 names.

**Allocation picture:**

```text
HashTable *table
       │
       ▼
+--------------------------+
| bucket[0] = NULL         |
| bucket[1] = NULL         |  ← allocated by createHashTable
| bucket[2] = pointer ───────────> [12 | NULL]
| bucket[3] = NULL         |       ↑ allocated by createNode
| bucket[4] = NULL         |
+--------------------------+
```

Creating a node alone does not insert it. Insertion must connect its address into the appropriate bucket chain.

## 9. Operation traces and performance (Added explanation)

The deck ends with creation/initialization functions. This section explains how the resulting structure supports the remaining operations.

### Search example: find 22

Using page 15's final table:

```text
1. h(22) = 22 % 5 = 2
2. Start at bucket[2]
3. Compare 12 with 22 → not equal → follow next
4. Compare 22 with 22 → equal → found

bucket[2] → [12 | next] → [22 | NULL]
               skip          match
```

To search for 32, visit the same chain, compare against both nodes, and reach `NULL`. **A matching bucket is not a matching key.**

### Insert example: add 32 at the head

After checking the duplicate policy and successfully allocating a new node:

```c
int index = hashFunction(32);
Node *node = createNode(32);
if (node != NULL) {
    node->next = table->bucket[index]; // Point to the previous chain first.
    table->bucket[index] = node;       // Then make the new node the head.
}
```

This snippet assumes `table` is valid and 32 is not already present if duplicates are disallowed.

```text
Before: bucket[2] ──> 12 ──> 22 ──> NULL
After:  bucket[2] ──> 32 ──> 12 ──> 22 ──> NULL
```

**Pointer order matters.** Save the old head in `node->next` before replacing the bucket pointer. Head linking takes O(1); checking for a duplicate may require searching the chain first.

### Delete example: remove 12 from that chain

```text
Before: bucket[2] ──> 32 ──> 12 ──> 22 ──> NULL
                              │
                      bypass and free
                              ▼
After:  bucket[2] ──> 32 ──────────> 22 ──> NULL
```

1. Hash 12 to select bucket 2.
2. Find node 12 while tracking its predecessor, node 32.
3. Set `previous->next = current->next`.
4. Free the removed node after reconnecting the chain.

If deleting the head, update `table->bucket[index]` instead. If deleting the only node, the bucket becomes `NULL`. Never use a node after freeing it.

**Cleanup:** freeing only `table` leaks the separately allocated nodes. Walk each chain, save each node's `next` pointer, free that node, then free the table after all chains are empty.

### Load factor and expected performance

Let **n = number of stored records** and **m = number of buckets**:

```text
Load factor: α = n / m
```

For page 15's final table, **n = 4**, **m = 5**, so **α = 0.8**. This is the average number of records per bucket, not the length of every chain. Its actual chain lengths are **2, 0, 2, 0, 0**.

| Operation / condition | Cost for separate chaining |
| --- | --- |
| Initialize m bucket pointers | O(m) |
| Search/delete with well-distributed keys | Expected O(1 + α) |
| Insert at head without a duplicate search | O(1), assuming constant-time hashing/allocation |
| Insert with duplicate checking | Expected O(1 + α) |
| Search/delete when all n records share a bucket | O(n) |
| Visit every bucket and record | O(m + n) |
| Storage | O(m + n) |

These costs assume fixed-size keys and constant-time key comparisons. Hashing a string of length **L** generally takes O(L) because its characters must be examined.

**When does expected O(1) apply?** When hashing/comparison costs are bounded and α stays bounded as the table grows. Resizing to more buckets and **rehashing** records can keep average chains short. Rehashing is necessary because changing `m` can change every record's index.

```text
Same key, different table sizes:
22 % 5  = 2
22 % 11 = 0
```

A resize is therefore more than copying bucket pointers into a larger array.

## 10. Review and practice

### Key concepts to remember

| Question | Answer |
| --- | --- |
| What does a hash function do in a table? | Maps a key to a bucket index |
| What is the valid index range for m buckets? | 0 through m − 1 |
| Does the same index prove that keys are equal? | No; compare the actual keys |
| What is a collision? | Different keys mapping to the same index |
| Why do `ab` and `ba` collide in the lecture example? | Summing letter values ignores character order |
| What is open hashing in these slides? | Separate chaining |
| What does an empty bucket store? | `NULL` |
| What is the type of `bucket[i]`? | `Node *` |
| Can a chained table hold more records than buckets? | Yes; multiple nodes can belong to one bucket |
| What is the load factor? | α = n / m |
| Is hash-table search always O(1)? | No; expected performance depends on distribution and load; worst case is O(n) |
| Is a table hash necessarily cryptographically secure? | No |
| What must happen when the bucket count changes? | Recalculate indices and redistribute the records |

### Practice: draw a table

Use **h(key) = key % 5**. Insert **12, 22, 15, 25, 32** using **tail insertion**, as in the slide.

```text
0 → 15 → 25 → NULL
1 → NULL
2 → 12 → 22 → 32 → NULL
3 → NULL
4 → NULL
```

1. **Find 32:** inspect bucket 2 and compare 12, 22, then 32: three key comparisons.
2. **Find 17:** inspect bucket 2, compare all three keys, then reach `NULL`: not found.
3. **Remove 12:** bucket 2's head becomes node 22; free the old node 12.
4. **Compute α before removal:** 5 records / 5 buckets = **1.0**.
5. **Compute α after removal:** 4 records / 5 buckets = **0.8**.

**Main idea:** hashing quickly selects a bucket; collision resolution and actual key comparisons make the operations correct.
