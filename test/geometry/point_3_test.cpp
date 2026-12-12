// Copyright (c) 2021 ICHIRO ITS
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL
// THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
// THE SOFTWARE.

#include <cstring>
#include <new>

#include "../comparison/point_3.hpp"

namespace ksn = keisan;

TEST(Point3Test, InitialValue)
{
  auto point = ksn::Point3(1.0, 3.0, 5.0);

  EXPECT_DOUBLE_EQ(point.x, 1.0);
  EXPECT_DOUBLE_EQ(point.y, 3.0);
  EXPECT_DOUBLE_EQ(point.z, 5.0);
}

TEST(Point3Test, DefaultIsZero)
{
  // garbage under the object shows up if a member is left uninitialized
  alignas(ksn::Point3) unsigned char memory[sizeof(ksn::Point3)];
  std::memset(memory, 0xAB, sizeof(memory));
  auto * point = new (memory) ksn::Point3();

  EXPECT_POINT3_EQ(*point, ksn::Point3(0.0, 0.0, 0.0));
}

TEST(Point3Test, ZeroValue)
{
  auto point = ksn::Point3::zero();

  EXPECT_POINT3_EQ(point, ksn::Point3(0.0, 0.0, 0.0));
}

TEST(Point3Test, ComparisonOperation)
{
  auto a = ksn::Point3(5.0, 4.0, 3.0);
  auto b = a;

  EXPECT_TRUE(a == b);
  ASSERT_FALSE(a != b);

  a.x = 10.0;

  EXPECT_FALSE(a == b);
  ASSERT_TRUE(a != b);
}

TEST(Point3Test, SelfPointOperator)
{
  auto a = ksn::Point3(5.0, 4.0, 3.0);
  auto b = ksn::Point3(1.0, 3.0, 5.0);

  a = b;
  ASSERT_POINT3_EQ(a, ksn::Point3(1.0, 3.0, 5.0));

  a += b;
  ASSERT_POINT3_EQ(a, ksn::Point3(2.0, 6.0, 10.0));

  a -= b;
  ASSERT_POINT3_EQ(a, ksn::Point3(1.0, 3.0, 5.0));
}

TEST(Point3Test, SelfValueOperator)
{
  auto point = ksn::Point3(1.0, 3.0, 5.0);

  point += 2.0;
  ASSERT_POINT3_EQ(point, ksn::Point3(3.0, 5.0, 7.0));

  point -= 6.0;
  ASSERT_POINT3_EQ(point, ksn::Point3(-3.0, -1.0, 1.0));

  point *= 3.0;
  ASSERT_POINT3_EQ(point, ksn::Point3(-9.0, -3.0, 3.0));

  point /= 2.0;
  ASSERT_POINT3_EQ(point, ksn::Point3(-4.5, -1.5, 1.5));
}

TEST(Point3Test, PointOperator)
{
  auto a = ksn::Point3(1.0, 3.0, 5.0);
  auto b = ksn::Point3(2.0, 5.0, 10.0);

  EXPECT_POINT3_EQ(a + b, ksn::Point3(3.0, 8.0, 15.0));
  EXPECT_POINT3_EQ(a - b, ksn::Point3(-1.0, -2.0, -5.0));
}

TEST(Point3Test, ValueOperator)
{
  auto point = ksn::Point3(1.0, 3.0, 5.0);

  EXPECT_POINT3_EQ(point + 5.0, ksn::Point3(6.0, 8.0, 10.0));
  EXPECT_POINT3_EQ(point - 4.0, ksn::Point3(-3.0, -1.0, 1.0));
  EXPECT_POINT3_EQ(point * 3.0, ksn::Point3(3.0, 9.0, 15.0));
  EXPECT_POINT3_EQ(3.0 * point, ksn::Point3(3.0, 9.0, 15.0));
  EXPECT_POINT3_EQ(point / 2.0, ksn::Point3(0.5, 1.5, 2.5));
}

TEST(Point3Test, NegationOperator)
{
  auto point = ksn::Point3(1.0, 3.0, 5.0);
  EXPECT_POINT3_EQ(-point, ksn::Point3(-1.0, -3.0, -5.0));
}

TEST(Point3Test, Magnitude)
{
  auto point = ksn::Point3(3.0, 0.0, 4.0);
  EXPECT_DOUBLE_EQ(point.magnitude(), 5.0);
}

TEST(Point3Test, Normalize)
{
  auto point = ksn::Point3(3.0, 0.0, 4.0);
  EXPECT_POINT3_EQ(point.normalize(), ksn::Point3(0.6, 0.0, 0.8));
}

TEST(Point3Test, DotProduct)
{
  auto a = ksn::Point3(4.0, 3.0, 2.0);
  auto b = ksn::Point3(3.0, 4.0, 5.0);

  EXPECT_DOUBLE_EQ(a.dot(b), 34.0);
}

TEST(Point3Test, CrossProduct)
{
  auto a = ksn::Point3(4.0, 3.0, 2.0);
  auto b = ksn::Point3(3.0, 4.0, 5.0);

  EXPECT_POINT3_EQ(a.cross(b), ksn::Point3(7.0, -14.0, 7.0));
}
