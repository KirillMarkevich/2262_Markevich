# Языки программирования
## Лабораторная работа 14


### Задание 1 **(2)**

*Напишите шаблонные функции для нахождения модуля числа*
```T abs(T x)```, *минимума из двух чисел* ```T min(T x,T y)```, *знака числа*
```int sign(T x)```. 

*Напишите программу для проверки работы каждой из
функций со значениями типов* **int** и **double**
*Ответьте на вопросы по написанным программам.*
* *Сколько функций abs будет в исполняемом коде? Обоснуйте ответ.*
* *Какие требования к типам предъявляет каждая из написанных вами функций?*

**Решение**

```cpp
#include <iostream>
#include <string>
#include <complex>

template <typename T>
T _abs(const T x) {
    if (x <T()) {
        return -x;
    } else {
        return x;
    }
}

template <typename T>
T _min(const T x, const T y) {
    return std::min(x,y);
}

template <typename T>
int _sign(const T x) {
    if (x < T()) {
        return -1;
    } else if (T() < x) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    int x=-3;
    double y = -2.8;
    std::complex<double> z{-3.0,0.5};
    std::string s = "hello world";
    std::cout<< _abs(x) << std::endl;
    std::cout<< _abs(y) << std::endl;
    //std::cout<< _abs(z) << std::endl;
    //Ошибка, комплексные числа не сравниваются через оператор <.
    //std::cout<< _abs(s) << std::endl;
    //Ошибка, для строк не определен унарный минус.
    std::cout<< _min(x,10) << std::endl;
    std::cout<< _min(s,std::string("goodbye world")) << std::endl;
    std::cout<< _min(y,10.0) << std::endl;
    std::cout<< _sign(x) << std::endl;
    std::cout<< _sign(y) << std::endl;
    //_min(2.3.5)
    //Ошибка, типы должны совпадать.
    return 0;
}
```

Результат: `_abs(-3)` → `3`; `_abs(-2.8)` → `2.8`; `_min(-3, 10)` → `-3`; `_min("hello world", "goodbye world")` → `goodbye world` (строки сравниваются лексикографически); `_min(-2.8, 10.0)` → `-2.8`; `_sign(-3)` и `_sign(-2.8)` → `-1`.

**Сколько функций `abs` будет в исполняемом коде?** Две: `_abs<int>(int)` и `_abs<double>(double)`. Компилятор создаёт отдельный экземпляр шаблона для каждого типа, с которым функция вызвана (`_abs(x)` для `int`, `_abs(y)` для `double`); для `complex` и `string` экземпляр создать нельзя, поэтому эти вызовы закомментированы. Проверка (`nm -C` для `-O0`):

```
W double _abs<double>(double)
W int _abs<int>(int)
```

**Требования к типам.**

- `_abs`: конструктор по умолчанию `T()`, оператор `<`, унарный минус, копирование. Не подходят `std::complex` (нет `<`) и `std::string` (нет унарного `-`).
- `_min`: оператор `<` (его использует `std::min`), копирование; оба аргумента одного типа — вызов `_min(2, 3.5)` даёт ошибку, так как `T` выводится и как `int`, и как `double`.
- `_sign`: конструктор по умолчанию `T()` и оператор `<` в обоих порядках (`x < T()` и `T() < x`); `==` и унарный минус не нужны.

![Скриншот](1/01.png)


### Задание 2 **(2)**

*Напишите шаблонную функцию*
```std:vector<T> filter(const std::vector<T> &V, P pred)``` 
*для создания нового вектора из значений, для которых выполняется некоторое условие. 
Условие задается* **callable** *объектом* **pred**.

*Проверьте работу функции на нескольких примерах с различными типами и предикатами.*

**Решение**

