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