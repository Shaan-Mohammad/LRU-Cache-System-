#include <iostream>
#include <string>
#include "LRUCache.h"

void printResult(const std::string& label, bool found, int value) {
    if (found) std::cout << label << " -> " << value << "\n";
    else std::cout << label << " -> MISS\n";
}

int main() {
    LRUCache<int, int> cache(3); // capacity = 3
    int val;
    bool found;

    cache.put(1, 100);
    cache.put(2, 200);
    cache.put(3, 300);

    found = cache.get(1, val);
    printResult("get(1)", found, val); // 100, 1 becomes MRU

    cache.put(4, 400); // capacity full -> evicts LRU (key 2)

    found = cache.get(2, val);
    printResult("get(2)", found, val); // MISS (evicted)

    found = cache.get(3, val);
    printResult("get(3)", found, val); // 300

    found = cache.get(4, val);
    printResult("get(4)", found, val); // 400

    cache.put(3, 333); // update existing key, also makes it MRU
    found = cache.get(3, val);
    printResult("get(3) after update", found, val); // 333

    cache.put(5, 500); // evicts LRU again (key 1, since 3 and 4 were touched more recently)
    found = cache.get(1, val);
    printResult("get(1)", found, val); // MISS

    std::cout << "Current size: " << cache.size() << "/" << cache.getCapacity() << "\n";

    return 0;
}