```cpp
#include <vector>
#include <iostream>
#include <string>


template <typename T, typename P>
std::vector<T> filter(const std::vector<T>& v, P pred) {
    std::vector<T> ans;
    for (auto& x:v) {
        if (pred(x)) {
            ans.push_back(x);
        }
    }
    return ans;
}
bool odd(int x) {
    return x%2==1;
}

int main() {
    auto v = filter(std::vector<int>({-1, 4, 0, 9, 13, -8, -5, 7, 6, 11}),
                    [](int x) {return x>0;});
    for (auto x:v) {
        std::cout<<x<<" ";
    }
    std::cout << std::endl;
    auto w = filter(v,odd);
    for (auto x:w) {
        std:: cout << x << " ";
    }
    std::cout << std::endl;
    auto t = filter(std::vector<std::string>({"hello","world","goodbye","home"}),
                    [](std::string x) {return x.size()<=5;});
    for (auto x:t) {
        std:: cout << x << " ";
    }
}
```

Результат:

1. Лямбда `x > 0` оставляет положительные числа `-1 4 0 9 13 -8 -5 7 6 11` → `4 9 13 7 6 11`.
2. Обычная функция `odd` (передаётся её имя) выбирает нечётные из предыдущего результата → `9 13 7 11`. Для отрицательных нечётных чисел `odd` вернула бы `false` (`-3 % 2 == -1`), но здесь все числа уже положительные.
3. Тип `std::string` и лямбда `x.size() <= 5` → `hello world home`.

![Скриншот](2/02.png)


### Задание 3 **(2)**

*В чем ошибка следующей программы? Можно ли ее исправить?*
```
#include <iostream>
#include <tuple>
int main () {
    std::tuple<int, int, double, double> t = {1, 2, 3.5, 4.5};
    for (int i = 0; i < 4; i++) {
        std::cout << std::get<i>(t);
    }
    return 0;
}
```

**Решение**

**Ошибка.** В `std::get<i>` индекс `i` — параметр шаблона, он должен быть константой времени компиляции, а переменная цикла `i` меняется во время выполнения (`the value of 'i' is not usable in a constant expression`). Кроме того, тип результата `get<i>(t)` зависит от `i` (`int` или `double`), а тип выражения в C++ должен быть известен при компиляции.

**Исправление** — перебрать элементы кортежа на этапе компиляции с помощью `std::apply`. `std::apply(f, t)` вызывает `f(get<0>(t), get<1>(t), ...)`, то есть передаёт все элементы кортежа в лямбду как отдельные аргументы. Лямбда принимает их пакетом `const auto&... args`, а выражение свёртки `((std::cout << args << " "), ...)` раскрывается в печать каждого аргумента по очереди. Индексы подставляет сам компилятор, поэтому цикл с переменной не нужен.

```cpp
#include <iostream>
#include <tuple>

int main() {
    std::tuple<int, int, double, double> t = {1, 2, 3.5, 4.5};

    std::apply([](const auto&... args) {
        ((std::cout << args << " "), ...);
    }, t);

    return 0;
}
```

![Скриншот](3/03.png)


### Задание 4 **(2)**

*В примере приведены четыре различных объявления вектора.*
*Три из них допустимы в С++, начиная со стандарта 2017 года. Два из
них допустимы, начиная со стандарта 2011 года. Объясните, чем
отличаются допустимые объявления от недопустимых.*
```
std::vector <int> v(100);
std::vector v(100);
std::vector <int> v(100, 0);
std::vector v(100, 0);
```

**Решение**

Допустимость определяется тем, указан ли тип элементов или его можно вывести (вывод аргументов шаблона класса, CTAD, есть только с C++17).

1. `std::vector <int> v(100);` — тип указан; допустимо (C++11 и новее).
2. `std::vector v(100);` — **недопустимо**: `100` задаёт количество элементов, а тип `T` вывести не из чего.
3. `std::vector <int> v(100, 0);` — тип указан; допустимо (C++11 и новее).
4. `std::vector v(100, 0);` — допустимо **с C++17**: `T = int` выводится из второго аргумента; до C++17 вывода нет.

```cpp
#include <iostream>
#include <vector>

int main() {
    std::vector<int> v1(100);
    //std::vector v2(100);
    //Ошибка, компилятор не может определить тип элементов
    std::vector<int> v3(100, 0);
    std::vector v4(100, 0);

    std::cout << v1.size() << std::endl;
    std::cout << v3.size() << " " << v3[0] << std::endl;
    std::cout << v4.size() << " " << v4[0] << std::endl;
    return 0;
}
```

![Скриншот](4/04.png)


