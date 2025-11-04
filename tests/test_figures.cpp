#include <gtest/gtest.h>
#include <sstream>
#include <cmath>
#include "point.h"
#include "trapezoid.h"
#include "rhombus.h"
#include "pentagon.h"
#include "array.h"



TEST(PentagonTest, AreaAndCenter) {
    Pentagon<double> pent;
    

    std::istringstream input("0 1 0.95 0.31 0.59 -0.81 -0.59 -0.81 -0.95 0.31");
    pent.read(input);
    

    Point<double> center = pent.geometricCenter();
    EXPECT_NEAR(center.x(), 0.0, 1e-6);
    EXPECT_NEAR(center.y(), 0.0, 1e-6);
    

    double area = static_cast<double>(pent);
    EXPECT_GT(area, 0.0);
    

    std::ostringstream output;
    pent.print(output);
    EXPECT_FALSE(output.str().empty());
}

TEST(PointTest, BasicOperations) {
    Point<int> p1(5, 10);
    EXPECT_EQ(p1.x(), 5);
    EXPECT_EQ(p1.y(), 10);
    
    Point<double> p2(3.14, 2.71);
    EXPECT_DOUBLE_EQ(p2.x(), 3.14);
    EXPECT_DOUBLE_EQ(p2.y(), 2.71);
    
 
    Point<int> p3(1, 2);
    Point<int> p4(1, 2);
    Point<int> p5(3, 4);
    EXPECT_TRUE(p3 == p4);
    EXPECT_FALSE(p3 == p5);
}


TEST(ArrayTest, BasicTypes) {
    Array<int> arr;
    

    for (int i = 0; i < 5; ++i) {
        arr.push_back(i * 10);
    }
    
    EXPECT_EQ(arr.size(), 5);
    EXPECT_EQ(arr[0], 0);
    EXPECT_EQ(arr[4], 40);
    

    arr.erase(2);
    EXPECT_EQ(arr.size(), 4);
    EXPECT_EQ(arr[2], 30);
}


TEST(ConceptTest, ScalarTypeSupport) {

    Point<int> p1;
    Point<double> p2;
    Point<float> p3;
    
    Trapezoid<int> t1;
    Trapezoid<double> t2;
    Trapezoid<float> t3;
    
    Rhombus<int> r1;
    Rhombus<double> r2;
    Rhombus<float> r3;
    
    Pentagon<int> pent1;
    Pentagon<double> pent2;
    Pentagon<float> pent3;
    
    SUCCEED();
}