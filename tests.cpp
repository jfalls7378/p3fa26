// tests.cpp -- your own tests for HashMap and TreeMap.
//
// Name:
// SDSU ID:
//
// Build and run with sanitizers:   make test
//
// Write tests for every public function, including edge cases. A few
// examples are provided to show the style. You will be asked about your
// tests in your code defense (for example, "which test would catch a
// missing rotation?").

#include <iostream>
#include <string>

#include "HashMap.h"
#include "TreeMap.h"

// ---- Minimal test harness (no external libraries needed) ----
static int g_checks = 0;
static int g_failures = 0;

#define CHECK(expr)                                                     \
    do {                                                                \
        ++g_checks;                                                     \
        if (!(expr)) {                                                  \
            ++g_failures;                                               \
            std::cerr << "FAIL " << __FILE__ << ":" << __LINE__         \
                      << "  " #expr "\n";                               \
        }                                                               \
    } while (0)

// ---- HashMap tests ----

static void testHashMapEmpty() {
    HashMap<int> m;
    CHECK(m.empty());
    CHECK(m.size() == 0);
    CHECK(!m.contains("anything"));
    CHECK(!m.get("anything").has_value());
}

static void testHashMapPutGet() {
    HashMap<int> m;
    CHECK(m.put("apple", 1));
    CHECK(m.get("apple") == 1);
    CHECK(!m.put("apple", 2));   // replace, not insert
    CHECK(m.get("apple") == 2);
    CHECK(m.size() == 1);
}

// TODO: more HashMap tests (remove, resizing, collisions, many keys, ...)
static void testHashMapCollisions() {
    HashMap<int> m(16);

    CHECK(HashMap<int>::hashString("a") % 16 == HashMap<int>::hashString("q") % 16);

    CHECK(m.put("a", 10));
    CHECK(m.put("q", 20));
    CHECK(m.put("A", 30));

    CHECK(m.size() == 3);
    CHECK(m.get("A") == 30);
    CHECK(m.get("q") == 20);
    CHECK(m.get("a") == 10);
    CHECK(m.longestChain() >= 3);
}
static void testHashMapRemove() {
    HashMap<int> m(16);
    m.put("a", 10);
    m.put("q", 20);
    m.put("A", 30);

    CHECK(m.remove("q"));
    CHECK(m.size() == 2);
    CHECK(m.contains("q"));

    CHECK(m.contains("A"));
    CHECK(m.contains("a"));

    CHECK(m.remove("a"));
    CHECK(m.remove("A"));

    CHECK(m.empty());
    CHECK(m.size() == 0);

    CHECK(!m.remove("missing"));
}

static void testHashMapResize() {
    HashMap<int> m(2);
    std:: size_t originalBuckets = m.bucketCount();

    for (int i = 0; i < 100; i++ ) {
        CHECK(m.put("key" + std::to_string(i), i));
    }

    CHECK(m.size() == 100);
    CHECK(m.bucketCount() > originalBuckets);
    CHECK(m.loadFactor() <= 2.0);

    for (int i = 0; i < 100; i++ ) {
        std::string key = "key" + std::to_string(i);

        CHECK(m.contains(key));
        CHECK(m.get(key).value() == i);
    }
}

static void testHashMapManyKeys() {
    HashMap<int> m;

    for (int i = 0; i < 300; i++ ) {
        CHECK(m.put("item" + std::to_string(i), i*2));
    }
    CHECK(m.size() == 200);
    CHECK(!m.empty());

    for (int i = 0; i < 200; i++ ) {
        std::string key = "item" + std::to_string(i);
        CHECK(m.get(key).value() == i*2);
    }
}
// ---- TreeMap tests ----

static void testTreeMapEmpty() {
    TreeMap<int, int> t;
    CHECK(t.empty());
    CHECK(t.height() == -1);
    CHECK(!t.floorKey(5).has_value());
    CHECK(t.keys().empty());
}

// TODO: more TreeMap tests (ordering, floorKey cases, height bound, ...)
static void testTreeMapPutGet() {
    TreeMap<int, int> t;
    CHECK(t.put(10, 100));
    CHECK(t.put(5,50));
    CHECK(t.put(15,150));

    CHECK(t.size() == 3);
    CHECK(!t.empty());

    CHECK(t.get(10).value() == 100);
    CHECK(t.get(5).value() == 50);
    CHECK(t.get(15).value() == 150);

    CHECK(t.contains(10));
    CHECK(t.contains(5));
    CHECK(t.contains(15));

    CHECK(!t.contains(20));
    CHECK(!t.get(20).has_value());
}
static void testTreeMapReplace() {
    TreeMap<int, int> t;
    t.put(10, 100);
    t.put(5, 50);
    t.put(15, 150);

    int oldHeight = t.height();

    CHECK(!t.put(10, 999));
    CHECK(t.get(10).value() == 999);
    CHECK(t.size() == 3);
    CHECK(t.height() == oldHeight);
}
static void testTreeMapOrdering() {
    TreeMap<int, int> t;
    t.put(40, 400);
    t.put(20, 200);
    t.put(60, 600);
    t.put(10, 100);
    t.put(30, 300);
    t.put(50, 500);
    t.put(70, 700);

    std::vector<int> expected = {
        10, 20, 30, 40, 50, 60, 70
    };

    CHECK(t.keys()==expected);
    CHECK(t.size() == 7);
}
static void testTreeMapFloorKey() {
    TreeMap<int, int> t;

    t.put(10, 100);
    t.put(20, 200);
    t.put(30, 300);
    t.put(40, 400);
    t.put(50, 500);

    CHECK(!t.floorKey(5).has_value());

    CHECK(t.floorKey(10).value() == 10);
    CHECK(t.floorKey(15).value() == 10);
    CHECK(t.floorKey(20).value() == 20);
    CHECK(t.floorKey(25).value() == 20);
    CHECK(t.floorKey(35).value() == 30);
    CHECK(t.floorKey(50).value() == 50);
    CHECK(t.floorKey(100).value() == 50);
}

static void testTreeMapHeight() {
    TreeMap<int, int> t;

    CHECK(t.height() == -1);

    t.put(10, 100);
    CHECK(t.height() == 0);

    t.put(5, 50);
    t.put(15, 150);
    t.put(2, 20);
    t.put(7, 70);
    t.put(12, 120);
    t.put(20, 200);

    CHECK(t.height() >= 0);
    CHECK(t.height() <= 2 * std::log2(t.size()+1));
    CHECK(t.size() == 7);
}

static void testTreeMapManyKeys() {
    TreeMap<int, int> t;

    for (int i = 100; i >= 1; i--) {
        CHECK(t.put(i, i * 10));
    }

    CHECK(t.size() == 100);
    CHECK(t.height() <= 2 * std::log2(t.size()+1));

    std::vector<int> result = t.keys();

    CHECK(result.size() == 100);

    for (int i = 0; i < 100; i++) {
        CHECK(result[i] == i + 1);
        CHECK(t.get(i + 1).value() == (i + 1) * 10);
    }
}


int main() {
    //hash map tests
    testHashMapEmpty();
    testHashMapPutGet();
    testHashMapCollisions();
    testHashMapRemove();
    testHashMapResize();
    testHashMapManyKeys();
    //tree map tests
    testTreeMapEmpty();
    testTreeMapPutGet();
    testTreeMapReplace();
    testTreeMapOrdering();
    testTreeMapFloorKey();
    testTreeMapHeight();
    testTreeMapManyKeys();

    std::cout << (g_checks - g_failures) << " / " << g_checks
              << " checks passed\n";
    return g_failures == 0 ? 0 : 1;
