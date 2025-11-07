#include "gtest/gtest.h"
#include "headers/Deque.hpp"

TEST(DequeBasicTest, EmptyDeque)
{
    Deque<int> d;
    EXPECT_EQ(d.size(), 0u);
    EXPECT_TRUE(d.empty());
    EXPECT_TRUE(d.begin() == d.end());
}

TEST(DequeBasicTest, PushFrontBack)
{
    Deque<int> d;
    
    d.push_back(1);
    EXPECT_EQ(d.size(), 1u);
    EXPECT_FALSE(d.empty());
    EXPECT_EQ(d.front(), 1);
    EXPECT_EQ(d.back(), 1);
    
    d.push_front(2);
    EXPECT_EQ(d.size(), 2u);
    EXPECT_EQ(d.front(), 2);
    EXPECT_EQ(d.back(), 1);
    
    d.push_back(3);
    EXPECT_EQ(d.size(), 3u);
    EXPECT_EQ(d.front(), 2);
    EXPECT_EQ(d.back(), 3);
}

TEST(DequeBasicTest, PopFrontBack)
{
    Deque<int> d;
    d.push_back(1);
    d.push_back(2);
    d.push_back(3);
    
    EXPECT_EQ(d.front(), 1);
    EXPECT_EQ(d.back(), 3);
    
    d.pop_front();
    EXPECT_EQ(d.size(), 2u);
    EXPECT_EQ(d.front(), 2);
    EXPECT_EQ(d.back(), 3);
    
    d.pop_back();
    EXPECT_EQ(d.size(), 1u);
    EXPECT_EQ(d.front(), 2);
    EXPECT_EQ(d.back(), 2);
    
    d.pop_front();
    EXPECT_EQ(d.size(), 0u);
    EXPECT_TRUE(d.empty());
}

TEST(DequeBasicTest, ElementAccess)
{
    Deque<int> d;
    d.push_back(1);
    d.push_back(2);
    d.push_back(3);
    
    EXPECT_EQ(d[0], 1);
    EXPECT_EQ(d[1], 2);
    EXPECT_EQ(d[2], 3);
    
    d[1] = 5;
    EXPECT_EQ(d[1], 5);
}

TEST(DequeBasicTest, CopyConstructor)
{
    Deque<int> d1;
    d1.push_back(1);
    d1.push_back(2);
    d1.push_back(3);
    
    Deque<int> d2(d1);
    EXPECT_EQ(d2.size(), 3u);
    EXPECT_EQ(d2[0], 1);
    EXPECT_EQ(d2[1], 2);
    EXPECT_EQ(d2[2], 3);
    
    // Ensure they are independent
    d2[1] = 5;
    EXPECT_EQ(d1[1], 2); // Original should not change
    EXPECT_EQ(d2[1], 5); // Copy should change
}

TEST(DequeBasicTest, AssignmentOperator)
{
    Deque<int> d1;
    d1.push_back(1);
    d1.push_back(2);
    
    Deque<int> d2;
    d2 = d1;
    EXPECT_EQ(d2.size(), 2u);
    EXPECT_EQ(d2[0], 1);
    EXPECT_EQ(d2[1], 2);
    
    // Self-assignment
    d2 = d2;
    EXPECT_EQ(d2.size(), 2u);
    EXPECT_EQ(d2[0], 1);
}

TEST(DequeBasicTest, Resize)
{
    Deque<int> d;
    d.push_back(1);
    d.push_back(2);
    
    d.resize(4, 5);
    EXPECT_EQ(d.size(), 4u);
    EXPECT_EQ(d[0], 1);
    EXPECT_EQ(d[1], 2);
    EXPECT_EQ(d[2], 5);
    EXPECT_EQ(d[3], 5);
    
    d.resize(2);
    EXPECT_EQ(d.size(), 2u);
    EXPECT_EQ(d[0], 1);
    EXPECT_EQ(d[1], 2);
    
    d.resize(0);
    EXPECT_TRUE(d.empty());
}

TEST(DequeBasicTest, Clear)
{
    Deque<int> d;
    d.push_back(1);
    d.push_back(2);
    d.push_back(3);
    
    EXPECT_EQ(d.size(), 3u);
    d.clear();
    EXPECT_EQ(d.size(), 0u);
    EXPECT_TRUE(d.empty());
    EXPECT_TRUE(d.begin() == d.end());
}

TEST(DequeIteratorTest, CopyAndAssign)
{
    Deque<int> d;
    Deque<int>::const_iterator it1 = d.begin();
    Deque<int>::const_iterator it2(it1); 
    EXPECT_TRUE(it1 == it2);

    Deque<int>::const_iterator it3;
    it3 = it1; 
    EXPECT_TRUE(it3 == it1);
}

