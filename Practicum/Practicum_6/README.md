### Задача 01-Мост глупости
```python
n = int(input())
a = input().split()

crash = 0
for i in range(n):
    if int(a[i]) >= 270:
        crash = i + 1
        break

if crash > 0:
    print("Crash", crash)
else:
    print("No crash")
```

### Задача 02-Желание
```python
n = int(input())
names = []

for i in range(n):
    names.append(input())

ans = []
for i in range(1, n - 1):
    if names[i - 1] == names[i + 1]:
        ans.append(i + 1)

if len(ans) > 0:
    print(*ans)
else:
    print(-1)
```

### Задача 03-Число максимумов
```python
n = int(input())
a = input().split()

mx = int(a[0])
cnt = 1
ans = [mx, cnt]

for i in range(1, n):
    x = int(a[i])
    if x > mx:
        mx = x
        cnt = 1
    elif x == mx:
        cnt += 1
    ans.append(mx)
    ans.append(cnt)

print(*ans)
```

### Задача 04-Бюрократия
```python
n = int(input())
a = input().split()

path = [1]
curr = 1

while a[curr - 1] != "0":
    curr = int(a[curr - 1])
    path.append(curr)

ans = path + path[-2::-1]
print(*ans)
```

### Задача 05-Пешки
```python
board = []
for _ in range(8):
    board.append(input())

white = 0
black = 0

for r in range(8):
    for c in range(8):
        if board[r][c] == 'w':
            if board[r - 1][c] == '.':
                white += 1
                if r == 6 and board[r - 2][c] == '.':
                    white += 1
            if c > 0 and board[r - 1][c - 1] == 'b':
                white += 1
            if c < 7 and board[r - 1][c + 1] == 'b':
                white += 1

        elif board[r][c] == 'b':
            if board[r + 1][c] == '.':
                black += 1
                if r == 1 and board[r + 2][c] == '.':
                    black += 1
            if c > 0 and board[r + 1][c - 1] == 'w':
                black += 1
            if c < 7 and board[r + 1][c + 1] == 'w':
                black += 1

print(white, black)
```
