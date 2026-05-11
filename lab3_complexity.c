#include <string.h>
#include <stdlib.h>

//  VECTOR

/*
Функция: appendVectorItem
Асимптотика:
- Ω(1) - если capacity > size
- Θ(1) - амортизированно
- O(n) - при rehash (копирование всех элементов)
Построчно:
- строка 2-4: O(1) проверки
- строка 6-8: O(1) проверка необходимости resize
- строка 9-11: O(1) вызов resize (амортизированно O(1))
- строка 13-14: O(1) memcpy
- строка 16: O(1) увеличение size
*/
void appendVectorItem(Vector *vector, void *el) {
    if (!vector || !el) return;
    bool increase;
    if (needToResize(vector, &increase)) {
        resize(vector, increase);
    }
    char *byte_ptr = (char*)vector->data;
    memcpy(byte_ptr + vector->size * vector->elem_size, el, vector->elem_size);
    vector->size++;
}

/*
Функция: getVectorItem
Асимптотика:
- Ω(1)
- Θ(1)
- O(1)
Построчно:
- строка 2-4: O(1) проверки
- строка 6: O(1) арифметика указателей
- строка 7: O(1) возврат
*/
void *getVectorItem(Vector *vector, size_t index) {
    if (!vector || !vector->data || index >= vector->size) return NULL;
    char *byte_ptr = (char*)vector->data;
    return byte_ptr + index * vector->elem_size;
}

/*
Функция: setVectorItem
Асимптотика:
- Ω(1)
- Θ(1)
- O(1)
Построчно:
- строка 2-4: O(1) проверки
- строка 6: O(1) арифметика указателей
- строка 7: O(1) memcpy
*/
int setVectorItem(Vector *vector, size_t index, void *value) {
    if (!vector || !vector->data || !value || index >= vector->size) return -1;
    char *byte_ptr = (char*)vector->data;
    memcpy(byte_ptr + index * vector->elem_size, value, vector->elem_size);
    return 0;
}

/*
Функция: popVectorItem
Асимптотика:
- Ω(1) - если удаляем последний элемент
- Θ(n) - в среднем
- O(n) - в худшем
Построчно:
- строка 2-4: O(1) проверки
- строка 6: O(1) арифметика
- строка 8-11: O(1) выделение и копирование
- строка 13-17: O(n) сдвиг элементов memmove
- строка 19: O(1) уменьшение size
- строка 21-23: O(1) возможный resize
*/
void *popVectorItem(Vector *vector, size_t index) {
    if (!vector || !vector->data || vector->size == 0 || index >= vector->size) return NULL;
    char *byte_ptr = (char*)vector->data;
    void *returnData = malloc(vector->elem_size);
    if (!returnData) return NULL;
    memcpy(returnData, byte_ptr + index * vector->elem_size, vector->elem_size);
    if (index < vector->size - 1) {
        void *dest = byte_ptr + index * vector->elem_size;
        void *src = byte_ptr + (index + 1) * vector->elem_size;
        size_t bytes_to_move = (vector->size - index - 1) * vector->elem_size;
        memmove(dest, src, bytes_to_move);
    }
    vector->size--;
    bool increase;
    if (needToResize(vector, &increase) && !increase) {
        resize(vector, false);
    }
    return returnData;
}

/*
Функция: findVectorItem
Асимптотика:
- Ω(1) - элемент в начале
- Θ(n) - в среднем
- O(n) - в худшем
Построчно:
- строка 2-4: O(1) проверки
- строка 6: O(1) арифметика
- строка 8-12: O(n) цикл до size
- строка 9: O(1) вызов компаратора
*/
long int findVectorItem(Vector *vector, void *value, EqualsFunc cmp) {
    if (!vector || !vector->data || vector->size == 0 || !value || !cmp) return -1;
    char *byte_ptr = (char*)vector->data;
    for (size_t i = 0; i < vector->size; i++) {
        void *item = byte_ptr + i * vector->elem_size;
        if (cmp(item, value)) return (long int)i;
    }
    return -1;
}

//  GENERIC LIST

/*
Функция: appendItem (список)
Асимптотика:
- Ω(1) - добавление в пустой список
- Θ(n) - в среднем
- O(n) - в худшем
Построчно:
- строка 2-4: O(1) проверки
- строка 6-20: O(1) создание узла (malloc + memcpy)
- строка 22-23: O(1) добавление в пустой список
- строка 26-29: O(n) поиск последнего узла
- строка 30: O(1) прицепление узла
*/
void appendItem(GenericList *list, void *data) {
    if (!list || !data) return;
    Node *newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) exit(1);
    newNode->data = malloc(list->elem_size);
    if (!newNode->data) { free(newNode); exit(1); }
    memcpy(newNode->data, data, list->elem_size);
    newNode->next = NULL;
    if (list->head == NULL) {
        list->head = newNode;
        return;
    }
    Node *current = list->head;
    while (current->next != NULL) current = current->next;
    current->next = newNode;
}

/*
Функция: findItem (список)
Асимптотика:
- Ω(1) - элемент в начале
- Θ(n) - в среднем
- O(n) - в худшем
Построчно:
- строка 2-4: O(1) проверки
- строка 6-7: O(1) инициализация
- строка 9-15: O(n) цикл по узлам
- строка 10: O(1) вызов компаратора
*/
int findItem(GenericList *list, void *value, EqualsFunc cmp) {
    if (!list || !list->head || !value || !cmp) return -1;
    Node *current = list->head;
    int index = 0;
    while (current != NULL) {
        if (cmp(current->data, value)) return index;
        current = current->next;
        index++;
    }
    return -1;
}

