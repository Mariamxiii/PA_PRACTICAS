#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <string>
#include <stdexcept>
#include <ostream>

#include "List.h"
#include "TableEntry.h"

template <typename V>
class HashTable {
private:
    List<TableEntry<V>>* table;
    int max;   // número de cubetas
    int n;     // número de elementos

    int h(const std::string& key) {
        int sum = 0;
        for (size_t i = 0; i < key.size(); i++) {
            sum += int(key.at(i));
        }
        return sum % max;
    }

public:
    // Constructor
    HashTable(int size) : max(size), n(0) {
        table = new List<TableEntry<V>>[max];
    }

    // Destructor
    ~HashTable() {
        delete[] table;
    }

    // Número total de cubetas
    int capacity() {
        return max;
    }

    // Número de entradas almacenadas
    int entries() {
        return n;
    }

    // Inserta una pareja clave-valor
    void insert(const std::string& key, V value) {
        int pos = h(key);
        List<TableEntry<V>>& bucket = table[pos];

        // comprobar si ya existe
        for (int i = 0; i < bucket.size(); i++) {
            if (bucket.get(i).key == key) {
                throw std::runtime_error("Clave duplicada");
            }
        }

        bucket.append(TableEntry<V>(key, value));
        n++;
    }

    // Busca una clave
    bool search(const std::string& key) {
        int pos = h(key);
        List<TableEntry<V>>& bucket = table[pos];

        for (int i = 0; i < bucket.size(); i++) {
            if (bucket.get(i).key == key) {
                return true;
            }
        }
        return false;
    }

    // Elimina una clave y devuelve su valor
    V remove(const std::string& key) {
        int pos = h(key);
        List<TableEntry<V>>& bucket = table[pos];

        for (int i = 0; i < bucket.size(); i++) {
            if (bucket.get(i).key == key) {
                V value = bucket.get(i).value;
                bucket.remove(i);
                n--;
                return value;
            }
        }

        throw std::runtime_error("Clave no encontrada");
    }

    // Operador []
    V operator[](const std::string& key) {
        int pos = h(key);
        List<TableEntry<V>>& bucket = table[pos];

        for (int i = 0; i < bucket.size(); i++) {
            if (bucket.get(i).key == key) {
                return bucket.get(i).value;
            }
        }

        throw std::runtime_error("Clave no encontrada");
    }

    // Operador <<
    friend std::ostream& operator<<(std::ostream& out,
                                    const HashTable<V>& ht) {
        for (int i = 0; i < ht.max; i++) {
            out << i << ": ";
            for (int j = 0; j < ht.table[i].size(); j++) {
                out << ht.table[i].get(j) << " ";
            }
            out << "\n";
        }
        return out;
    }
};

#endif

