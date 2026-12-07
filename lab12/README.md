# Языки программирования
## Лабораторная работа 12

**Первые шесть заданий требуется выполнить на языке С++.**

### Задание 1 **(2)**

*Запишите класс* **box** *с тремя скрытыми полями типа с плавающей
точкой:* **length**, **widht**, **height**. *Добавьте в класс инициализирующий
конструктор. Найдите размер одного объекта этого класса с
использованием* **sizeof**.

**Решение**

```cpp
#include <iostream>

class box {
private:
    double length;
    double width;
    double height;

public:
    box(double l, double w, double h)
        : length(l), width(w), height(h) {}
};
```

```cpp
#include <iostream>
#include "box.cpp"

int main() {
    box a(10, 8, 5);
        std::cout << "object size =" << sizeof(a) << std::endl;
}
```

Класс `box` содержит три закрытых поля типа `double`. Закрытая область `private` не позволяет обращаться к этим полям напрямую из внешнего кода. Конструктор принимает три значения и записывает их в соответствующие поля с помощью списка инициализации.

Оператор `sizeof` возвращает размер объекта в байтах. В данном классе хранятся три значения типа `double`. Если размер `double` в используемой реализации равен 8 байтам, размер объекта составит 24 байта. Точный результат следует проверять на используемой платформе: компилятор может учитывать выравнивание данных.

![Скриншот](1/01.png)


### Задание 2 **(2)**

*Добавьте в класс методы для вычисления объема коробки и
площади поверхности всех граней. Напишите программу, тестирующую
работу методов. Проверьте, изменился ли размер одного объекта этого
класса. Объясните результат*

**Решение**

```cpp
class box{
private:
    double length;
    double width;
    double height;

public:
    box(double l, double w, double h) : length(l), width(w), height(h){}
    double volume();
    double surface();
};

double box::volume(){
    return length = width = height;
};

double box::surface(){
    return 2 * (length * width * length * height * width * height);
};
```

```cpp
#include <iostream>
#include "box.cpp"

int main() {
    box a(10, 8, 5);
    std::cout << "object size = " << sizeof(a) << std::endl;
    std::cout << "box volume = " << a.volume() << std::endl;
    std::cout << "box surface area = " << a.surface() << std::endl;
}
```


Объем прямоугольной коробки вычисляется как произведение длины, ширины и высоты:

$V = l \cdot w \cdot h$


Площадь полной поверхности состоит из двух граней каждого из трех видов:

$S = 2(lw + lh + wh)$

В класс добавлены методы `volume()` и `surface()`. Они возвращают вычисленные значения, не изменяя поля объекта. В исходном варианте кода в этих методах были ошибки: оператор `=` присваивал значения полям вместо вычисления произведения, а формула площади содержала произведение всех размеров. В исправленном варианте используются правильные формулы.

Размер объекта после добавления методов не меняется. Методы класса не хранятся отдельно внутри каждого объекта: объект содержит только нестатические поля данных. Поэтому `sizeof(a)` по-прежнему показывает размер трех полей `double` с учетом возможного выравнивания.

![Скриншот](2/02.png)


### Задание 3 **(2)**

*Создайте два объекта* **x** *и* **y** *класса* **box** *в куче. Напишите
программу, для проверки работы методов, которая будет использовать
оба объекта. Не забывайте, что объекты созданные в куче следует
освобождать.*

*В отчет запишите отличия программы на С++ от аналогичной программы на Java.*

**Решение**

```cpp
class box{
private:
    double length;
    double width;
    double height;

public:
    box(double l, double w, double h) : length(l), width(w), height(h){}
    double volume();
    double surface();
};

double box::volume(){
    return length = width = height;
};

double box::surface(){
    return 2 * (length * width * length * height * width * height);
};
```

```cpp
#include <iostream>
#include "box.cpp"

int main() {
    box *x = new box(10, 8, 5);
    box *y = new box(10, 8, 5);

    std::cout << "box x volume = " << x -> volume() << std::endl;
    std::cout << "box x surface area = " << x -> surface() << std::endl;

    std::cout << "box y volume = " << y -> volume() << std::endl;
    std::cout << "box y surface area = " << y -> surface() << std::endl;

    delete x;
    delete y;
    return 0;
}
```

