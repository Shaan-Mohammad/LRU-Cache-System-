#ifndef LRU_CACHE_H
#define LRU_CACHE_H

#include <unordered_map>
#include <stdexcept>

// LRU Cache implemented using a hash map + doubly linked list.
// - Hash map: key -> Node*  => O(1) lookup
// - Doubly linked list: maintains access order (front = most recently used,
//   back = least recently used) => O(1) insert/remove/move
template <typename K, typename V>
class LRUCache {
private:
    struct Node {
        K key;
        V value;
        Node* prev;
        Node* next;
        Node(const K& k, const V& v) : key(k), value(v), prev(nullptr), next(nullptr) {}
    };

    int capacity;
    Node* head; // dummy head (most recently used side)
    Node* tail; // dummy tail (least recently used side)
    std::unordered_map<K, Node*> cache;

    // Detach node from its current position in the list
    void removeNode(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    // Insert node right after head (mark as most recently used)
    void insertAtFront(Node* node) {
        node->next = head->next;
        node->prev = head;
        head->next->prev = node;
        head->next = node;
    }

    void moveToFront(Node* node) {
        removeNode(node);
        insertAtFront(node);
    }

public:
    explicit LRUCache(int cap) : capacity(cap) {
        if (capacity <= 0) throw std::invalid_argument("Capacity must be > 0");
        head = new Node(K(), V());
        tail = new Node(K(), V());
        head->next = tail;
        tail->prev = head;
    }

    ~LRUCache() {
        Node* curr = head;
        while (curr) {
            Node* next = curr->next;
            delete curr;
            curr = next;
        }
    }

    // Disable copy to avoid double-free on raw pointers
    LRUCache(const LRUCache&) = delete;
    LRUCache& operator=(const LRUCache&) = delete;

    // O(1) average: returns true and sets value if key exists, else false
    bool get(const K& key, V& value) {
        auto it = cache.find(key);
        if (it == cache.end()) return false;
        Node* node = it->second;
        moveToFront(node);
        value = node->value;
        return true;
    }

    // O(1) average: insert or update key. Evicts LRU entry if over capacity.
    void put(const K& key, const V& value) {
        auto it = cache.find(key);
        if (it != cache.end()) {
            Node* node = it->second;
            node->value = value;
            moveToFront(node);
            return;
        }

        if ((int)cache.size() >= capacity) {
            Node* lru = tail->prev;
            removeNode(lru);
            cache.erase(lru->key);
            delete lru;
        }

        Node* node = new Node(key, value);
        cache[key] = node;
        insertAtFront(node);
    }

    size_t size() const { return cache.size(); }
    int getCapacity() const { return capacity; }
};

#endif // LRU_CACHE_H
