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