TEST(DequeIteratorTest, IncrementDecrementOnEmpty)
{
    Deque<int> d;
    Deque<int>::const_iterator it = d.begin();

    // For empty deque, operations should not crash
    Deque<int>::const_iterator it2 = it++;
    EXPECT_TRUE(it2 == d.begin());

    Deque<int>::const_iterator it3 = it--;
    EXPECT_TRUE(it3 == d.begin());
}

TEST(DequeIteratorTest, IteratorTraversal)
{
    Deque<int> d;
    d.push_back(1);
    d.push_back(2);
    d.push_back(3);
    
    Deque<int>::iterator it = d.begin();
    EXPECT_EQ(*it, 1);
    
    ++it;
    EXPECT_EQ(*it, 2);
    
    ++it;
    EXPECT_EQ(*it, 3);
    
    ++it;
    EXPECT_TRUE(it == d.end());
    
    --it;
    EXPECT_EQ(*it, 3);
}

TEST(DequeIteratorTest, ConstIterator)
{
    Deque<int> d;
    d.push_back(1);
    d.push_back(2);
    
    const Deque<int>& const_d = d;
    Deque<int>::const_iterator it = const_d.begin();
    
    EXPECT_EQ(*it, 1);
    ++it;
    EXPECT_EQ(*it, 2);
}

TEST(DequeComparisonTest, Equality)
{
    Deque<int> d1;
    d1.push_back(1);
    d1.push_back(2);
    
    Deque<int> d2;
    d2.push_back(1);
    d2.push_back(2);
    
    Deque<int> d3;
    d3.push_back(1);
    d3.push_back(3);
    
    EXPECT_TRUE(d1 == d2);
    EXPECT_FALSE(d1 == d3);
    EXPECT_TRUE(d1 != d3);
}

TEST(DequeComparisonTest, Relational)
{
    Deque<int> d1;
    d1.push_back(1);
    d1.push_back(2);
    
    Deque<int> d2;
    d2.push_back(1);
    d2.push_back(3);
    
    Deque<int> d3;
    d3.push_back(1);
    d3.push_back(2);
    d3.push_back(3);
    
    EXPECT_TRUE(d1 < d2);
    EXPECT_TRUE(d2 > d1);
    EXPECT_TRUE(d1 <= d2);
    EXPECT_TRUE(d2 >= d1);
    EXPECT_TRUE(d1 <= d1);
    EXPECT_TRUE(d1 >= d1);
}

TEST(DequeReverseIterator, BasicReverseIteration)
{
    Deque<int> d;
    d.push_back(1);
    d.push_back(2);
    d.push_back(3);

    Deque<int>::reverse_iterator rit = d.rbegin();
    EXPECT_EQ(*rit, 3);

    ++rit;
    EXPECT_EQ(*rit, 2);

    ++rit;
    EXPECT_EQ(*rit, 1);

    ++rit;
    EXPECT_TRUE(rit == d.rend());
}

TEST(DequeReverseIterator, ReverseIteratorTraversal)
{
    Deque<int> d;
    d.push_back(1);
    d.push_back(2);
    d.push_back(3);
    d.push_back(4);

    int expected[] = {4, 3, 2, 1};
    int i = 0;

    for (Deque<int>::reverse_iterator rit = d.rbegin(); rit != d.rend(); ++rit) {
        EXPECT_EQ(*rit, expected[i++]);
    }
    EXPECT_EQ(i, 4);
}

TEST(DequeReverseIterator, ConstReverseIterator)
{
    Deque<int> d;
    d.push_back(1);
    d.push_back(2);
    d.push_back(3);

    const Deque<int>& const_d = d;
    Deque<int>::const_reverse_iterator rit = const_d.rbegin();

    EXPECT_EQ(*rit, 3);
    ++rit;
    EXPECT_EQ(*rit, 2);
    ++rit;
    EXPECT_EQ(*rit, 1);
    ++rit;
    EXPECT_TRUE(rit == const_d.rend());
}

TEST(DequeReverseIterator, ReverseIteratorConversion)
{
    Deque<int> d;
    d.push_back(1);
    d.push_back(2);

    Deque<int>::reverse_iterator rit = d.rbegin();
    Deque<int>::const_reverse_iterator crit = rit;

    EXPECT_EQ(*rit, *crit);
    EXPECT_TRUE(rit == crit);
}