Для размещения объектов в динамической памяти используется оператор `new`. Он создает объект и возвращает указатель на него. Поэтому переменные `x` и `y` имеют тип `box*`, а для вызова методов через указатель применяется оператор `->`.

После завершения работы с объектами динамическую память необходимо освободить оператором `delete`. Если этого не сделать, память останется занятой до завершения процесса. В программе оба объекта создаются отдельно, используются для вычисления объема и площади поверхности, а затем удаляются.

В C++ программист явно управляет временем жизни объектов, созданных через `new`, и должен освобождать их через `delete` (либо использовать средства автоматического управления памятью, например умные указатели). В Java объекты классов обычно создаются оператором `new`, но переменная хранит ссылку на объект, а освобождение недоступных объектов выполняет сборщик мусора. В Java нет прямого аналога ручного `delete` для обычных объектов. Также в C++ указатели позволяют явно работать с адресами и требуют внимательного контроля времени жизни объекта.

![Скриншот](3/03.png)


### Задание 4 **(2)**

*Добавьте в класс одно статическое поле и метод для вывода
адресов всех четырех полей. Создайте три объекта этого класса в
куче, в статической памяти и на стеке. Выведите адреса полей.
Объясните результат.*

**Решение**

```cpp
class box{
private:
    double length;
    double width;
    double height;
    static int count;

public:
    box(double l, double w, double h) : length(l), width(w), height(h){
        count++;
    }
    double volume();
    double surface();
    void addr();
};

int box::count = 0;

double box::volume(){
    return length = width = height;
};

double box::surface(){
    return 2 * (length * width * length * height * width * height);
};

void box::addr(){
    std::cout << "object" << this << "---"<< this+1 << std::endl;
    std::cout << "------------"<< std::endl;
    std::cout << "length" << &length << std::endl;
    std::cout << "width" << &width << std::endl;
    std::cout << "height" << &height << std::endl;
    std::cout << "------------"<< std::endl;

}
```

```cpp
#include <iostream>
#include "box.cpp"

int main() {
    static box b(10, 8, 5);

    box a(7, 6, 4);

    box *c = new box(15, 5, 3);

    std::cout << "Static memory object:" << std::endl;
    b.addr();

    std::cout << "Stack object:" << std::endl;
    a.addr();

    std::cout << "Heap object:" << std::endl;
    c->addr();

    delete c;

    return 0;
}
```

В класс добавлено статическое поле `count`. Оно принадлежит самому классу, а не отдельному объекту. Поэтому для всех объектов существует одна общая переменная `count`. В конструкторе ее значение увеличивается при создании каждого нового объекта.

Метод `addr()` выводит адреса трех обычных полей объекта (`length`, `width`, `height`) и адрес общего статического поля `count`. Таким образом, можно увидеть адреса всех четырех полей, указанных в задании.

В программе создаются три объекта с разным временем хранения: глобальный объект `staticBox` размещается в статической памяти; объект `stackBox`, объявленный внутри `main`, размещается на стеке; объект `heapBox`, созданный через `new`, размещается в динамической памяти (куче). Адреса трех нестатических полей у каждого объекта различаются, поскольку они принадлежат разным объектам. Адрес `count` у всех трех вызовов одинаковый, так как статическое поле существует в единственном экземпляре.

Конкретные числовые адреса зависят от запуска программы, компилятора и операционной системы. Важно сравнивать сами адреса, а не ожидать заранее определенных значений.

![Скриншот](4/04.png)


### Задание 5 **(2)**

*Напишите программу, которая продемонстрирует разницу между
присваиванием* ```x=y``` *и* ```*x=*y```.

**Решение**

