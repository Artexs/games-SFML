#include "pch.h"
#include "Nag³ówek.h"

//TEST(TestCaseName, TestName) {
//  EXPECT_EQ(1, 1);
//  EXPECT_TRUE(true);
//}

TEST(testowy, TestName1) {
	test t;
  EXPECT_EQ(t.check(0), 0);
}
TEST(testowy, TestName2) {
	test t;
  EXPECT_EQ(t.check(1), 1);
}
TEST(testowy, TestName3) {
	test t;
  EXPECT_EQ(t.check(2), 2);
}
TEST(testowy, TestName4) {
	test t;
  EXPECT_EQ(t.check(3), 3);
}

