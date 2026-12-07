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