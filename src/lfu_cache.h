
#ifndef LFU_CACHE_H
#define LFU_CACHE_H

#include <unordered_map>
#include <list>

class lfu_cache {
  int capacity;
  int min_uses;

  struct cache_node {
    int key;
    int value;
    int uses;
    std::list<int>::iterator it;
  };

  std::unordered_map<int, cache_node> cache;
  std::unordered_map<int, std::list<int>> uses_map;

  public:
    lfu_cache(int capacity);

    int get(int key);

    void put(int key, int value);

  private:
    //hier mögliche hilfsfunktionen
    std::list<int>::iterator update_uses(std::unordered_map<int, cache_node>::iterator it);

    void evict();
};



#endif //LFU_CACHE_H