### Задание 5 **(3)**

*Напишите программу с использованием кортежей С++.*

*В файле input.txt в первой строке записано число* **n**, *и далее в* **2n**
*строках информационные записи о* **n** автомобилях. Каждая запись
состоит из двух строк: в первой строке записана марка автомобиля, во
второй строке через пробел три целых числа: год выпуска, пробег,
цена.*

*Требуется вывести в файл output.txt ту же информацию в таком же
формате, но все записи должны быть отсортированы по возрастанию
цены.*

*В ходе решения необходимо создать вектор из кортежей, упорядочить
его в нужном порядке и вывести ответ в файл. Для ввода и вывода
можно использовать потоки.*

*Ниже приведен пример использования потоков для ввода и вывода в файлы.*
```
#include <fstream>
#include <string>
int main () {
    std::ifstream in("input.txt");
    std::ofstream out("output.txt");
    std::string s;
    getline(in, s);
    out << s;  
    return 0;
}
```

**Решение**

Автомобиль — кортеж `std::tuple<std::string, int, long long, long long>` (марка, год, пробег, цена). Записи собираются в вектор и сортируются по `std::get<3>`. Стандартный `<` для кортежей сравнивал бы сначала по марке, поэтому нужен свой компаратор. `std::stable_sort` сохраняет порядок машин с одинаковой ценой (Mazda 3 и Nissan Almera); сложность $O(n\log n)$. Марка читается через `getline` (в ней бывают пробелы), остаток строки после `>>` пропускается функцией `skip_line`; символ `\r` из файлов Windows удаляется.

```cpp
#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <tuple>
#include <vector>

using Car = std::tuple<std::string, int, long long, long long>;

static void skip_line(std::istream &in) {
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    std::ifstream in("input.txt");
    std::ofstream out("output.txt");

    int n = 0;
    in >> n;
    skip_line(in);

    std::vector<Car> cars;
    for (int i = 0; i < n; i++) {
        std::string mark;
        int year;
        long long mileage, price;
        std::getline(in, mark);
        if (!mark.empty() && mark.back() == '\r') {
            mark.pop_back();
        }
        in >> year >> mileage >> price;
        skip_line(in);
        if (!in) {
            break;
        }
        cars.emplace_back(mark, year, mileage, price);
    }

    std::stable_sort(cars.begin(), cars.end(), [](const Car &a, const Car &b) {
        return std::get<3>(a) < std::get<3>(b);
    });

    for (const auto &[mark, year, mileage, price] : cars) {
        out << mark << "\n" << year << " " << mileage << " " << price << "\n";
    }
    return 0;
}
```

Входной файл `input.txt`:

```
6
Toyota Camry
2015 85000 1450000
Honda Civic
2018 42000 1650000
Lada Vesta
2020 30000 950000
BMW X5
2012 150000 1800000
Mazda 3
2016 70000 1100000
Nissan Almera
2017 60000 1100000
```

Результат в `output.txt`:

```
Lada Vesta
2020 30000 950000
Mazda 3
2016 70000 1100000
Nissan Almera
2017 60000 1100000
Toyota Camry
2015 85000 1450000
Honda Civic
2018 42000 1650000
BMW X5
2012 150000 1800000
```


### Задание 6 **(3)**

*Напишите шаблонную функцию*
```auto range(const T &container)``` *для нахождения размаха ряда
чисел в произвольном контейнере.* 

*Размахом называется разность
между максимальным и минимальным значением.*

*Проверьте ее
работу с контейнерами* **list**, **vector**, **set** *и типами* **int** *и* **double**.
```
#include <iostream>
#include <vector>
#include <set>
#include <list>
int main () {
    std::vector v1 ={1, 2, 3, 4, 5};
    std::vector v2 ={1.1, 2.2, 3.3, 4.4, 5.5};
    std::cout << range(v1) << ' ' << range(v2) << std::endl;
    std::set s1 ={1 , 2, 3 , 4, 5};
    std::set s2 ={1.1 , 2.2 , 3.3 , 4.4 , 5.5};
    std::cout << range (s1) << ' ' << range(s2) << std::endl;
    std::list l1 = {1, 2, 3, 4, 5};
    std::list l2 = {1.1, 2.2, 3.3, 4.4, 5.5};
    std::cout << range (l1) << ' ' << range(l2) << std::endl;
    return 0;
}
```

