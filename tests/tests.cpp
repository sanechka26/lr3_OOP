#include "../include/square.h"
#include "../include/rectangle.h"
#include "../include/trapezoid.h"
#include <gtest/gtest.h>
#include <vector>

TEST(SquareTest, Area) {
    Square s({{0,0}, {2,0}, {2,2}, {0,2}});
    EXPECT_NEAR(static_cast<double>(s), 4.0, 1e-6);
}


TEST(SquareTest, Center) {
    Square s({{0,0}, {2,0}, {2,2}, {0,2}});
    auto center = s.getCenter();
    EXPECT_NEAR(center.first, 1.0, 1e-6);
    EXPECT_NEAR(center.second, 1.0, 1e-6);
}

TEST(RectangleTest, Area) {
    Rectangle r({{0,0}, {3,0}, {3,1}, {0,1}});
    EXPECT_NEAR(static_cast<double>(r), 3.0, 1e-6);
}

// (a+b)/2 * h
TEST(TrapezoidTest, Area) {
    //a=4 (нижнее), b=2 (верхнее), высота=2 :: площадь = (4+2)/2 * 2 = 6
    Trapezoid t({{0,0}, {4,0}, {3,2}, {1,2}});
    EXPECT_NEAR(static_cast<double>(t), 6.0, 1e-6);
}


TEST(CloneTest, SquareClone) {
    Square s({{0,0}, {1,0}, {1,1}, {0,1}});
    Figure* clone = s.clone();
    EXPECT_NEAR(static_cast<double>(*clone), 1.0, 1e-6);
    EXPECT_TRUE(s == *clone);
    delete clone;
}