/*
Функция: popItem (список)
Асимптотика:
- Ω(1) - удаление головы
- Θ(n) - в среднем
- O(n) - в худшем
Построчно:
- строка 2-4: O(1) проверки
- строка 8-10: O(1) удаление головы
- строка 12-23: O(n) поиск предыдущего узла
- строка 24-27: O(1) удаление среднего узла
- строка 30-33: O(1) копирование данных
- строка 35-36: O(1) освобождение памяти
*/
void *popItem(GenericList *list, size_t index) {
    if (!list || !list->head) return NULL;
    Node *toDelete = NULL;
    void *returnData = NULL;
    if (index == 0) {
        toDelete = list->head;
        list->head = list->head->next;
    } else {
        Node *prev = list->head;
        size_t currentIndex = 0;
        while (prev != NULL && currentIndex < index - 1) {
            prev = prev->next;
            currentIndex++;
        }
        if (!prev || !prev->next) return NULL;
        toDelete = prev->next;
        prev->next = toDelete->next;
    }
    returnData = malloc(list->elem_size);
    if (!returnData) return NULL;
    memcpy(returnData, toDelete->data, list->elem_size);
    free(toDelete->data);
    free(toDelete);
    return returnData;
}

/*
Функция: listLength
Асимптотика:
- Ω(1) - пустой список
- Θ(n) - в среднем
- O(n) - в худшем
Построчно:
- строка 2: O(1) проверка
- строка 4: O(1) инициализация
- строка 6-9: O(n) цикл по узлам
*/
unsigned int listLength(GenericList *list) {
    if (!list || !list->head) return 0;
    Node *current = list->head;
    unsigned int count = 0;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

//  БАЗОВЫЕ ЗАДАЧИ

/*
Функция: findMaxStudent
Асимптотика:
- Ω(1) - один студент
- Θ(n) - в среднем
- O(n) - в худшем
Построчно:
- строка 2-4: O(1) проверки
- строка 6-7: O(1) инициализация
- строка 9-13: O(n) цикл по списку
- строка 10: O(1) сравнение
*/
Student *findMaxStudent(GenericList *list) {
    if (!list || !list->head) return NULL;
    Node *current = list->head;
    Student *maxStudent = (Student*)current->data;
    while (current != NULL) {
        Student *s = (Student*)current->data;
        if (s->avg > maxStudent->avg) maxStudent = s;
        current = current->next;
    }
    return maxStudent;
}

/*
Функция: findMaxVector
Асимптотика:
- Ω(1) - один элемент
- Θ(n) - в среднем
- O(n) - в худшем
Построчно:
- строка 2-4: O(1) проверки
- строка 6-10: O(1) выделение и копирование первого
- строка 12-16: O(n) цикл по вектору
- строка 13-14: O(1) сравнение и копирование
*/
void *findMaxVector(Vector *vector, EqualsFunc cmp) {
    if (!vector || vector->size == 0 || !cmp) return NULL;
    char *byte_ptr = (char*)vector->data;
    void *max = malloc(vector->elem_size);
    if (!max) return NULL;
    memcpy(max, byte_ptr, vector->elem_size);
    for (size_t i = 1; i < vector->size; i++) {
        void *current = byte_ptr + i * vector->elem_size;
        if (cmp(current, max)) memcpy(max, current, vector->elem_size);
    }
    return max;
}

/*
Функция: removeDuplicatesList
Асимптотика:
- Ω(n) - все элементы уникальны
- Θ(n²) - в среднем
- O(n²) - в худшем
Построчно:
- строка 2-4: O(1) проверки
- строка 6-7: O(1) инициализация
- строка 9-24: O(n²) два вложенных цикла
- строка 11-20: O(n) внутренний цикл для каждого элемента
- строка 13: O(1) сравнение
- строка 14-19: O(1) удаление дубликата
*/
int removeDuplicatesList(GenericList *list, EqualsFunc cmp) {
    if (!list || !list->head || !cmp) return -1;
    Node *current = list->head;
    while (current != NULL) {
        Node *runner = current->next;
        Node *prev = current;
        while (runner != NULL) {
            if (cmp(current->data, runner->data)) {
                prev->next = runner->next;
                free(runner->data);
                Node *toFree = runner;
                runner = runner->next;
                free(toFree);
            } else {
                prev = runner;
                runner = runner->next;
            }
        }
        current = current->next;
    }
    return 0;
}

/*
Функция: removeDuplicatesVector
Асимптотика:
- Ω(n) - все элементы уникальны
- Θ(n²) - в среднем
- O(n²) - в худшем
Построчно:
- строка 2-4: O(1) проверки
- строка 6-7: O(1) инициализация
- строка 9-25: O(n²) два вложенных цикла
- строка 11-17: O(n) внутренний цикл для каждого элемента
- строка 13: O(1) сравнение
- строка 18-22: O(1) копирование при отсутствии дубликата
*/
int removeDuplicatesVector(Vector *vector, EqualsFunc cmp) {
    if (!vector || vector->size == 0 || !cmp) return -1;
    char *byte_ptr = (char*)vector->data;
    size_t newSize = 0;
    for (size_t i = 0; i < vector->size; i++) {
        void *current = byte_ptr + i * vector->elem_size;
        int isDuplicate = 0;
        for (size_t j = 0; j < newSize; j++) {
            void *existing = byte_ptr + j * vector->elem_size;
            if (cmp(current, existing)) { isDuplicate = 1; break; }
        }
        if (!isDuplicate) {
            if (newSize != i) {
                memcpy(byte_ptr + newSize * vector->elem_size, current, vector->elem_size);
            }
            newSize++;
        }
    }
    vector->size = newSize;
    return 0;
}