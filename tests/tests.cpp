#include "UniquePtr.hpp"
#include "SharedPtr.hpp"

#include <iostream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>

#define CHECK(expr) do { if (!(expr)) throw std::runtime_error(#expr); } while (false)

struct Object {
    static inline int alive = 0;
    int value;

    explicit Object(int v = 0) : value(v) { ++alive; }
    ~Object() { --alive; }
};

static_assert(!std::is_copy_constructible_v<UniquePtr<int>>);
static_assert(!std::is_copy_assignable_v<UniquePtr<int>>);
static_assert(std::is_move_constructible_v<UniquePtr<int>>);
static_assert(std::is_move_assignable_v<UniquePtr<int>>);

void unique_empty() {
    UniquePtr<int> p;
    UniquePtr<int> q(nullptr);
    CHECK(!p && p.get() == nullptr && !q);
}

void unique_raw() {
    int* raw = new int(5);
    UniquePtr<int> p(raw);
    CHECK(p.get() == raw && *p == 5);
}

void unique_scope() {
    { UniquePtr<Object> p(new Object); CHECK(Object::alive == 1); }
    CHECK(Object::alive == 0);
}

void unique_move() {
    UniquePtr<Object> p(new Object(1));
    UniquePtr<Object> q(std::move(p));
    CHECK(!p && q->value == 1);
    UniquePtr<Object> r(new Object(2));
    r = std::move(q);
    CHECK(!q && r->value == 1 && Object::alive == 1);
    auto& same = r;
    r = std::move(same);
    CHECK(r && Object::alive == 1);
}

void unique_release() {
    UniquePtr<Object> p(new Object);
    Object* raw = p.release();
    CHECK(!p && Object::alive == 1);
    delete raw;
    CHECK(Object::alive == 0);
}

void unique_reset() {
    UniquePtr<Object> p(new Object(1));
    p.reset(new Object(2));
    CHECK(p->value == 2 && Object::alive == 1);
    p.reset();
    CHECK(!p && Object::alive == 0);
}

void unique_swap() {
    UniquePtr<int> a(new int(1)), b(new int(2));
    a.swap(b);
    CHECK(*a == 2 && *b == 1);
}

void unique_operators() {
    UniquePtr<Object> p(new Object(3));
    CHECK(p && (*p).value == 3 && p->value == 3);
    p->value = 4;
    CHECK((*p).value == 4);
}

struct Deleter {
    int* calls;
    void operator()(Object* p) const noexcept {
        ++*calls;
        delete p;
    }
};

void unique_deleter() {
    int first = 0, second = 0;
    {
        UniquePtr<Object, Deleter> a(new Object, Deleter{&first});
        UniquePtr<Object, Deleter> b(new Object, Deleter{&second});
        a.swap(b);
        a.reset();
        CHECK(second == 1 && first == 0);
        a = std::move(b);
        CHECK(!b && a);
    }
    CHECK(first == 1 && second == 1 && Object::alive == 0);
}

void shared_empty() {
    SharedPtr<int> p, q(nullptr);
    SharedPtr<int> copy(p);
    CHECK(!p && p.get() == nullptr && p.use_count() == 0);
    CHECK(!q && !copy && copy.use_count() == 0);
}

void shared_raw() {
    Object* raw = new Object(7);
    SharedPtr<Object> p(raw);
    CHECK(p && p.get() == raw && p.use_count() == 1);
    CHECK((*p).value == 7 && p->value == 7);
}

void shared_copy() {
    SharedPtr<Object> a(new Object(1));
    SharedPtr<Object> b(a);
    CHECK(a.use_count() == 2 && b.use_count() == 2);
    SharedPtr<Object> c(new Object(2));
    c = a;
    CHECK(c.get() == a.get() && a.use_count() == 3);
    CHECK(Object::alive == 1);
    b = a;
    CHECK(a.use_count() == 3);
}

void shared_move() {
    SharedPtr<Object> a(new Object);
    SharedPtr<Object> b(a);
    SharedPtr<Object> c(std::move(b));
    CHECK(!b && b.use_count() == 0 && c.use_count() == 2);
    SharedPtr<Object> d(new Object);
    d = std::move(c);
    CHECK(!c && a.use_count() == 2 && d.use_count() == 2);
    CHECK(Object::alive == 1);
    d = std::move(a);
    CHECK(!a && d.use_count() == 1 && Object::alive == 1);
}

void shared_lifetime() {
    SharedPtr<Object> a;
    {
        SharedPtr<Object> b(new Object);
        a = b;
        CHECK(a.use_count() == 2);
    }
    CHECK(a.use_count() == 1 && Object::alive == 1);
    a.reset();
    CHECK(Object::alive == 0);
}

void shared_reset_swap() {
    SharedPtr<int> a(new int(5)), b(new int(9));
    SharedPtr<int> c(a);
    a.swap(b);
    CHECK(*a == 9 && *b == 5 && b.use_count() == 2);
    c.reset();
    CHECK(!c && c.use_count() == 0 && b.use_count() == 1);
    c.reset();
}

void shared_self_assignment() {
    SharedPtr<int> p(new int(42));
    p = p;
    auto& same = p;
    p = std::move(same);
    CHECK(*p == 42 && p.use_count() == 1);
}

void exception_safety() {
    try {
        UniquePtr<Object> a(new Object);
        SharedPtr<Object> b(new Object);
        SharedPtr<Object> c(b);
        throw std::runtime_error("test exception");
    } catch (const std::runtime_error&) {
        CHECK(Object::alive == 0);
    }
}

int main(int argc, char** argv) {
    const std::pair<const char*, void(*)()> tests[] = {
        {"unique_empty", unique_empty}, {"unique_raw", unique_raw},
        {"unique_scope", unique_scope}, {"unique_move", unique_move},
        {"unique_release", unique_release}, {"unique_reset", unique_reset},
        {"unique_swap", unique_swap}, {"unique_operators", unique_operators},
        {"unique_deleter", unique_deleter}, {"shared_empty", shared_empty},
        {"shared_raw", shared_raw}, {"shared_copy", shared_copy},
        {"shared_move", shared_move}, {"shared_lifetime", shared_lifetime},
        {"shared_reset_swap", shared_reset_swap},
        {"shared_self_assignment", shared_self_assignment},
        {"exception_safety", exception_safety}
    };

    int passed = 0;
    try {
        for (const auto& [name, test] : tests) {
            if (argc > 1 && std::string(argv[1]) != name)
                continue;
            test();
            CHECK(Object::alive == 0);
            std::cout << "[OK] " << name << '\n';
            ++passed;
        }
    } catch (const std::exception& e) {
        std::cerr << "[FAIL] " << e.what() << '\n';
        return 1;
    }
    std::cout << "Passed: " << passed << '\n';
    return passed == 0 ? 1 : 0;
}