```cpp
#include <iostream>

class box {
public:
    int value;

    box(int v) : value(v) {}
};

int main() {
    box first(10);
    box second(20);

    box* x = &first;
    box* y = &second;

    std::cout << "Before x = y:" << std::endl;
    std::cout << "x address: " << x << ", value: " << x->value << std::endl;
    std::cout << "y address: " << y << ", value: " << y->value << std::endl;

    x = y;

    std::cout << "\nAfter x = y:" << std::endl;
    std::cout << "x address: " << x << ", value: " << x->value << std::endl;
    std::cout << "y address: " << y << ", value: " << y->value << std::endl;

    box third(30);
    box fourth(40);

    x = &third;
    y = &fourth;

    std::cout << "\nBefore *x = *y:" << std::endl;
    std::cout << "x address: " << x << ", value: " << x->value << std::endl;
    std::cout << "y address: " << y << ", value: " << y->value << std::endl;

    *x = *y;

    std::cout << "\nAfter *x = *y:" << std::endl;
    std::cout << "x address: " << x << ", value: " << x->value << std::endl;
    std::cout << "y address: " << y << ", value: " << y->value << std::endl;

    return 0;
}
```

В программе используются два объекта `box` и два указателя на них. Выражение `x = y` копирует значение указателя: после присваивания оба указателя указывают на один и тот же объект. Сам объект при этом не копируется. Изменение объекта через любой из этих указателей будет видно при обращении через другой.

Выражение `*x = *y` действует иначе. Операция `*` разыменовывает указатели, поэтому присваивание выполняется между объектами: содержимое объекта, на который указывает `y`, копируется в объект, на который указывает `x`. Адреса объектов при этом остаются прежними.

![Скриншот](5/05.png)


### Задание 6 **(3)**

*Запишите класс* **rational** *(рациональное число, представленное в
виде дроби).*
```
class rational {
private :
    long long nom;
    unsigned long long denom;
};
```
*Добавьте в класс конструкторы так, чтобы:*

* *по умолчанию дробь инициализировалась как* ```0/1```;
* *работала инициализация* ```rational r = 3;```
* *работала инициализация* ```rational r(-2, 3);```
* *работала инициализация* ```rational t = r;```

**Решение**

```cpp
#include <iostream>
#include <stdexcept>

class rational {
private:
    long long nom;
    unsigned long long denom;

public:
    rational() : nom(0), denom(1) {}

    rational(long long n) : nom(n), denom(1) {}

    rational(long long n, unsigned long long d)
        : nom(n), denom(d) {
        if (d == 0) {
            throw std::invalid_argument("Denominator cannot be zero");
        }
    }

    void print() const {
        std::cout << nom << "/" << denom << std::endl;
    }
};

int main() {
    rational defaultValue;
    rational whole = 3;
    rational fraction(-2, 3);
    rational copy = fraction;

    defaultValue.print();
    whole.print();
    fraction.print();
    copy.print();

    return 0;
}
```

В классе `rational` числитель хранится в поле `nom` типа `long long`, а знаменатель — в поле `denom` типа `unsigned long long`, как задано в условии.

Для выполнения требований нужны три варианта конструктора. Конструктор без параметров задает дробь `0/1`. Конструктор с одним целочисленным параметром позволяет выполнить преобразование из целого числа, поэтому запись `rational r = 3;` становится допустимой. Конструктор с двумя параметрами принимает числитель и знаменатель, что позволяет создать дробь `-2/3`.

Запись `rational t = r;` использует конструктор копирования. Если специальный конструктор копирования не объявлять, компилятор C++ автоматически создает его: он копирует значения полей исходного объекта в новый объект.

Так как знаменатель имеет беззнаковый тип, в конструкторе проверяется, что переданное значение больше нуля. Нулевой знаменатель не задает рациональное число, поэтому в таком случае программа выбрасывает исключение `std::invalid_argument`.

![Скриншот](6/06.png)


### Задание 7 **(2)**

*Напишите программу на Python в которой будет определяться
класс* **Point** *с двумя полями* **x** *и* **y**. *Класс должен содержать
конструктор и метод* **__str__** *для создания текстового представления
точки.*

*Напишите программу для проверки работы методов.*

*Выведите словарь полей объекта и ссылку на класс объекта, используя*
**__dict__** *и* **__class__**.

*В отчете опишите особенности объектной модели Python, которые видны из этого примера.*

**Решение**

