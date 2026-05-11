#include <string.h>
#include <stdlib.h>

/*
Функция: removeDuplicates (lab4)
Асимптотика:
- Ω(1) - пустой вектор
- Θ(n) - в среднем (с хэш-таблицей)
- O(n²) - в худшем (при коллизиях)
Построчно:
- строка 2-4: O(1) проверки
- строка 6-7: O(1) создание таблицы и результата
- строка 9-18: O(n) цикл по элементам
- строка 12-14: O(1) поиск в хэш-таблице
- строка 15-17: O(1) вставка в таблицу и результат
- строка 20: O(1) освобождение
*/
Vector *removeDuplicates(Vector *strings) {
    if (!strings || strings->size == 0) return createVector(sizeof(char*));
    HashTable *table = createHashTable(sizeof(char*), sizeof(int));
    Vector *result = createVector(sizeof(char*));
    for (size_t i = 0; i < strings->size; i++) {
        char **str = (char**)getVectorItem(strings, i);
        if (!str || !*str) continue;
        int dummy = 1;
        int *exists = (int*)getItemHashTable(table, str, HashStringPtr, CmpStringPtr);
        if (!exists) {
            setItemHashTable(table, str, &dummy, HashStringPtr, CmpStringPtr);
            appendVectorItem(result, str);
        }
    }
    freeHashTable(table);
    return result;
}

/*
Функция: encodeStrings
Асимптотика:
- Ω(1) - пустой вектор
- Θ(n) - в среднем (с хэш-таблицей)
- O(n²) - в худшем (при коллизиях)
Построчно:
- строка 2-4: O(1) проверки
- строка 6-7: O(1) создание таблицы и результата
- строка 9: O(1) инициализация кода
- строка 11-25: O(n) цикл по элементам
- строка 15-16: O(1) поиск в хэш-таблице
- строка 18-22: O(1) вставка нового кода
- строка 23-24: O(1) добавление существующего кода
*/
Vector *encodeStrings(Vector *strings) {
    if (!strings || strings->size == 0) return createVector(sizeof(int));
    HashTable *table = createHashTable(sizeof(char*), sizeof(int));
    Vector *result = createVector(sizeof(int));
    int code = 0;
    for (size_t i = 0; i < strings->size; i++) {
        char **str = (char**)getVectorItem(strings, i);
        if (!str || !*str) {
            int zero = 0;
            appendVectorItem(result, &zero);
            continue;
        }
        int *existing_code = (int*)getItemHashTable(table, str, HashStringPtr, CmpStringPtr);
        if (existing_code) {
            appendVectorItem(result, existing_code);
        } else {
            code++;
            setItemHashTable(table, str, &code, HashStringPtr, CmpStringPtr);
            appendVectorItem(result, &code);
        }
    }
    freeHashTable(table);
    return result;
}

/*
Функция: swapKeysValues
Асимптотика:
- Ω(1) - пустая таблица
- Θ(n) - в среднем
- O(n) - в худшем
Построчно:
- строка 2-4: O(1) проверки
- строка 6-7: O(1) создание новой таблицы
- строка 9-14: O(n) цикл по всем слотам
- строка 10: O(1) проверка статуса
- строка 12: O(1) получение ключа и значения
- строка 13: O(1) вставка в новую таблицу
*/
HashTable *swapKeysValues(HashTable *table, HashFunc hash, CmpFunc cmp) {
    if (!table || !hash || !cmp) return NULL;
    HashTable *new_table = createHashTable(table->val_size, table->key_size);
    if (!new_table) return NULL;
    for (size_t i = 0; i < table->capacity; i++) {
        unsigned char *slot = (unsigned char*)getVectorItem(table->values, i);
        if (!slot || slot[0] != SLOT_OCCUPIED) continue;
        void *key = slot + 1;
        void *value = slot + 1 + table->key_size;
        setItemHashTable(new_table, value, key, hash, cmp);
    }
    return new_table;
}