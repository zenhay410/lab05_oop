#include "include/ForwardList.hpp"
#include "include/MapMemoryResource.hpp"

#include <cassert>
#include <concepts>
#include <memory>
#include <type_traits>
#include <string>
#include <iostream>

struct Person {
    std::string name;
    int age;
    double salary;
    
    Person() : name(""), age(0), salary(0.0) {}
    Person(std::string n, int a, double s) : name(std::move(n)), age(a), salary(s) {}
    
    bool operator==(const Person& other) const {
        return name == other.name && age == other.age && salary == other.salary;
    }
};

int main() {
	MapMemoryResource memory_resource;
	ForwardList<int> list{std::pmr::polymorphic_allocator<int>(&memory_resource)};

	list.push_back(1);
	list.push_back(2);
	list.push_front(0);

	list.pop_front();

	std::cout << "Size: " << list.size() << '\n';

	ForwardList<Person, std::pmr::polymorphic_allocator<Person>> person_list{
		std::pmr::polymorphic_allocator<Person>(&memory_resource)
	};
    
    Person p1("Alice", 30, 50000.0);
    Person p2("Bob", 25, 45000.0);
    Person p3("Charlie", 35, 60000.0);
    
    person_list.push_back(p1);
    person_list.push_back(p2);
    person_list.push_back(p3);

	return 0;
}
