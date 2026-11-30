# Class Notes — November 30

## Hash Collision Resolution

**Course:** EGRE 246 · **Instructor:** Dr. Weijun Xiao  
**Source:** [Hash Collision Resolution slides](../../Canvas/EGRE246Hash-Collision.pdf), PDF pages 1–24.  
**Previous notes:** [Hashing and Hash Tables — November 18](../11-18/ClassNotes.md)

These notes follow the slides. Sections labeled **Added explanation** supply extra examples or implementation details. Page references refer to PDF pages.

### Contents

- [1. Hash collisions](#1-hash-collisions-page-2)
- [2. Collision handling and separate chaining](#2-collision-handling-and-separate-chaining-pages-34)
- [3. Closed hashing and probe sequences](#3-closed-hashing-and-probe-sequences-page-5)
- [4. Linear probing: insertion](#4-linear-probing-insertion-pages-610)
- [5. Linear probing: searching](#5-linear-probing-searching-pages-1117)
- [6. Deleting a key](#6-deleting-a-key-page-18)
- [7. Primary clustering](#7-primary-clustering-page-19)
- [8. Quadratic probing](#8-quadratic-probing-pages-2021)
- [9. Double hashing](#9-double-hashing-pages-2223)
- [10. Comparison and review](#10-comparison-and-review-page-24)

## 1. Hash collisions (page 2)

A **collision** occurs when two different keys map to the same hash value or table index:

```text
k1 != k2, but h(k1) == h(k2)
```

For example, with `h(k) = k % 7`, both `50` and `85` map to index `1`.

- A collision does not mean the keys are equal. Compare the actual stored key during a search.
- Collisions depend on the number and distribution of keys, the number of available slots, and the hash function.
- A good hash function spreads keys across the table. Collision resolution specifies what to do when two keys still map to the same index.
- The slides note that collisions can also be created intentionally for many hash algorithms.

**Added explanation:** if more distinct keys exist than possible hash outputs, some keys must share an output. A table must handle collisions rather than assume they will never occur.

## 2. Collision handling and separate chaining (pages 3–4)

The slides distinguish two families:

| Family | Other name used in the slides | Where colliding records go |
| --- | --- | --- |
| **Separate chaining** | **Open hashing** | A collection associated with the bucket, here a linked list |
| **Open addressing** | **Closed hashing** | Another slot inside the table array |

**Terminology to remember:** open hashing means chaining, while open addressing means closed hashing in this lecture.

### Separate chaining example (page 4)

The diagram's placements are consistent with `h(k) = k % 7`. Insert `50, 700, 76, 85, 92, 73, 101`:

| Key | Home bucket | Action |
| --- | --- | --- |
| 50 | 1 | Start bucket 1's chain |
| 700 | 0 | Start bucket 0's chain |
| 76 | 6 | Start bucket 6's chain |
| 85 | 1 | Add to the chain containing 50 |
| 92 | 1 | Add to the chain containing 50 and 85 |
| 73 | 3 | Start bucket 3's chain |
| 101 | 3 | Add to the chain containing 73 |

```text
Bucket
0: 700 -> NULL
1:  50 -> 85 -> 92 -> NULL
2: NULL
3:  73 -> 101 -> NULL
4: NULL
5: NULL
6:  76 -> NULL
```

Search hashes to the bucket and walks its chain, comparing keys. Deletion unlinks the matching node while preserving the rest of the chain.

**Added explanation:** the figure draws the first record inside each bucket. A common C implementation instead stores a head pointer in every array entry, with all records in allocated list nodes. Both express the same chaining idea.

## 3. Closed hashing and probe sequences (page 5)

In **closed hashing / open addressing**, every record occupies a table slot. When its first choice is occupied, the algorithm tries alternative slots in a defined order.

- **Home cell:** the key's initial position, `h(k)`.
- **Probe:** an inspection of a candidate slot.
- **Probe sequence:** the ordered candidate positions for a key.
- **Rehash strategy:** the slide's term for generating alternative positions after a collision.

**Added clarification:** here, “rehash strategy” means probing. Resizing and rebuilding an entire table is also often called rehashing, but that is a different operation.

Notation used below:

| Symbol | Meaning |
| --- | --- |
| `k` | Key |
| `m` | Table capacity; called `D` on page 5 |
| `h1(k)` or `h(k)` | Initial hash index |
| `i` | Probe number, starting at 0 |
| `h(k, i)` | Index examined on probe number `i` |

Insertion and search must use the **same probe sequence**. All formulas reduce the final result modulo `m` so the index stays within `0` through `m - 1`.

## 4. Linear probing: insertion (pages 6–10)

**Linear probing** checks consecutive slots, wrapping around at the end of the array:

```text
h(k, i) = (h1(k) + i) % m,    i = 0, 1, 2, ...

Probe order: home, home + 1, home + 2, ...  (all modulo m)
```

### Insertion steps

1. Calculate the home index.
2. If that slot is available, store the key there.
3. If a different key occupies it, inspect the next slot.
4. Continue until an available slot appears, wrapping to index 0 when necessary.
5. Bound the search to at most `m` probes. If all slots are occupied, insertion fails or the table must grow.

**Added explanation:** for a set or map, finding the same key requires a duplicate policy, such as rejecting the duplicate or updating its value.

### Slide example (pages 7–10)

The home index for `701466868` is **2**. The slides show indices `0` through `700`, so the table has **701 slots**. They give the home index without specifying a hash formula for these keys.

| Probe number `i` | Index | Existing value | Result |
| --- | --- | --- | --- |
| 0 | 2 | 233667136 | Collision |
| 1 | 3 | 580625685 | Continue |
| 2 | 4 | 506643548 | Continue |
| 3 | 5 | Empty | Insert 701466868 |

```text
Index:      2           3           4           5
Value:  233667136   580625685   506643548   701466868
```

The key's **home index stays 2**, even though its actual storage index is 5.

### Wraparound and number of sequences

**Added example:** with `m = 7` and home index 5, linear probing visits:

```text
5, 6, 0, 1, 2, 3, 4
```

Page 6 asks why there are at most **m distinct linear probe sequences**. The step size is always 1, so the home index completely determines the sequence. There are only `m` possible home indices. Each sequence visits all `m` slots before repeating.

## 5. Linear probing: searching (pages 11–17)

Start at the home index and follow exactly the same sequence used during insertion.

| Slot state | Search action |
| --- | --- |
| Occupied with the target key | Found; retrieve the associated record |
| Occupied with a different key | Continue probing |
| Never used / `EMPTY` | Stop; the key is absent |
| Previously occupied / `DELETED` | Continue probing; see deletion below |

Stop after at most `m` probes if no earlier stopping condition applies. This prevents an infinite loop in a table with no `EMPTY` slots.

### Slide search trace (pages 11–16)

Search for `701466868`:

```text
Home index 2
2: 233667136  -> different key
3: 580625685  -> different key
4: 506643548  -> different key
5: 701466868  -> found
```

This requires **four slot inspections**, including the successful one.

**Why stop at an unused slot?** Insertion would have placed the key at the first available position along its sequence. An unused slot therefore ends a search, provided deletions preserve the sequence using a marker or another correct repair method.

**Correction to page 17:** the slide says “Case 2: probe the next higher index,” but its case 2 is an empty position. Continuing applies to **case 3**, an occupied slot containing a different key. A genuinely unused slot means the search should stop.

## 6. Deleting a key (page 18)

Simply clearing a slot can make later keys unreachable.

**Added example:** use `m = 7`, `h(k) = k % 7`, and insert `10, 17, 24` using linear probing:

```text
Index:  0   1   2    3    4    5   6
Value:  -   -   -   10   17   24   -
```

All three keys have home index 3. If deleting 17 changes index 4 to `EMPTY`, a search for 24 checks index 3, reaches the apparent unused slot at index 4, and incorrectly reports “absent.”

### Tombstone / DELETED marker

Mark the slot **DELETED**, also called a **tombstone**, instead:

```text
Index:  0   1   2    3       4       5   6
Value:  -   -   -   10   DELETED    24   -
```

- **Search:** skip `DELETED` and continue. Stop at `EMPTY`, not at `DELETED`.
- **Deletion:** find the matching key through its probe sequence, then mark its slot `DELETED`.
- **Insertion:** can reuse a `DELETED` slot.

**Added implementation details:**

- For a set/map that must detect duplicates, remember the first tombstone but continue looking for an existing copy until reaching `EMPTY` or exhausting the sequence. If the key is absent, insert into the remembered tombstone.
- Track states separately, for example `EMPTY`, `OCCUPIED`, and `DELETED`. Reserving an ordinary integer such as `-1` as a sentinel would prevent that integer from being a normal key.
- Accumulated tombstones can slow searches. Rebuilding the table removes them.
- The tombstone rule also works for quadratic probing and double hashing.

## 7. Primary clustering (page 19)

**Primary clustering** is the formation of long consecutive runs of occupied slots during linear probing.

```text
Index:  0   1   2   3   4   5   6   7
Value:  -   -   A   B   C   D   -   -
```

Keys whose home indices fall anywhere within the run must scan toward its end. New insertions can extend the run or join nearby runs, causing still more probes.

- Longer clusters increase insertion and search time.
- Keys with different home indices can join the same cluster.
- A good initial hash distribution helps, but linear probing can still form clusters.

### Load factor (added explanation)

```text
alpha = n / m
n = number of live records
m = number of slots or buckets
```

- Open addressing needs an available slot to insert another record. Performance usually worsens as occupancy approaches 1.
- Separate chaining can have `alpha > 1` because a bucket can hold multiple records.
- Tombstones also affect probing cost even though they are not live records.
- With suitable hashing and controlled occupancy, hash-table operations can take expected O(1) time. A long probe sequence or chain can make an operation O(n) in the worst case; scanning an open-addressed table can require O(m) probes.

## 8. Quadratic probing (pages 20–21)

Quadratic probing uses an offset that depends on the square of the probe number:

```text
h(k, i) = (h(k) + c1*i + c2*i^2) % m
```

Here `c1` and `c2` are chosen constants. Calculate each offset from the **original home index**, rather than repeatedly adding it to the last index.

**Added explanation:** quadratic probing reduces primary clustering by spreading probes farther apart. Keys sharing the same home index still follow the same sequence, which is called **secondary clustering**. Depending on the constants and table size, a sequence may revisit slots without reaching every slot, even when unused slots remain.

### Worked slide exercise (page 21)

Insert in this order:

```text
26, 47, 4, 41, 15, 32, 7, 25, 11, 30

m = 13
h(k) = k % 13
f(k, i) = (h(k) + i^2 + i) % 13
```

Page 21 reverses the names of the linear and quadratic coefficients compared with page 20. Both constants equal 1 in this exercise, so the resulting formula is unchanged.

| Key | Home `k % 13` | Indices tried, in order | Final index |
| --- | ---           | ---                     | --- |
| 26  | 0             | 0                       | 0 |
| 47  | 8             | 8                       | 8 |
| 4   | 4             | 4                       | 4 |
| 41  | 2             | 2                       | 2 |
| 15  | 2             | 2, 4, 8, 1              | 1 |
| 32  | 6             | 6                       | 6 |
| 7   | 7             | 7                       | 7 |
| 25  | 12            | 12                      | 12 |
| 11  | 11            | 11                      | 11 |
| 30  | 4             | 4, 6, 10                | 10 |

For key **15**:

```text
i = 0: (2 + 0 + 0) % 13 = 2   occupied by 41
i = 1: (2 + 1 + 1) % 13 = 4   occupied by 4
i = 2: (2 + 4 + 2) % 13 = 8   occupied by 47
i = 3: (2 + 9 + 3) % 13 = 1   empty; insert 15
```

For key **30**:

```text
i = 0: (4 + 0 + 0) % 13 = 4    occupied by 4
i = 1: (4 + 1 + 1) % 13 = 6    occupied by 32
i = 2: (4 + 4 + 2) % 13 = 10   empty; insert 30
```

Final table (`-` means empty):

```text
Index:  0   1   2   3   4   5   6   7   8   9  10  11  12
Value: 26  15  41   -   4   -  32   7  47   -  30  11  25
```

## 9. Double hashing (pages 22–23)

Double hashing uses one function for the home index and another for the step size:

```text
h(k, i) = (h1(k) + i*h2(k)) % m,    i = 0, 1, 2, ...

First probe:   h1(k) % m
Second probe: (h1(k) + h2(k)) % m
Third probe:  (h1(k) + 2*h2(k)) % m
```

The step stays constant **for a particular key**, but different keys can have different steps.

**Added explanation:**

- The step must be nonzero modulo `m`.
- To visit every slot before repeating, the step and `m` must be **coprime**, meaning their greatest common divisor is 1.
- With prime `m`, any step from 1 through `m - 1` meets that condition.
- Different steps reduce the shared probe paths that cause clustering. The slide's “avoids clustering” describes this advantage, but collisions and overlapping probe paths can still occur.
- The slide gives a maximum of `m^2` probe sequences. This is an upper-bound description of choosing a home position and a step. With `m` prime and valid nonzero steps, there are at most `m*(m - 1)` such combinations, on the order of `m^2`.

### Slide example: insert 14 (page 23)

```text
m = 13
h1(k) = k % 13
h2(k) = 1 + (k % 11)

h1(14) = 1
h2(14) = 1 + 3 = 4
```

| Probe number `i` | Calculation | Index | Result |
| --- | --- | --- | --- |
| 0 | `(1 + 0*4) % 13` | 1 | Occupied by 79 |
| 1 | `(1 + 1*4) % 13` | 5 | Occupied by 98 |
| 2 | `(1 + 2*4) % 13` | 9 | Empty; insert 14 |

The diagram also contains `69` at index 4, `72` at index 7, and `50` at index 11. Those positions are not on the first three probes for 14.

**Added wraparound trace:** the complete sequence for this home/step pair is:

```text
1, 5, 9, 0, 4, 8, 12, 3, 7, 11, 2, 6, 10
```

It visits all 13 slots because `gcd(4, 13) = 1`.

**Deletion clarification:** page 22 calls deletion harder. As with other open-addressing methods, clearing a slot can break a search path. Tombstones preserve the double-hash sequence too.

## 10. Comparison and review (page 24)

| Method | Collision handling | Main concern |
| --- | --- | --- |
| Separate chaining / open hashing | Add to the bucket's list | Long chains and memory for links |
| Linear probing / closed hashing | Try consecutive slots | Primary clustering |
| Quadratic probing / closed hashing | Use a quadratic offset | Secondary clustering and incomplete slot coverage |
| Double hashing / closed hashing | Use a key-dependent step | Choose a valid step and preserve search paths on deletion |

### Quick review

| Question | Answer |
| --- | --- |
| What is a collision? | Different keys map to the same hash value/index |
| What is a home cell? | The initial slot computed by the hash function |
| Does a collision allow overwriting another key? | No; apply the collision-resolution method |
| What starts the probe counter? | `i = 0`, which examines the home slot |
| What does modulo do in a probe formula? | Keeps indices in range and provides wraparound |
| How many linear sequences are possible? | At most `m`, one per home index |
| When does search stop successfully? | When the actual stored key matches |
| When can search stop unsuccessfully? | At a never-used slot, or after exhausting its bounded probe sequence |
| Does a `DELETED` slot end a search? | No; continue probing |
| Why can clearing a deleted slot break search? | A displaced key may occur later in the sequence |
| What causes primary clustering? | Consecutive occupied runs grow during linear probing |
| What is secondary clustering? | Keys with the same home index follow the same quadratic sequence |
| What does the second hash function produce? | The step size |
| What ensures full coverage in double hashing? | A step coprime to the table capacity |
| How many probes find 701466868 in the slide example? | Four: indices 2, 3, 4, 5 |
| Where does 15 go in the quadratic exercise? | Index 1 after trying 2, 4, and 8 |
| Where does 14 go in the double-hashing example? | Index 9 after trying 1 and 5 |

### Practice (added explanation)

Use a fresh size-7 table, `h(k) = k % 7`, and linear probing:

1. Insert `10, 17, 24, 31`. Where does each key go?
2. Delete 17 using a tombstone. Trace a search for 31.
3. Insert 38. Which slot can it reuse?

**Answers:** 10 goes to 3, 17 to 4, 24 to 5, and 31 to 6. Searching for 31 visits 3, skips the tombstone at 4, then visits 5 and 6. Key 38 can reuse index 4 after checking that the key is not already present farther along its sequence.