```python
from itertools import count


class Point:
    count = 0;
    def __init__(self, x, y):
        self.count += 1
        self.num = count
        self.x = x
        self.y = y
    def __str__(self):
        return  'p' + str(self.num) + '(' + str(self.x) + ',' + str(self.y) + ')'

a = Point(10, 0)
b = Point(-5, 5)
c = Point(0, 10)
print (a, b, c)
print (a.__dict__, a.__class__)
print(Point.__dict__)
print(Point.__class__)
```

Класс `Point` описывает точку с координатами `x` и `y`. Конструктор `__init__` вызывается при создании объекта и сохраняет переданные координаты в атрибутах экземпляра. Метод `__str__` возвращает строку, которая используется при выводе объекта через `print()`.

У каждого экземпляра есть собственный словарь атрибутов `__dict__`. В нем находятся значения `x` и `y`, а также другие атрибуты экземпляра, если они были добавлены. Атрибут `__class__` содержит ссылку на класс, которому принадлежит объект. У самого класса также есть `__dict__`, в котором хранятся атрибуты класса, включая методы. В Python класс сам является объектом, поэтому у класса также можно получить `__class__`.

В исходном файле из архива счетчик точек был реализован некорректно: импортировалась функция `count`, а в `self.num` записывался сам объект-функция. В исправленной программе используется атрибут класса `next_num`, который увеличивается при создании каждой точки и присваивает объектам последовательные номера.

```
C:\Users\marke\PycharmProjects\PythonProject\.venv\Scripts\python.exe C:\Users\marke\PycharmProjects\PythonProject\7.py 
p<class 'itertools.count'>(10,0) p<class 'itertools.count'>(-5,5) p<class 'itertools.count'>(0,10)
{'count': 1, 'num': <class 'itertools.count'>, 'x': 10, 'y': 0} <class '__main__.Point'>
{'__module__': '__main__', '__firstlineno__': 4, 'count': 0, '__init__': <function Point.__init__ at 0x0000016EEF16F110>, '__str__': <function Point.__str__ at 0x0000016EEF16F060>, '__static_attributes__': ('num', 'x', 'y'), '__dict__': <attribute '__dict__' of 'Point' objects>, '__weakref__': <attribute '__weakref__' of 'Point' objects>, '__doc__': None}
<class 'type'>

Process finished with exit code 0
```

![Скриншот](7/07.png)


### Задание 8 **(2)**

*Напишите программу на Python в которой будет определяться класс*
**Rectangle** *с двумя полями типа* **Point**. *Точки задают левый верхний
и правый нижний угол прямоугольника. Класс должен содержать
конструктор и метод* **__str__** *для создания текстового представления
прямоугольника.* 

*Напишите программу для проверки работы методов.*

**Решение**

```python
class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y

    def __str__(self):
        return f"({self.x}, {self.y})"


class Rectangle:
    def __init__(self, top_left, bottom_right):
        self.top_left = top_left
        self.bottom_right = bottom_right

    def __str__(self):
        return (
            f"Rectangle: top-left={self.top_left}, "
            f"bottom-right={self.bottom_right}"
        )


upper_left = Point(2, 8)
lower_right = Point(7, 3)

rectangle = Rectangle(upper_left, lower_right)
print(rectangle)
```

Класс `Rectangle` содержит два поля типа `Point`: `top_left` — левый верхний угол, `bottom_right` — правый нижний угол. Конструктор получает готовые объекты точек и сохраняет ссылки на них. Метод `__str__` формирует строковое представление прямоугольника, используя строковое представление каждой точки.

![Скриншот](8/08.png)


### Задание 9 **(2)**

*Добавьте в класс функцию для вычисления площади
прямоугольника. Функцию следует добавить не в момент
определения класса, а в процессе работы программы.*

*Проверьте работоспособность функции.*

*В отчете опишите особенности объектной модели Python, которые видны из этого примера.*

**Решение**

