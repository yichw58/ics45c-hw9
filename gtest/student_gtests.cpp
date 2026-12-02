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
    EXPECT_FALSE(s.contains(0));
    s.insert(-7);
    s.insert(0);
    s.insert(20);

    EXPECT_TRUE(s.contains(20));
    EXPECT_TRUE(s.contains(0));
    EXPECT_TRUE(s.contains(-7));
    EXPECT_FALSE(s.contains(99));
    EXPECT_FALSE(s.contains(-8));
    EXPECT_TRUE(s.contains(20));

    auto it = s.begin();
    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 20);
    ++it;
    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 0);
    ++it;
    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, -7);
    ++it;
    EXPECT_EQ(it, s.end());
}

TEST(SetListTests, DuplicateInsertion) {
    SetList<int> s;
    s.insert(0);
    s.insert(10);
    s.insert(20);
    s.insert(20);
    s.insert(10);
    s.insert(0);
    s.insert(0);

    auto it = s.begin();
    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 20);
    ++it;
    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 10);
    ++it;
    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 0);
    ++it;
    EXPECT_EQ(it, s.end());
}

TEST(SetListTests, InsertReturnsIterator) {
    SetList<int> s;
    auto first = s.insert(0);
    ASSERT_NE(first, s.end());
    EXPECT_EQ(first, s.begin());
    EXPECT_EQ(*first, 0);

    auto second = s.insert(10);
    ASSERT_NE(second, s.end());
    EXPECT_EQ(second, s.begin());
    EXPECT_EQ(*second, 10);
}

TEST(SetListTests, EmptyIterationAndDefaultIterators) {
    SetList<int> s;
    EXPECT_EQ(s.begin(), s.end());

    SetList<int>::iterator first{};
    SetList<int>::iterator second{};
    EXPECT_EQ(first, second);
}

TEST(SetListTests, EmptyRangeConstructor) {
    std::vector<int> values;
    SetList<int> s(values);
    EXPECT_EQ(s.begin(), s.end());
    EXPECT_FALSE(s.contains(0));
}

TEST(SetListTests, RangeConstructor) {
    std::vector<int> values = {30, 10, 20, 30, 10};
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

TEST(SetListTests, StringSet) {
    SetList<std::string> s;
    EXPECT_FALSE(s.contains(""));

    std::string word = "";
    s.insert(word);
    word = "ab";
    s.insert(word);
    word = "ac";
    s.insert(word);
    EXPECT_EQ(word, "ac");
    word = "changed";
    s.insert("ab");
    s.insert("");

    EXPECT_TRUE(s.contains(""));
    EXPECT_TRUE(s.contains("ab"));
    EXPECT_TRUE(s.contains("ac"));
    EXPECT_FALSE(s.contains("a"));
    EXPECT_FALSE(s.contains("abc"));
    EXPECT_FALSE(s.contains("changed"));

    auto it = s.begin();
    ASSERT_NE(it, s.end());
    const auto same = it;
    EXPECT_EQ(*same, "ac");
    EXPECT_EQ(&*same, &*it);
    EXPECT_EQ(it->size(), 2u);
    ++it;
    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, "ab");
    ++it;
    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, "");
    ++it;
    EXPECT_EQ(it, s.end());
}

TEST(SetListTests, RangeConstructorCopiesStrings) {
    std::vector<std::string> values = {"alpha", "beta"};
    SetList<std::string> s(values);
    EXPECT_EQ(values[0], "alpha");
    EXPECT_EQ(values[1], "beta");

    values[0] = "changed";
    values[1] = "changed";
    EXPECT_TRUE(s.contains("alpha"));
    EXPECT_TRUE(s.contains("beta"));
    EXPECT_FALSE(s.contains("changed"));
}

TEST(SetListTests, PreIncrementAndIndependentIterators) {
    SetList<int> s;
    s.insert(10);
    s.insert(20);
    s.insert(30);

    auto it = s.begin();
    auto copy = it;
    ASSERT_NE(it, s.end());
    auto& result = ++it;
    EXPECT_EQ(&result, &it);
    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 20);
    ASSERT_NE(copy, s.end());
    EXPECT_EQ(*copy, 30);
    EXPECT_NE(it, copy);

    ++copy;
    EXPECT_EQ(copy, it);
    ++it;
    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 10);
    ++it;
    EXPECT_EQ(it, s.end());
}

TEST(SetListTests, PostIncrement) {
    SetList<int> s;
    s.insert(10);
    s.insert(20);
    s.insert(30);

    auto it = s.begin();
    ASSERT_NE(it, s.end());
    auto old = it++;
    EXPECT_EQ(old, s.begin());
    ASSERT_NE(old, s.end());
    EXPECT_EQ(*old, 30);
    ASSERT_NE(it, s.end());
    EXPECT_EQ(*it, 20);

    ++old;
    EXPECT_EQ(old, it);
    ASSERT_NE(old, s.end());
    ++old;
    ASSERT_NE(old, s.end());
    EXPECT_EQ(*old, 10);
    EXPECT_EQ(*it, 20);

    auto last = old++;
    EXPECT_EQ(old, s.end());
    ASSERT_NE(last, s.end());
    EXPECT_EQ(*last, 10);
}

TEST(SetListTests, ArrowOperatorAddress) {
    SetList<std::string> s;
    s.insert("apple");
    s.insert("hi");

    auto it = s.begin();

    ASSERT_NE(it, s.end());
    EXPECT_EQ(it.operator->(), &(*it));
    ASSERT_NE(it.operator->(), nullptr);
    EXPECT_EQ(it->length(), 2u);

    ++it;

    ASSERT_NE(it, s.end());
    EXPECT_EQ(it.operator->(), &(*it));
    ASSERT_NE(it.operator->(), nullptr);
    EXPECT_EQ(it->length(), 5u);
}

TEST(SetListTests, DereferenceReturnsReference) {
    SetList<int> s;
    s.insert(10);

    auto it = s.begin();
    ASSERT_NE(it, s.end());

    *it = 50;

    EXPECT_EQ(*s.begin(), 50);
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