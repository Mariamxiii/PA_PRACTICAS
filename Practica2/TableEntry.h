#ifndef TABLEENTRY_H
#define TABLEENTRY_H

#include <string>
#include <ostream>

template <typename V>
class TableEntry {
    public:
        std::string key;
        V value;

        // Constructor con clave y valor
        TableEntry(std::string key, V value) {
            this->key = key;
            this->value = value;
        }

        // Constructor solo con clave (para búsquedas)
        TableEntry(std::string key) {
            this->key = key;
        }

        // Constructor por defecto
        TableEntry() {}

        // Sobrecarga del operador < (comparación por clave)
        friend bool operator<(const TableEntry<V> &te1, const TableEntry<V> &te2) {
            return te1.key < te2.key;
        }

        // Sobrecarga del operador > (comparación por clave)
        friend bool operator>(const TableEntry<V> &te1, const TableEntry<V> &te2) {
            return te1.key > te2.key;
        }

        // Sobrecarga del operador == (comparación por clave)
        friend bool operator==(const TableEntry<V> &te1, const TableEntry<V> &te2) {
            return te1.key == te2.key;
        }

        // Sobrecarga del operador << (para imprimir)
        friend std::ostream& operator<<(std::ostream &out, const TableEntry<V> &te) {
            out << "('" << te.key << "' => " << te.value << ")";
            return out;
        }
};

#endif