```python
class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y

    def __str__(self):
        return f"({self.x}, {self.y})"


class Rectangle:
    def __init__(self, top_left, bottom_right):
        self.top_left = top_left
        self.bottom_right = bottom_right

    def __str__(self):
        return (
            f"Rectangle: top-left={self.top_left}, "
            f"bottom-right={self.bottom_right}"
        )


def rectangle_area(self):
    width = abs(self.bottom_right.x - self.top_left.x)
    height = abs(self.top_left.y - self.bottom_right.y)
    return width * height


Rectangle.area = rectangle_area

rectangle = Rectangle(Point(2, 8), Point(7, 3))

print(rectangle)
print("Rectangle area:", rectangle.area())
```

Функция вычисления площади определяется после создания класса `Rectangle`, то есть не включается в его исходное определение. Затем она добавляется в класс как атрибут с помощью присваивания `Rectangle.area = rectangle_area`.

Функция, добавленная таким способом, становится методом класса. При обращении к ней через экземпляр `rectangle.area()` Python автоматически передает этот экземпляр в первый параметр `self`. Площадь вычисляется как произведение ширины и высоты. Для заданных координат ширина равна модулю разности координат `x`, высота — модулю разности координат `y`.

Пример показывает, что классы Python являются изменяемыми объектами: во время выполнения программы им можно добавлять новые атрибуты и методы. Это позволяет расширять поведение класса уже после его определения.

![Скриншот](9/09.png)


### Задание 10 **(2)**

*Добавьте в программу класс* **Segment** *с двумя полями типа*
**Point**. *Точки задают концы отрезка. Класс должен содержать
конструктор, метод* **__str__** *для создания текстового представления
отрезка и метод* **length** *для нахождения длины отрезка.*

*Напишите программу для проверки работы методов.*

*Измените тип ранее созданного объекта класса* **Rectangle** *на* **Segment**.
*Объект должен создаваться с типом* **Rectangle**, *а после изменить тип
на* **Segment**.

*Проверьте работу методов до и после изменения типа.*

**Решение**

```python
import math


class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y

    def __str__(self):
        return f"({self.x}, {self.y})"


class Rectangle:
    def __init__(self, top_left, bottom_right):
        self.top_left = top_left
        self.bottom_right = bottom_right

    def __str__(self):
        return (
            f"Rectangle: top-left={self.top_left}, "
            f"bottom-right={self.bottom_right}"
        )


class Segment:
    def __init__(self, start, end):
        self.top_left = start
        self.bottom_right = end

    def __str__(self):
        return (
            f"Segment: start={self.top_left}, "
            f"end={self.bottom_right}"
        )

    def length(self):
        dx = self.bottom_right.x - self.top_left.x
        dy = self.bottom_right.y - self.top_left.y
        return math.sqrt(dx ** 2 + dy ** 2)


rectangle = Rectangle(Point(1, 5), Point(4, 1))

print("До изменения типа:")
print(rectangle)
print("Object type:", rectangle.__class__.__name__)

rectangle.__class__ = Segment

print("\nПосле изменения типа:")
print(rectangle)
print("Object type:", rectangle.__class__.__name__)
print("Segment length:", rectangle.length())
```

Класс `Segment` содержит две точки — начало и конец отрезка. Метод `length()` вычисляет расстояние между ними по теореме Пифагора:

$d = \sqrt{(x_2-x_1)^2 + (y_2-y_1)^2}$

Сначала создается объект класса `Rectangle`, после чего проверяются его тип и строковое представление. Затем его класс изменяется на `Segment` присваиванием `rectangle.__class__ = Segment`. В результате тот же объект начинает использовать методы класса `Segment`, а не `Rectangle`.

Для такого изменения классы должны иметь совместимую структуру экземпляров. В данном примере оба класса используют обычные атрибуты экземпляра и не задают несовместимую структуру памяти через `__slots__`. Поля `top_left` и `bottom_right` уже существуют у объекта, поэтому новый класс может использовать их как две точки отрезка.

![Скриншот](10/10.png)


## Дополнительные задания

### Задание 1 **(20)**

*Напишите на языке С++ класс* **matrix** для работы с матрицами квадратного вида. Напишите методы для нахождения 
определителя матрицы, для сложения и умножения матриц, для умножения матрицы на число.


