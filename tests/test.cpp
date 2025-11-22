#include <gtest/gtest.h>
#include "ForwardList.hpp"
#include "MapMemoryResource.hpp"
#include <string>
#include <vector>
#include <memory>

struct TestStruct {
    int id;
    std::string label;

    bool operator==(const TestStruct& other) const {
        return id == other.id && label == other.label;
    }
};

class ForwardListTest : public ::testing::Test {
protected:
    void SetUp() override {
    }
    
    void TearDown() override {
    }
};

TEST_F(ForwardListTest, InitiallyEmpty) {
    ForwardList<int> list;
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.size(), 0u);
}

TEST_F(ForwardListTest, PushFrontIncreasesSize) {
    ForwardList<int> list;
    list.push_front(10);
    list.push_front(20);

    EXPECT_FALSE(list.empty());
    EXPECT_EQ(list.size(), 2u);
    EXPECT_EQ(list.front(), 20);
    EXPECT_EQ(list.back(), 10);
}

TEST_F(ForwardListTest, PushBackIncreasesSize) {
    ForwardList<int> list;
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    EXPECT_EQ(list.size(), 3u);
    EXPECT_EQ(list.front(), 1);
    EXPECT_EQ(list.back(), 3);
}

TEST_F(ForwardListTest, PopFrontRemovesElement) {
    ForwardList<int> list;
    list.push_back(5);
    list.push_back(6);

    list.pop_front();
    EXPECT_EQ(list.size(), 1u);
    EXPECT_EQ(list.front(), 6);
}

TEST_F(ForwardListTest, IteratorTraversesAllElements) {
    ForwardList<int> list;
    for (int i = 0; i < 5; ++i) {
        list.push_back(i);
    }

    std::vector<int> values;
    for (int value : list) {
        values.push_back(value);
    }

    ASSERT_EQ(values.size(), 5u);
    for (int i = 0; i < 5; ++i) {
        EXPECT_EQ(values[i], i);
    }
}

TEST_F(ForwardListTest, WorksWithStruct) {
    ForwardList<TestStruct> list;
    list.push_back({1, "one"});
    list.push_back({2, "two"});

    auto it = list.begin();
    EXPECT_EQ(it->id, 1);
    EXPECT_EQ(it->label, "one");
    ++it;
    EXPECT_EQ(it->id, 2);
    EXPECT_EQ(it->label, "two");
}

TEST_F(ForwardListTest, UsesCustomAllocator) {
    MapMemoryResource resource;
    std::pmr::polymorphic_allocator<int> alloc(&resource);

    ForwardList<int, std::pmr::polymorphic_allocator<int>> list(alloc);
    list.push_back(42);
    list.push_back(43);

    EXPECT_EQ(list.size(), 2u);
    EXPECT_EQ(list.front(), 42);
    EXPECT_EQ(list.back(), 43);

    auto list_alloc = list.get_allocator();
    EXPECT_EQ(list_alloc.resource(), alloc.resource());
}