TEST(DequeReverseIterator, ReverseIteratorEmpty)
{
    Deque<int> d;

    EXPECT_TRUE(d.rbegin() == d.rend());

    // Operations on empty deque should not crash
    Deque<int>::reverse_iterator rit = d.rbegin();
    Deque<int>::reverse_iterator rit2 = rit++;
    EXPECT_TRUE(rit2 == d.rbegin());
}

TEST(DequeReverseIterator, ReverseIteratorDecrement)
{
    Deque<int> d;
    d.push_back(1);
    d.push_back(2);
    d.push_back(3);

    Deque<int>::reverse_iterator rit = d.rend();
    --rit;
    EXPECT_EQ(*rit, 1);

    --rit;
    EXPECT_EQ(*rit, 2);

    --rit;
    EXPECT_EQ(*rit, 3);
    EXPECT_TRUE(rit == d.rbegin());
}

TEST(DequeReverseIterator, ReverseIteratorArithmetic)
{
    Deque<int> d;
    d.push_back(1);
    d.push_back(2);
    d.push_back(3);
    d.push_back(4);
    d.push_back(5);

    Deque<int>::reverse_iterator rit = d.rbegin();

    rit = rit + 2;
    EXPECT_EQ(*rit, 3);

    rit = rit - 1;
    EXPECT_EQ(*rit, 4);

    rit += 2;
    EXPECT_EQ(*rit, 2);

    rit -= 1;
    EXPECT_EQ(*rit, 3);
}

TEST(DequeReverseIterator, ReverseIteratorComparison)
{
    Deque<int> d;
    d.push_back(1);
    d.push_back(2);
    d.push_back(3);

    Deque<int>::reverse_iterator rit1 = d.rbegin();
    Deque<int>::reverse_iterator rit2 = d.rbegin();
    Deque<int>::reverse_iterator rit3 = rit1 + 1;

    EXPECT_TRUE(rit1 == rit2);
    EXPECT_TRUE(rit1 != rit3);
    EXPECT_TRUE(rit1 < rit3);
    EXPECT_TRUE(rit3 > rit1);
    EXPECT_TRUE(rit1 <= rit2);
    EXPECT_TRUE(rit3 >= rit1);
}

TEST(DequeReverseIterator, MixedIteration)
{
    Deque<int> d;
    d.push_back(1);
    d.push_back(2);
    d.push_back(3);

    // Forward iteration
    int forward_sum = 0;
    for (Deque<int>::iterator it = d.begin(); it != d.end(); ++it) {
        forward_sum += *it;
    }

    // Reverse iteration
    int reverse_sum = 0;
    for (Deque<int>::reverse_iterator rit = d.rbegin(); rit != d.rend(); ++rit) {
        reverse_sum += *rit;
    }

    EXPECT_EQ(forward_sum, 6);
    EXPECT_EQ(reverse_sum, 6);
}

TEST(DequeReverseIterator, ReverseIteratorAccess)
{
    Deque<int> d;
    d.push_back(10);
    d.push_back(20);
    d.push_back(30);

    Deque<int>::reverse_iterator rit = d.rbegin();

    EXPECT_EQ(rit[0], 30);
    EXPECT_EQ(rit[1], 20);
    EXPECT_EQ(rit[2], 10);

    rit[1] = 25;
    EXPECT_EQ(d[1], 25);
}

TEST(DequeInsertTest, InsertMultiple)
{
    Deque<int> d;
    d.push_back(1);
    d.push_back(4);
    
    Deque<int>::iterator it = d.begin() + 1;
    // Օգտագործել size_type version-ը
    d.insert(it, static_cast<Deque<int>::size_type>(2), 3);
    
    EXPECT_EQ(d.size(), 4u);
    EXPECT_EQ(d[0], 1);
    EXPECT_EQ(d[1], 3);
    EXPECT_EQ(d[2], 3);
    EXPECT_EQ(d[3], 4);
}

TEST(DequeInsertTest, InsertRange)
{
    Deque<int> d;
    d.push_back(1);
    d.push_back(5);
    
    int values[] = {2, 3, 4};
    const int count = sizeof(values) / sizeof(values[0]);
    
    Deque<int>::iterator it = d.begin() + 1;
    // Օգտագործել single inserts ցիկլով
    for (int i = count - 1; i >= 0; --i) {
        it = d.insert(it, values[i]);
    }
    
    EXPECT_EQ(d.size(), 5u);
    EXPECT_EQ(d[0], 1);
    EXPECT_EQ(d[1], 2);
    EXPECT_EQ(d[2], 3);
    EXPECT_EQ(d[3], 4);
    EXPECT_EQ(d[4], 5);
}

int
main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
