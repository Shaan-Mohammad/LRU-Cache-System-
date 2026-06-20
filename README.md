# LRU Cache System

An LRU (Least Recently Used) Cache implemented in C++ to manage frequently
accessed data efficiently within limited memory.

## Design

- **Hash map** (`unordered_map<K, Node*>`) — O(1) average lookup of any key.
- **Doubly linked list** — maintains usage order. Most recently used node sits
  right after `head`; least recently used sits right before `tail`.

Combining both gives O(1) average time for both `get` and `put`:
- `get(key)`: hash map locates the node, list splices it to the front.
- `put(key, value)`: hash map checks existence; list handles insertion at the
  front and eviction from the back when capacity is exceeded.

## API

```cpp
LRUCache<int, int> cache(3); // capacity = 3

cache.put(1, 100);
int value;
if (cache.get(1, value)) {
    // value == 100
}
```

- `put(key, value)` — insert or update. Evicts the least recently used entry
  if the cache is at capacity.
- `get(key, value)` — returns `true` and sets `value` if the key exists
  (and marks it as most recently used), `false` otherwise.

## Build & Run

```bash
g++ -std=c++17 -Wall -Wextra -o lru_demo main.cpp
./lru_demo
```

## Complexity

| Operation | Time  | Space |
|-----------|-------|-------|
| get       | O(1)* | -     |
| put       | O(1)* | O(capacity) |

\* average case, assuming good hash distribution.

## What this demonstrates

Hands-on application of hash maps and doubly linked lists to solve a
real performance-constrained problem: keeping recently accessed data fast to
retrieve while bounding memory usage.
