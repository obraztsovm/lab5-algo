# Сводная таблица асимптотической сложности

## Лабораторная №2

| Функция | Ω (лучший) | Θ (средний) | O (худший) |
|---------|------------|-------------|------------|
| is_prime | Ω(1) | Θ(√n) | O(√n) |
| average_primes_in_interval | Ω(1) | Θ((b-a) * √max) | O((b-a) * √b) |
| count_multiples | Ω(1) | Θ(b-a) | O(b-a) |
| count_digits | Ω(1) | Θ(log n) | O(log n) |
| reverse_number | Ω(1) | Θ(log n) | O(log n) |

## Лабораторная №3 (Vector)

| Функция | Ω | Θ | O |
|---------|---|---|---|
| appendVectorItem | Ω(1) | Θ(1) амортизированно | O(n) при rehash |
| getVectorItem | Ω(1) | Θ(1) | O(1) |
| setVectorItem | Ω(1) | Θ(1) | O(1) |
| popVectorItem | Ω(1) | Θ(n) | O(n) |
| findVectorItem | Ω(1) | Θ(n) | O(n) |

## Лабораторная №3 (GenericList)

| Функция | Ω | Θ | O |
|---------|---|---|---|
| appendItem | Ω(1) | Θ(n) | O(n) |
| findItem | Ω(1) | Θ(n) | O(n) |
| popItem | Ω(1) | Θ(n) | O(n) |
| listLength | Ω(1) | Θ(n) | O(n) |

## Лабораторная №3 (Базовые задачи)

| Функция | Ω | Θ | O |
|---------|---|---|---|
| findMaxStudent | Ω(1) | Θ(n) | O(n) |
| findMaxVector | Ω(1) | Θ(n) | O(n) |
| removeDuplicatesList | Ω(n) | Θ(n²) | O(n²) |
| removeDuplicatesVector | Ω(n) | Θ(n²) | O(n²) |

## Лабораторная №4 (Задачи)

| Функция | Ω | Θ | O |
|---------|---|---|---|
| removeDuplicates | Ω(1) | Θ(n) среднее | O(n²) худшее |
| encodeStrings | Ω(1) | Θ(n) среднее | O(n²) худшее |
| swapKeysValues | Ω(1) | Θ(n) | O(n) |