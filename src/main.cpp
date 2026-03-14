#include <iostream>
#include "lfu_cache.h"

using namespace std;

int main() {

    int capacity = 3;

    lfu_cache* cache = new lfu_cache(capacity);

    cache->put(1,1);

    std::cout << cache->get(1) << std::endl;

    cache->put(2,2);

    std::cout << cache->get(2) << std::endl;

    cache->put(3,3);

    std::cout << cache->get(3) << std::endl;

    cache->put(4,4);

    std::cout << cache->get(4) << std::endl;

    std::cout << cache->get(1) << std::endl;

    return 0;
}