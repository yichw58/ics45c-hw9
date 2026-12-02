// ------------------------- Your tests - student_gtests.cpp ----------------------------- //
// Your own GoogleTest suite for SetList. It is graded: the autograder runs it against a correct
// SetList and against several with one bug each. A test is worth something only when it passes
// on the correct SetList and fails on a broken one, so a test that always fails (or that tests
// nothing) earns nothing.
//
// Two examples are given. Add tests of your own for contains, for inserting a value twice, for
// what insert returns, for iterating, and for a SetList of something other than int.
// --------------------------------------------------------------------------------------- //

#include <gtest/gtest.h>

#include "set_list.hpp"

#include <string>
#include <vector>
#include <sstream>
#include <ranges>

TEST(SetListTests, NewSetContainsNothing) {
    SetList<int> s;
    EXPECT_FALSE(s.contains(1));
}

TEST(SetListTests, InsertedValuesAreFound) {
    SetList<int> s;
    s.insert(4);
    EXPECT_TRUE(s.contains(4));
}

// ADD YOUR TESTS HERE:
TEST(SetListTests, ContainsPresentAndAbsent) {
    SetList<int> s;
    s.insert(10);
    s.insert(20);
    s.insert(30);

    EXPECT_TRUE(s.contains(10));
    EXPECT_TRUE(s.contains(20));
    EXPECT_TRUE(s.contains(30));
    EXPECT_FALSE(s.contains(99));
}

TEST(SetListTests, DuplicateInsertion) {
    SetList<int> s;
    s.insert(10);
    s.insert(10);

    auto it = s.begin();
    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 10);

    ++it;
    EXPECT_EQ(it, s.end());
}

TEST(SetListTests, DuplicateNotAtFront) {
    SetList<int> s;
    s.insert(10);
    s.insert(20);
    s.insert(10);

    auto it = s.begin();

    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 20);

    ++it;
    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 10);

    ++it;
    EXPECT_EQ(it, s.end());
}

TEST(SetListTests, InsertReturnsIterator) {
    SetList<int> s;

    auto it1 = s.insert(10);
    ASSERT_EQ(it1, s.begin());
    ASSERT_NE(it1, s.end());
    EXPECT_EQ(*it1, 10);

    auto it2 = s.insert(20);
    ASSERT_EQ(it2, s.begin());
    ASSERT_NE(it2, s.end());
    EXPECT_EQ(*it2, 20);
}

TEST(SetListTests, EmptyIteration) {
    SetList<int> s;
    EXPECT_EQ(s.begin(), s.end());
}

TEST(SetListTests, NonEmptyIteration) {
    SetList<int> s;
    s.insert(10);
    s.insert(20);
    s.insert(30);

    auto it = s.begin();

    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 30);

    ++it;
    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 20);

    ++it;
    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 10);

    ++it;
    EXPECT_EQ(it, s.end());
}

TEST(SetListTests, StringSet) {
    SetList<std::string> s;

    s.insert("apple");
    s.insert("banana");
    s.insert("apple");

    EXPECT_TRUE(s.contains("apple"));
    EXPECT_TRUE(s.contains("banana"));
    EXPECT_FALSE(s.contains("orange"));

    auto it = s.begin();

    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, "banana");

    ++it;
    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, "apple");

    ++it;
    EXPECT_EQ(it, s.end());
}

TEST(SetListTests, RangeConstructor) {
    std::vector<int> values = {10, 20, 10, 30};
    SetList<int> s(values);

    auto it = s.begin();

    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 30);

    ++it;
    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 20);

    ++it;
    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 10);

    ++it;
    EXPECT_EQ(it, s.end());
}

TEST(SetListTests, PreIncrement) {
    SetList<int> s;
    s.insert(10);
    s.insert(20);

    auto it = s.begin();
    ASSERT_NE(it, s.end());

    auto& result = ++it;

    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 10);
    EXPECT_EQ(&result, &it);

    ++it;
    EXPECT_EQ(it, s.end());
}

TEST(SetListTests, PostIncrement) {
    SetList<int> s;
    s.insert(10);
    s.insert(20);

    auto it = s.begin();
    ASSERT_NE(it, s.end());

    auto old = it++;

    ASSERT_NE(old, s.end());
    ASSERT_NE(it, s.end());

    EXPECT_EQ(*old, 20);
    EXPECT_EQ(*it, 10);
}

TEST(SetListTests, IndependentIterators) {
    SetList<int> s;
    s.insert(10);
    s.insert(20);

    auto it1 = s.begin();
    auto it2 = it1;

    ASSERT_NE(it1, s.end());
    ++it1;

    ASSERT_NE(it1, s.end());
    ASSERT_NE(it2, s.end());

    EXPECT_EQ(*it1, 10);
    EXPECT_EQ(*it2, 20);
    EXPECT_NE(it1, it2);
}

TEST(SetListTests, ArrowOperator) {
    SetList<std::string> s;
    s.insert("apple");

    auto it = s.begin();

    ASSERT_NE(it, s.end());
    EXPECT_EQ(it->length(), 5u);
    EXPECT_EQ(it.operator->(), &(*it));
}


TEST(SetListTests, UnsortedInsertionOrder) {
    SetList<int> s;
    s.insert(30);
    s.insert(10);
    s.insert(20);

    auto it = s.begin();

    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 20);

    ++it;
    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 10);

    ++it;
    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 30);

    ++it;
    EXPECT_EQ(it, s.end());
}

TEST(SetListTests, UnsortedRangeConstructor) {
    std::vector<int> values = {30, 10, 20, 30};
    SetList<int> s(values);

    auto it = s.begin();

    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 20);

    ++it;
    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 10);

    ++it;
    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 30);

    ++it;
    EXPECT_EQ(it, s.end());
}

TEST(SetListTests, SinglePassInputRange) {
    std::istringstream stream("8 3 5 8");
    auto input = std::ranges::istream_view<int>(stream);

    SetList<int> s(input);

    auto it = s.begin();

    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 5);

    ++it;
    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 3);

    ++it;
    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 8);

    ++it;
    EXPECT_EQ(it, s.end());
}

TEST(SetListTests, PostIncrementLastElement) {
    SetList<int> s;
    s.insert(10);

    auto it = s.begin();
    ASSERT_NE(it, s.end());

    auto old = it++;

    EXPECT_EQ(it, s.end());

    ASSERT_NE(old, s.end());
    EXPECT_EQ(*old, 10);
}

TEST(SetListTests, DuplicateInMiddle) {
    SetList<int> s;
    s.insert(30);
    s.insert(10);
    s.insert(20);
    s.insert(10);

    auto it = s.begin();

    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 20);

    ++it;
    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 10);

    ++it;
    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 30);

    ++it;
    EXPECT_EQ(it, s.end());
}

TEST(SetListTests, DereferenceReturnsReference) {
    SetList<int> s;
    s.insert(10);

    auto it = s.begin();
    ASSERT_NE(it, s.end());

    *it = 50;

    EXPECT_EQ(*s.begin(), 50);
}

TEST(SetListTests, DefaultConstructedIterators) {
    SetList<int>::iterator it1;
    SetList<int>::iterator it2;

    EXPECT_EQ(it1, it2);
}