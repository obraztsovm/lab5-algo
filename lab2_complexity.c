#include <math.h>

/*
Функция: is_prime
Асимптотика:
- Ω(1) - если n <= 1
- Θ(√n) - в среднем
- O(√n) - в худшем
Построчно:
- строка 2: O(1) проверка n <= 1
- строка 3: O(√n) цикл от 2 до √n
- строка 4: O(1) проверка деления
*/
int is_prime(int n) {
    if (n <= 1) return 0;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) return 0;
    }
    return 1;
}

/*
Функция: average_primes_in_interval
Асимптотика:
- Ω(1) - если интервал пустой
- Θ((b-a) * √max) - в среднем
- O((b-a) * √b) - в худшем
Построчно:
- строка 2-3: O(1) инициализация
- строка 4-8: O(b-a) внешний цикл
- строка 5: O(√i) вызов is_prime
- строка 9: O(1) вычисление среднего
*/
double average_primes_in_interval(int a, int b) {
    int sum = 0, count = 0;
    for (int i = a; i <= b; i++) {
        if (is_prime(i)) {
            sum += i;
            count++;
        }
    }
    return count == 0 ? 0 : (double)sum / count;
}

/*
Функция: count_multiples
Асимптотика:
- Ω(1) - если k == 0 или интервал пуст
- Θ(b-a) - в среднем
- O(b-a) - в худшем
Построчно:
- строка 2: O(1) проверка k
- строка 3: O(1) инициализация
- строка 4-6: O(b-a) цикл
- строка 5: O(1) проверка делимости
*/
int count_multiples(int start, int end, int k) {
    if (k == 0) return 0;
    int count = 0;
    for (int i = start; i <= end; i++) {
        if (i % k == 0) count++;
    }
    return count;
}

/*
Функция: count_digits
Асимптотика:
- Ω(1) - если n == 0
- Θ(log n) - в среднем
- O(log n) - в худшем
Построчно:
- строка 2: O(1) проверка 0
- строка 3-4: O(1) инициализация и обработка знака
- строка 5-8: O(log n) цикл деления на 10
- строка 9: O(1) возврат
*/
int count_digits(int n) {
    if (n == 0) return 1;
    int count = 0;
    if (n < 0) n = -n;
    do {
        count++;
        n /= 10;
    } while (n > 0);
    return count;
}

/*
Функция: reverse_number
Асимптотика:
- Ω(1) - если n == 0
- Θ(log n) - в среднем
- O(log n) - в худшем
Построчно:
- строка 2: O(1) проверка 0
- строка 3-4: O(1) обработка знака
- строка 6: O(1) инициализация
- строка 7-10: O(log n) цикл деления на 10
- строка 12: O(1) возврат
*/
int reverse_number(int n) {
    if (n == 0) return 0;
    int sign = (n < 0) ? -1 : 1;
    if (n < 0) n = -n;
    int reverse = 0;
    do {
        reverse = reverse * 10 + n % 10;
        n /= 10;
    } while (n > 0);
    return sign * reverse;
}