**Решение**

Один проход по контейнеру через итераторы: время $O(n)$, память $O(1)$. Так как используются только `begin()` и `end()`, функция работает с `vector`, `set` и `list`. Элементы должны поддерживать `<`, `>` и `-`. Возвращаемый тип `auto` выводится из выражения `emax - emin`: `int` для целых и `double` для вещественных чисел. Контейнер должен быть непустым: для пустого `*begin()` — неопределённое поведение.

```cpp
#include <iostream>
#include <vector>
#include <set>
#include <list>

template <typename T>
auto range(const T& container) {
    auto p = container.begin();
    typename T::value_type emin = *p;
    typename T::value_type emax = *p;
    for (++p; p != container.end(); ++p) {
        if (*p < emin) {
            emin = *p;
        }
        if (*p > emax) {
            emax = *p;
        }
    }
    return emax - emin;
}

int main () {
    std::vector v1 ={1, 2, 3, 4, 5};
    std::vector v2 ={1.1, 2.2, 3.3, 4.4, 5.5};
    std::cout << range(v1) << ' ' << range(v2) << std::endl;
    std::set s1 ={1 , 2, 3 , 4, 5};
    std::set s2 ={1.1 , 2.2 , 3.3 , 4.4 , 5.5};
    std::cout << range (s1) << ' ' << range(s2) << std::endl;
    std::list l1 = {1, 2, 3, 4, 5};
    std::list l2 = {1.1, 2.2, 3.3, 4.4, 5.5};
    std::cout << range (l1) << ' ' << range(l2) << std::endl;
    return 0;
}
```

Размах `1..5` равен $5-1=4$, размах `1.1..5.5` равен $4.4$, `cout` печатает 6 значащих цифр.

![Скриншот](6/06.png)


### Задание 7 **(3)**

*Рассмотрите две следующие шаблонные функции.*

* *Есть ли различия в результатах их работы?*
* *Есть ли различия в способе выполнения?*
* *Чем вторая функция лучше первой?*
* *Чем первая функция лучше второй?*
* *Являются ли эти функции рекурсивными?*

*Напишите пример программы, использующий эти функции.
Обратите внимание, что* ```__attribute__((always_inline))``` *является
специфическим атрибутом компилятора gcc. Если вы используете
другой компилятор, то можно заменить этот атрибут на ключевое
слово* **inline**.
```
constexpr __attribute__(( always_inline )) T ipow(T x){
    if constexpr (N == 1)
        return x;
    else if constexpr (N % 2 == 0)
        return ipow<N/2>(x*x);
    else
        return ipow<N/2>(x*x) * x ;
}
```
```
template < typename T>
constexpr inline T ipow (int N, T x){
    if (N == 1)
        return x;
     else if (N % 2 == 0)
        return ipow(N/2, x*x);
     else
        return ipow (N/2 , x*x) * x;
}
```

**Решение**

```cpp
#include <iostream>

template <int N, typename T>
constexpr inline T ipow(T x) {
    if constexpr (N == 1)
        return x;
    else if constexpr (N % 2 == 0)
        return ipow<N / 2>(x * x);
    else
        return ipow<N / 2>(x * x) * x;
}

template <typename T>
constexpr inline T ipow(int N, T x) {
    if (N == 1)
        return x;
    else if (N % 2 == 0)
        return ipow(N / 2, x * x);
    else
        return ipow(N / 2, x * x) * x;
}

int main() {
    int a = 2;
    double b = 2.5;

    std::cout << "2^5 = " << ipow<5>(a) << std::endl;
    std::cout << "2.5^4 = " << ipow<4>(b) << std::endl;

    std::cout << "2^5 = " << ipow(5, a) << std::endl;
    std::cout << "2.5^4 = " << ipow(4, b) << std::endl;

    return 0;
}
```

Обе функции дают одинаковые результаты: $2^5=32$ и $2.5^4=39.0625$.

