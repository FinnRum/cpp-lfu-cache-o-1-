### C++ LFU Cache (O(1) Implementation)

Eine effiziente Implementierung eines LFU (Least Frequently Used) Cache in C++20.

#### Übersicht

Dieser Cache speichert Key-Value-Pairs bis zu einer festgelegten Kapazität. Wenn die Kapazität überschritten wird, verdrängt der Cache automatisch das Element mit der geringsten Zugriffshäufigkeit („Least Frequently Used“). Bei Gleichstand wird nach LRU-Prinzip entfernt.

#### Highlights:

Performance: Sowohl get als auch put Operationen haben eine Zeitkomplexität von O(1).

Datenstrukturen: Realisiert durch eine Kombination aus zwei std::unordered_map Containern und mehreren `std::list` Instanzen zur Verwaltung von Zugriffen.

Standard: Verwendet C++20 Code.

#### Projektstruktur

Die Struktur des Projekts ist wie folgt aufgebaut:

`src/:` Enthält die Implementierung (`lfu_cache.cpp`), die Header-Datei (`lfu_cache.h`) und die Beispieldatei (`main.cpp`).

`CMakeLists.txt`: Die Konfigurationsdatei für das Build-System.

#### Installation & Kompilierung

Das Projekt verwendet CMake. Um die Bibliothek und das Beispiel zu bauen, kannst du die folgenden Befehle im Terminal nutzen:

`Bash`
`mkdir build`
`cd build`
`cmake ..`
`make`

#### Benutzung

Hier ist ein einfaches Beispiel (basierend auf der main.cpp), wie du den Cache in deinem Code einbindest:


    #include "src/lfu_cache.h"
    #include <iostream>

    int main() {
    int capacity = 3;
    lfu_cache cache(capacity);

    cache.put(1, 10);
    cache.put(2, 20);
    cache.put(3, 30);

    std::cout << cache.get(1) << std::endl;

    cache.put(4, 40); 

    std::cout << cache.get(2) << std::endl;
    return 0;
}
#### Funktionsweise

Die O(1) Effizienz wird durch drei zentrale Komponenten erreicht:

`std::unordered_map<int, cache_node> cache`: Ermöglicht den direkten Zugriff auf den Wert, die aktuelle Zugriffshäufigkeit und die Position des Elements in der Frequenzliste.

`std::unordered_map<int, std::list<int>> uses_map`: Gruppiert Schlüssel nach ihrer Zugriffshäufigkeit. Jede Liste speichert die Schlüssel mit der gleichen Frequenz in LRU-Reihenfolge.

`min_uses` Variable: Speichert die aktuell niedrigste im Cache vorhandene Frequenz. Dies erlaubt es, bei einer Verdrängung (evict) sofort das richtige Element in der uses_map zu finden, ohne alle Frequenzen durchsuchen zu müssen.