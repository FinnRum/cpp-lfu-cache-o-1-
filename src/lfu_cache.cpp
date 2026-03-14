#include "lfu_cache.h"

using namespace std;

lfu_cache::lfu_cache(int capacity) : capacity(capacity), min_uses(1) {
};

int lfu_cache::get(int key) {
    unordered_map<int, cache_node>::iterator it_entry = cache.find(key);

    if (it_entry == cache.end()) {
        return -1;
    }

    it_entry->second.it = update_uses(it_entry);

    return it_entry->second.value;
}

void lfu_cache::put(int key, int value) {
    unordered_map<int, cache_node>::iterator it_entry = cache.find(key); //Hier eventuell performance verlust

    if (it_entry != cache.end()) {
        it_entry->second.value = value;
        it_entry->second.it = update_uses(it_entry); //hier dann implizit auf 1 gestezt.
        return;
    }

    if (capacity == cache.size()) {
        evict(); //Hier den Iterator vom zu Evictenden Node übergeben.
    }

    uses_map[1].push_front(key);

    cache[key].it = uses_map[1].begin();
    min_uses = 1; //HardCoded..

    cache_node& node = cache[key];

    node.value = value;
    node.key = key;
    node.uses = 1;
}

std::list<int>::iterator lfu_cache::update_uses(unordered_map<int, cache_node>::iterator iterator) {
    int old_uses = iterator->second.uses;
    int new_uses = ++iterator->second.uses;

    uses_map[old_uses].erase(iterator->second.it);

    if (old_uses == min_uses && uses_map[old_uses].empty()) {
        min_uses++;
    }

    uses_map[new_uses].push_front(iterator->second.key);
    return uses_map[new_uses].begin();
};

void lfu_cache::evict() {
    if (cache.empty()) return;

    int key_to_del = uses_map[min_uses].back();
    uses_map[min_uses].pop_back();
    cache.erase(key_to_del);
};