**Есть ли различия в результатах?** Нет (при $N\ge 1$): обе выполняют одну и ту же последовательность умножений в одном порядке, поэтому совпадают даже результаты для `double`. Отдельная проверка для $N=1,\dots,16$ показала одинаковые результаты и одинаковое число умножений, равное $M(N)$. При `N <= 0` обе функции уходят в бесконечную рекурсию (`N/2` не доходит до 1).

**Есть ли различия в способе выполнения?** Да. В первой `N` — параметр шаблона: ветвление `if constexpr` выполняется при компиляции, и для `ipow<5>(a)` создаётся цепочка функций `ipow<5>`, `ipow<2>`, `ipow<1>` без проверок во время выполнения. Во второй `N` — аргумент: условия проверяются и рекурсивные вызовы выполняются во время выполнения, а в коде одна функция на тип. Проверка (`nm -C`, `-O0`): есть экземпляры `ipow<5, int>`, `ipow<2, int>`, `ipow<1, int>` (для `double` — `ipow<4, double>`, `ipow<2, double>`, `ipow<1, double>`) и две функции второго вида `ipow<int>(int, int)` и `ipow<double>(int, double)`. При оптимизации (`-O2`) компилятор встраивает вызовы и вычисляет константные выражения при компиляции.

**Чем вторая функция лучше первой?** `N` может быть известно только во время выполнения (например, считано из файла; запись `ipow<n>(x)` с переменной `n` не компилируется). На каждый тип создаётся один экземпляр, а не по одному на каждое `N` (и `N/2`, `N/4`, …), поэтому меньше код и быстрее компиляция.

**Чем первая функция лучше второй?** Всё ветвление выполняется при компиляции, остаётся только последовательность умножений без проверок и вызовов (при встраивании); `N` можно использовать там, где нужна константа времени компиляции.

**Рекурсивны ли функции?** Вторая — да: она вызывает сама себя `ipow(N/2, x*x)`, глубина около $\log_2 N$. Первая при $N\ge 2$ — нет: `ipow<N>` вызывает другой экземпляр `ipow<N/2>`, это рекурсия на этапе компиляции, и цепочка конечна (заканчивается на `ipow<1>`). Вызывает сама себя только `ipow<0>`, но она не имеет смысла.

![Скриншот](7/07.png)


### Задание 8 **(3)**

*Запишите шаблонный класс* **numerator** *с одним шаблонным
параметром* **T**. 

*В классе должно быть одно открытое статическое поле*
```int count``` *и два скрытых поля* ```int id``` *и* ```T␣value``. 

*Поле* **id** *должно
хранить порядковый номер объекта. Первый созданный объект должен
получить номер 0, следующий — номер 1 и так далее.*

*Запишите методы для доступа к полям объекта и инициализирующий
конструктор с одним параметром типа* **T**. *В частности должен работать
следующий код.*
```
numerator x = 10 , y = 20;
std::cout << "x " << x.getid () << " " << x.getval() << std::endl;
std::cout << "y " << y.getid () << " " << y.getval() << std::endl;
std::vector<numerator<int>> x = {5, 4, 3, 2, 1};
```
*Для инициализации статического поля count после объявления класса
можно записать следующий код.*
```
template < typename T >
int numerator<T>::count = 0;
```
*В функции main создайте по нескольку объектов с несколькими
шаблонными параметрами. Проверьте, как работает нумерация. В
частности, является ли нумерация объектов с разными типами сквозной. Объясните результаты.*

**Решение**

Статическое поле `count` общее для всех объектов одного класса и определяется вне класса (`template <typename T> int numerator<T>::count = 0;`). Конструктор записывает в `id` текущее значение `count` и увеличивает его, поэтому первый объект получает номер 0. Значение `value` присваивается в теле конструктора, поэтому тип `T` должен иметь конструктор по умолчанию и оператор присваивания. Конструктор не `explicit`, поэтому работает инициализация списком `{5, 4, 3, 2, 1}`.

```cpp
#include <iostream>
#include <vector>

template <typename T>
class numerator {
public:
    static int count;

private:
    int id;
    T value;

public:
    numerator(T val) {
        id = count;
        count++;
        value = val;
    }

    int getid() const {
        return id;
    }

    T getval() const {
        return value;
    }
};

