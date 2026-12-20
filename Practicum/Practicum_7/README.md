### Задача 01-Оттепель
```python
n = int(input())
temps = list(map(int, input().split()))

k = 0
ans = 0

for temp in temps:
    if temp > 0:
        k += 1
        if k > ans:
            ans = k
    else:
        k = 0

print(ans)
```

### Задача 02-Тренировка памяти
```python
n, m = map(int, input().split())
a = list(range(1, n + 1))

for _ in range(m):
    i, j = map(int, input().split())
    a[i - 1], a[j - 1] = a[j - 1], a[i - 1]

print(*a)
```

### Задача 03-Матрица смежности
```python
n, m = map(int, input().split())
path = list(map(int, input().split()))

x = [[0] * n for _ in range(n)]

for i in range(m - 1):
    u = path[i] - 1
    v = path[i + 1] - 1
    x[u][v] = 1
    x[v][u] = 1

for row in x:
    print(*row)
```

### Задача 04-Переливание воды
```python
n = int(input())
v = list(map(int, input().split()))

min_v = min(v)
ans = 0

for x in v:
    if x == min_v:
        break
    ans += x - min_v

print(ans)
```