template <typename T>
int numerator<T>::count = 0;

int main() {
    numerator<int> x = 10;
    numerator<int> y = 20;
    numerator<int> z = 30;

    std::cout << "int:" << std::endl;
    std::cout << "x " << x.getid() << " " << x.getval() << std::endl;
    std::cout << "y " << y.getid() << " " << y.getval() << std::endl;
    std::cout << "z " << z.getid() << " " << z.getval() << std::endl;
    std::cout << std::endl;

    numerator<double> a = 1.5;
    numerator<double> b = 2.5;

    std::cout << "double:" << std::endl;
    std::cout << "a " << a.getid() << " " << a.getval() << std::endl;
    std::cout << "b " << b.getid() << " " << b.getval() << std::endl;
    std::cout << std::endl;

    std::vector<numerator<int>> v = {5, 4, 3, 2, 1};

    std::cout << "vector<numerator<int>>" << std::endl;

    for (const auto& obj : v) {
        std::cout << obj.getid() << " " << obj.getval() << std::endl;
    }

    return 0;
}
```

- `x`, `y`, `z` получили номера 0, 1, 2; `a` и `b` — номера 0, 1.
- **Нумерация объектов с разными типами НЕ сквозная.** `numerator<int>` и `numerator<double>` — разные классы, порождённые шаблоном, и у каждого своё статическое поле `count`; поэтому `double`-объекты нумеруются с 0, а не с 3.
- В векторе `{5, 4, 3, 2, 1}` номера 3–7: к этому моменту создано 3 объекта `numerator<int>`, затем для каждого числа создаётся временный объект (номера 3, 4, 5, 6, 7), и он копируется в вектор. Неявный конструктор копирования копирует поле `id` и не увеличивает `count`, поэтому элементы вектора сохраняют номера временных объектов. После этого `numerator<int>::count = 8`, `numerator<double>::count = 2`.

![Скриншот](8/08.png)


## Дополнительные задания


### Задание 1 **(5)**

*Запишите шаблонную структуру* ```comparator<T>``` 
*со статическим методом* ```bool is_equal(const T& a, const T& b)```.

*Эта структура предназначена для проверки объектов на равенство.* 
*При этом для указателей она должна безопасно сравнивать значения на которые указывает указатель.*

*Требуется учитывать случай, когда один или оба указателя равны* **nullptr**.

*Задачу необходимо выполнить с использованием частичной специализации.*


### Задание 2 **(5)**

*Запишите шаблонный класс* ```triplex``` *(тройка) по аналогии с классом* ```std::pair``` *стандартной библиотеки.*

**Решение**

Класс `triplex<T1, T2, T3>` устроен по образцу `std::pair`: три открытых поля `first`, `second`, `third` и конструктор с тремя параметрами, который инициализирует поля списком инициализации. Параметры принимаются по константной ссылке, поэтому строка `"Hello"` неявно преобразуется во временный `std::string`. Копирующий конструктор и присваивание создаются компилятором. Конструктора по умолчанию нет (при наличии пользовательского конструктора компилятор его не создаёт), поэтому объект нужно создавать сразу со значениями.

```cpp
#include <iostream>
#include <string>

template <typename T1, typename T2, typename T3>
class triplex {
public:
    T1 first;
    T2 second;
    T3 third;

    triplex(const T1& a, const T2& b, const T3& c) : first(a), second(b), third(c) {
    }
};

int main() {
    triplex<int, double, std::string> t(10, 3.14, "Hello");

    std::cout << t.first << " " << t.second << " " << t.third << std::endl;

    return 0;
}
```

![Скриншот](dop2/02.png)


### Задание 3 **(10)**

*Запишите шаблонный класс* ```dictionary<Tkey, Tvalue>``` *(словарь), который в общем случае хранит пары в* ```std::vector<std::pair<key, value>>```.

* *Класс должен содержать методы* ```add(k, v)``` и ```find(k)```.

* *Добавьте специализацию* ```dictionary<int, Tvalue>``` *(фиксируем первый параметр как int, оставляя Tvalue шаблонным), где для быстрого доступа используется обычный массив или std::vector<Tvalue>> по индексу ключа.*

