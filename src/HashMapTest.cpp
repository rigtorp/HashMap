// © 2017-2020 Erik Rigtorp <erik@rigtorp.se>
// SPDX-License-Identifier: MIT

#include <algorithm>
#include <array>
#include <iterator>
#include <memory>
#include <ranges>
#include <string>
#include <type_traits>

#include <rigtorp/HashMap.h>

using namespace rigtorp;

static bool ok = true;

#define EXPECT(expr)                                                           \
  ([](bool expect_res) {                                                       \
    if (!expect_res) {                                                         \
      fprintf(stdout, "FAILED %s:%i: %s\n", __FILE__, __LINE__, #expr);        \
    }                                                                          \
    ok = ok && expect_res;                                                     \
  }(static_cast<bool>(expr)))
#define THROWS(expr)                                                           \
  ([&]() {                                                                     \
    try {                                                                      \
      expr;                                                                    \
    } catch (...) {                                                            \
      return true;                                                             \
    }                                                                          \
    return false;                                                              \
  }())

struct Hash {
  size_t operator()(int v) { return static_cast<size_t>(v) * 7; }
  size_t operator()(const std::string &v) {
    return static_cast<size_t>(std::stoi(v)) * 7;
  }
};

struct Equal {
  bool operator()(int lhs, int rhs) { return lhs == rhs; }
  bool operator()(int lhs, const std::string &rhs) {
    return lhs == std::stoi(rhs);
  }
};

int main(int argc, char *argv[]) {
  (void)argc, (void)argv;

  // Correct types
  {
    HashMap<int, int, Hash, Equal> hm(16, 0);
    const auto &chm = hm;

    // Iterators
    static_assert(
        std::is_same<decltype(hm.begin()), decltype(hm)::iterator>::value, "");
    static_assert(std::is_same<decltype(chm.begin()),
                               decltype(hm)::const_iterator>::value,
                  "");
    static_assert(std::is_same<decltype(hm.cbegin()),
                               decltype(hm)::const_iterator>::value,
                  "");
    static_assert(
        std::is_same<decltype(hm.end()), decltype(hm)::iterator>::value, "");
    static_assert(
        std::is_same<decltype(chm.end()), decltype(hm)::const_iterator>::value,
        "");
    static_assert(
        std::is_same<decltype(hm.cend()), decltype(hm)::const_iterator>::value,
        "");

    // Capacity
    static_assert(std::is_same<decltype(hm.empty()), bool>::value, "");
    static_assert(std::is_same<decltype(chm.empty()), bool>::value, "");
    static_assert(std::is_same<decltype(hm.size()), size_t>::value, "");
    static_assert(std::is_same<decltype(chm.size()), size_t>::value, "");
    static_assert(std::is_same<decltype(hm.max_size()), size_t>::value, "");
    static_assert(std::is_same<decltype(chm.max_size()), size_t>::value, "");

    // Modifiers
    const auto &p = std::make_pair(1, 1);
    static_assert(std::is_same<decltype(hm.insert(p)),
                               std::pair<decltype(hm)::iterator, bool>>::value,
                  "");
    static_assert(std::is_same<decltype(hm.insert(std::make_pair(1, 1))),
                               std::pair<decltype(hm)::iterator, bool>>::value,
                  "");
    static_assert(std::is_same<decltype(hm.emplace(1, 1)),
                               std::pair<decltype(hm)::iterator, bool>>::value,
                  "");
    static_assert(std::is_same<decltype(hm.erase(hm.begin())), void>::value,
                  "");
    static_assert(std::is_same<decltype(hm.erase(1)), size_t>::value, "");
    static_assert(std::is_same<decltype(hm.erase("1")), size_t>::value, "");

    // Lookup

    // at()
    static_assert(std::is_same<decltype(hm.at(1)), int &>::value, "");
    static_assert(std::is_same<decltype(hm.at("1")), int &>::value, "");
    static_assert(std::is_same<decltype(chm.at(1)), const int &>::value, "");
    static_assert(std::is_same<decltype(chm.at("1")), const int &>::value, "");

    // operator[]()
    static_assert(std::is_same<decltype(hm[1]), int &>::value, "");

    // count()
    static_assert(std::is_same<decltype(hm.count(1)), size_t>::value, "");
    static_assert(std::is_same<decltype(hm.count("1")), size_t>::value, "");
    static_assert(std::is_same<decltype(chm.count(1)), size_t>::value, "");
    static_assert(std::is_same<decltype(chm.count("1")), size_t>::value, "");

    // find()
    static_assert(
        std::is_same<decltype(hm.find(1)), decltype(hm)::iterator>::value, "");
    static_assert(
        std::is_same<decltype(hm.find("1")), decltype(hm)::iterator>::value,
        "");
    static_assert(std::is_same<decltype(chm.find(1)),
                               decltype(hm)::const_iterator>::value,
                  "");
    static_assert(std::is_same<decltype(chm.find("1")),
                               decltype(hm)::const_iterator>::value,
                  "");

    // Bucket interface

    // bucket_count()
    static_assert(std::is_same<decltype(hm.bucket_count()), size_t>::value, "");
    static_assert(std::is_same<decltype(chm.bucket_count()), size_t>::value,
                  "");

    // max_bucket_count()
    static_assert(std::is_same<decltype(hm.max_bucket_count()), size_t>::value,
                  "");
    static_assert(std::is_same<decltype(chm.max_bucket_count()), size_t>::value,
                  "");

    // Hash policy

    // rehash()
    static_assert(std::is_same<decltype(hm.rehash(1)), void>::value, "");

    // reserve()
    static_assert(std::is_same<decltype(hm.reserve(1)), void>::value, "");

    // Observers

    // hash_function()
    static_assert(
        std::is_same<decltype(hm.hash_function()), decltype(hm)::hasher>::value,
        "");
    static_assert(std::is_same<decltype(chm.hash_function()),
                               decltype(hm)::hasher>::value,
                  "");

    // key_eq()
    static_assert(
        std::is_same<decltype(hm.key_eq()), decltype(hm)::key_equal>::value,
        "");
    static_assert(
        std::is_same<decltype(chm.key_eq()), decltype(hm)::key_equal>::value,
        "");
  }

  // Constructors
  {
    // HashMap(const HashMap&)
    HashMap<int, int> hm(16, 0);
    hm[1] = 1;
    HashMap<int, int> hm2(hm);
    EXPECT(!hm2.empty());
    EXPECT(hm2.size() == 1);
    EXPECT(hm2[1] == 1);
  }

  {
    // HashMap(HashMap&&)
    HashMap<int, int> hm(16, 0);
    hm[1] = 1;
    HashMap<int, int> hm2(std::move(hm));
    EXPECT(!hm2.empty());
    EXPECT(hm2.size() == 1);
    EXPECT(hm2[1] == 1);
  }

  {
    // operator=(const HashMap&)
    HashMap<int, int> hm(16, 0);
    hm[1] = 1;
    HashMap<int, int> hm2(16, 0);
    hm2.operator=(hm);
    EXPECT(!hm2.empty());
    EXPECT(hm2.size() == 1);
    EXPECT(hm2[1] == 1);
  }

  {
    // operator=(HashMap&&)
    HashMap<int, int> hm(16, 0);
    hm[1] = 1;
    HashMap<int, int> hm2(16, 0);
    hm2.operator=(std::move(hm));
    EXPECT(!hm2.empty());
    EXPECT(hm2.size() == 1);
    EXPECT(hm2[1] == 1);
  }

  // Iterators
  {
    HashMap<int, int> hm(16, 0);
    const auto &chm = hm;

    EXPECT(hm.begin() == hm.end());
    EXPECT(chm.begin() == chm.end());
    EXPECT(hm.cbegin() == hm.cend());
    EXPECT(hm.cbegin() == chm.begin());
    EXPECT(hm.cend() == chm.end());

    EXPECT(!(hm.begin() != hm.end()));
    EXPECT(!(chm.begin() != chm.end()));
    EXPECT(!(hm.cbegin() != hm.cend()));
    EXPECT(!(hm.cbegin() != chm.begin()));
    EXPECT(!(hm.cend() != chm.end()));

    const auto cit = hm.begin();
    EXPECT(cit == hm.end());
    EXPECT(!(cit != hm.end()));

    for (int i = 1; i < 100; ++i) {
      hm[i] = i;
    }

    std::array<bool, 100> visited = {};
    for (auto it = hm.begin(); it != hm.end(); ++it) {
      visited[static_cast<size_t>(it->first)] = true;
    }

    for (int i = 1; i < 100; ++i) {
      EXPECT(visited[static_cast<size_t>(i)]);
    }

    // Test for iterator traits
    EXPECT(std::all_of(hm.begin(), hm.end(),
                       [](const auto &item) { return item.second > 0; }));
  }

  // Capacity
  {
    HashMap<int, int> hm(16, 0);
    const auto &chm = hm;
    EXPECT(chm.empty());
    EXPECT(chm.size() == 0);
    EXPECT(chm.max_size() > 0);
    hm[1] = 1;
    EXPECT(!chm.empty());
    EXPECT(chm.size() == 1);
  }

  // Modifiers
  {
    // clear()
    HashMap<int, int> hm(16, 0);
    hm[1] = 1;
    hm.clear();
    EXPECT(hm.empty());
    EXPECT(hm.size() == 0);
    EXPECT(hm.begin() == hm.end());
    EXPECT(hm.cbegin() == hm.cend());
  }

  {
    // insert()
    HashMap<int, int> hm(16, 0);
    auto res = hm.insert({1, 1}); // xvalue
    EXPECT(!hm.empty());
    EXPECT(hm.size() == 1);
    EXPECT(hm.begin() != hm.end());
    EXPECT(hm.cbegin() != hm.cend());
    EXPECT(res.first != hm.end());
    EXPECT(res.first->first == 1);
    EXPECT(res.first->second == 1);
    EXPECT(res.second);
    const auto v = std::make_pair(1, 2);
    auto res2 = hm.insert(v); // rvalue
    EXPECT(hm.size() == 1);
    EXPECT(res2.first == res.first);
    EXPECT(res2.first->first == 1);
    EXPECT(res2.first->second == 1);
    EXPECT(!res2.second);
  }

  {
    // emplace()
    HashMap<int, int> hm(16, 0);
    auto res = hm.emplace(1, 1);
    EXPECT(!hm.empty());
    EXPECT(hm.size() == 1);
    EXPECT(hm.begin() != hm.end());
    EXPECT(hm.cbegin() != hm.cend());
    EXPECT(res.first != hm.end());
    EXPECT(res.first->first == 1);
    EXPECT(res.first->second == 1);
    EXPECT(res.second);
    auto res2 = hm.emplace(1, 2);
    EXPECT(hm.size() == 1);
    EXPECT(res2.first == res.first);
    EXPECT(res2.first->first == 1);
    EXPECT(res2.first->second == 1);
    EXPECT(!res2.second);
  }

  {
    // erase(iterator)
    HashMap<int, int> hm(16, 0);
    auto res = hm.emplace(1, 1);
    hm.erase(res.first);
    EXPECT(hm.empty());
    EXPECT(hm.size() == 0);
    EXPECT(hm.begin() == hm.end());
    EXPECT(hm.cbegin() == hm.cend());
  }

  {
    // erase(const key_type&)
    HashMap<int, int> hm(16, 0);
    EXPECT(hm.erase(1) == 0);
    hm[1] = 1;
    EXPECT(hm.erase(1) == 1);
    EXPECT(hm.empty());
    EXPECT(hm.size() == 0);
    EXPECT(hm.begin() == hm.end());
    EXPECT(hm.cbegin() == hm.cend());
  }

  {
    // template <class K> erase(const K&)
    HashMap<int, int, Hash, Equal> hm(16, 0);
    EXPECT(hm.erase("1") == 0);
    hm[1] = 1;
    EXPECT(hm.erase("1") == 1);
    EXPECT(hm.empty());
    EXPECT(hm.size() == 0);
    EXPECT(hm.begin() == hm.end());
    EXPECT(hm.cbegin() == hm.cend());
  }

  {
    // swap()
    HashMap<int, int> hm1(16, 0), hm2(16, 0);
    hm1[1] = 1;
    hm2.swap(hm1);
    EXPECT(hm1.empty());
    EXPECT(hm1.size() == 0);
    EXPECT(hm2.size() == 1);
    EXPECT(hm2[1] == 1);
    std::swap(hm1, hm2);
    EXPECT(hm1.size() == 1);
    EXPECT(hm1[1] == 1);
    EXPECT(hm2.empty());
    EXPECT(hm2.size() == 0);
  }

  // Lookup
  {
    // at(const key_type&)
    HashMap<int, int> hm(16, 0);
    const auto &chm = hm;
    hm[1] = 1;
    EXPECT(hm.at(1) == 1);
    EXPECT(chm.at(1) == 1);
    hm.at(1) = 2;
    EXPECT(hm.at(1) == 2);
    EXPECT(chm.at(1) == 2);
    EXPECT(THROWS(hm.at(2)));
    EXPECT(THROWS(chm.at(2)));
  }

  {
    // template <class K> at(const K&)
    HashMap<int, int, Hash, Equal> hm(16, 0);
    const auto &chm = hm;
    hm[1] = 1;
    EXPECT(hm.at("1") == 1);
    EXPECT(chm.at("1") == 1);
    hm.at("1") = 2;
    EXPECT(hm.at("1") == 2);
    EXPECT(chm.at("1") == 2);
    EXPECT(THROWS(hm.at("2")));
    EXPECT(THROWS(chm.at("2")));
  }

  {
    // operator[](const key_type&)
    HashMap<int, int> hm(16, 0);
    hm[1] = 1;
    EXPECT(!hm.empty());
    EXPECT(hm.size() == 1);
    EXPECT(hm.begin() != hm.end());
    EXPECT(hm.cbegin() != hm.cend());
    EXPECT(hm[1] == 1);
  }

  {
    // count(const key_type&)
    HashMap<int, int> hm(16, 0);
    const auto &chm = hm;
    hm[1] = 1;
    EXPECT(hm.count(1) == 1);
    EXPECT(hm.count(2) == 0);
    EXPECT(chm.count(1) == 1);
    EXPECT(chm.count(2) == 0);
  }

  {
    // template <class K> count(const K&)
    HashMap<int, int, Hash, Equal> hm(16, 0);
    const auto &chm = hm;
    hm[1] = 1;
    EXPECT(hm.count("1") == 1);
    EXPECT(hm.count("2") == 0);
    EXPECT(chm.count("1") == 1);
    EXPECT(chm.count("2") == 0);
  }

  {
    // find(const key_type&)
    HashMap<int, int> hm(16, 0);
    const auto &chm = hm;
    hm[1] = 1;
    {
      auto it = hm.find(1);
      EXPECT(it != hm.end());
      EXPECT(it->first == 1);
      EXPECT(it->second == 1);
      it = hm.find(2);
      EXPECT(it == hm.end());
    }
    {
      auto it = chm.find(1);
      EXPECT(it != chm.end());
      EXPECT(it->first == 1);
      EXPECT(it->second == 1);
      it = chm.find(2);
      EXPECT(it == chm.end());
    }
  }

  {
    // template <class K> find(const K&)
    HashMap<int, int, Hash, Equal> hm(16, 0);
    const auto &chm = hm;
    hm[1] = 1;
    {
      auto it = hm.find("1");
      EXPECT(it != hm.end());
      EXPECT(it->first == 1);
      EXPECT(it->second == 1);
      it = hm.find("2");
      EXPECT(it == hm.end());
    }
    {
      auto it = chm.find("1");
      EXPECT(it != chm.end());
      EXPECT(it->first == 1);
      EXPECT(it->second == 1);
      it = chm.find("2");
      EXPECT(it == chm.end());
    }
  }

  // Bucket interface
  {
    // Small maps can hold their first element without growing.
    for (size_t requested : {size_t{0}, size_t{1}, size_t{2}}) {
      HashMap<int, int> hm(requested, -1);
      EXPECT(hm.empty());
      EXPECT(hm.bucket_count() == 2);
      EXPECT(hm.find(0) == hm.end());
      hm.emplace(0, 42);
      EXPECT(hm.bucket_count() == 2);
      EXPECT(hm.size() == 1);
      EXPECT(hm.at(0) == 42);
      hm.reserve(1);
      EXPECT(hm.bucket_count() == 2);
      hm.emplace(1, 43);
      EXPECT(hm.bucket_count() == 4);
      EXPECT(hm.at(0) == 42);
      EXPECT(hm.at(1) == 43);
      EXPECT(hm.erase(0) == 1);
      EXPECT(hm.at(1) == 43);
      hm.clear();
      hm.rehash(0);
      EXPECT(hm.empty());
      EXPECT(hm.bucket_count() == 2);
      hm.emplace(0, 44);
      EXPECT(hm.bucket_count() == 2);
      EXPECT(hm.at(0) == 44);
    }
  }

  {
    // Larger requests still round up to the next power of two.
    for (size_t requested :
         {size_t{3}, size_t{4}, size_t{5}, size_t{8}, size_t{9}}) {
      HashMap<int, int> hm(requested, -1);
      const size_t expected = requested <= 4 ? 4 : requested <= 8 ? 8 : 16;
      EXPECT(hm.bucket_count() == expected);
    }
  }

  {
    // bucket_count()
    HashMap<int, int> hm(16, 0);
    const auto &chm = hm;
    EXPECT(hm.bucket_count() == 16);
    EXPECT(chm.bucket_count() == 16);
  }

  {
    // max_bucket_count()
    HashMap<int, int> hm(16, 0);
    const auto &chm = hm;
    EXPECT(hm.max_bucket_count() > 0);
    EXPECT(chm.max_bucket_count() > 0);
  }

  // Hash policy
  {
    HashMap<int, int> hm(2, 0);
    const auto &chm = hm;
    hm.emplace(1, 1);
    hm.emplace(2, 2);
    EXPECT(hm.bucket_count() == 4);
    EXPECT(chm.bucket_count() == 4);
    hm.rehash(2);
    EXPECT(hm.bucket_count() == 4);
    EXPECT(chm.bucket_count() == 4);
    hm.rehash(16);
    EXPECT(hm.bucket_count() == 16);
    EXPECT(chm.bucket_count() == 16);
    hm.reserve(2);
    EXPECT(hm.bucket_count() == 16);
    EXPECT(chm.bucket_count() == 16);
    hm.reserve(16);
    EXPECT(hm.bucket_count() == 32);
    EXPECT(chm.bucket_count() == 32);
  }

  // Empty key throws std::invalid_argument
  {
    HashMap<int, int> hm(16, 0);
    const auto &chm = hm;
    auto throws_invalid_arg = [](auto &&fn) {
      try {
        fn();
      } catch (const std::invalid_argument &) {
        return true;
      } catch (...) {
        return false;
      }
      return false;
    };
    EXPECT(throws_invalid_arg([&]() { hm.insert({0, 1}); }));
    EXPECT(throws_invalid_arg([&]() { hm.emplace(0, 1); }));
    EXPECT(throws_invalid_arg([&]() { hm[0] = 1; }));
    EXPECT(throws_invalid_arg([&]() { hm.find(0); }));
    EXPECT(throws_invalid_arg([&]() { chm.find(0); }));
    EXPECT(throws_invalid_arg([&]() { hm.count(0); }));
    EXPECT(throws_invalid_arg([&]() { hm.at(0); }));
    EXPECT(throws_invalid_arg([&]() { chm.at(0); }));
    EXPECT(throws_invalid_arg([&]() { hm.erase(0); }));
  }

  // C++20 iterator/range concepts, erase(const_iterator), operator[](&&),
  // clear()
  {
    using Map = HashMap<int, int>;
    static_assert(std::forward_iterator<Map::iterator>);
    static_assert(std::forward_iterator<Map::const_iterator>);
    static_assert(std::ranges::forward_range<Map>);
    static_assert(std::ranges::forward_range<const Map>);
    static_assert(std::is_convertible_v<Map::iterator, Map::const_iterator>);
    static_assert(!std::is_convertible_v<Map::const_iterator, Map::iterator>);
    static_assert(std::is_same_v<Map::pointer, Map::value_type *>);
    static_assert(std::is_same_v<Map::const_pointer, const Map::value_type *>);

    Map::iterator default_it;
    Map::iterator default_it2;
    EXPECT(default_it == default_it2);

    Map hm(16, 0);
    EXPECT(default_it == hm.end());
    EXPECT(hm.cbegin() == Map::const_iterator());
    hm[1] = 10;
    hm[2] = 20;
    auto it = hm.begin();
    auto prev = it++;
    EXPECT(prev != it);
    EXPECT(it != hm.end());

    hm.erase(hm.cbegin());
    EXPECT(hm.size() == 1);

    HashMap<std::string, int> sm(16, "");
    std::string k = "hello";
    sm[std::move(k)] = 42;
    EXPECT(sm["hello"] == 42);
  }

  // clear() uses key_equal rather than operator!=
  {
    struct CustomKey {
      int id = 0;
    };
    struct CustomHash {
      size_t operator()(const CustomKey &k) const {
        return std::hash<int>{}(k.id);
      }
    };
    struct CustomEqual {
      bool operator()(const CustomKey &a, const CustomKey &b) const {
        return a.id == b.id;
      }
    };
    HashMap<CustomKey, int, CustomHash, CustomEqual> cm(16, CustomKey{0});
    cm.emplace(CustomKey{1}, 10);
    cm.clear();
    EXPECT(cm.empty());
  }

  // Move-only mapped type (std::unique_ptr) and non-default-constructible key
  {
    struct NonDefaultKey {
      int id;
      explicit NonDefaultKey(int v) : id(v) {}
      bool operator==(const NonDefaultKey &other) const = default;
    };
    struct CollidingHash {
      size_t operator()(const NonDefaultKey &) const { return 1; }
    };

    int alive = 0;
    struct TrackedDeleter {
      int *alive = nullptr;
      void operator()(int *p) const {
        if (p && alive) {
          --(*alive);
        }
        delete p;
      }
    };
    using Ptr = std::unique_ptr<int, TrackedDeleter>;
    auto make_ptr = [&](int v) {
      ++alive;
      return Ptr(new int(v), TrackedDeleter{&alive});
    };

    {
      HashMap<NonDefaultKey, Ptr, CollidingHash> hm(2, NonDefaultKey{0});
      EXPECT(hm.empty());

      // emplace, insert(value_type&&), operator[]
      auto [it1, inserted1] = hm.emplace(NonDefaultKey{1}, make_ptr(10));
      EXPECT(inserted1);
      EXPECT(*it1->second == 10);
      EXPECT(alive == 1);

      // Duplicate key does not overwrite existing value
      auto dup = make_ptr(99);
      auto [it_dup, inserted_dup] =
          hm.emplace(NonDefaultKey{1}, std::move(dup));
      EXPECT(!inserted_dup);
      EXPECT(*it_dup->second == 10);
      EXPECT(dup != nullptr);
      dup.reset();
      EXPECT(alive == 1);

      auto [it2, inserted2] = hm.insert({NonDefaultKey{2}, make_ptr(20)});
      EXPECT(inserted2);
      EXPECT(*it2->second == 20);
      EXPECT(alive == 2);

      hm[NonDefaultKey{3}] = make_ptr(30);
      EXPECT(*hm.at(NonDefaultKey{3}) == 30);
      EXPECT(alive == 3);

      // Force rehash / growth with move-only values
      for (int i = 4; i <= 10; ++i) {
        hm.emplace(NonDefaultKey{i}, make_ptr(i * 10));
      }
      EXPECT(hm.size() == 10);
      EXPECT(alive == 10);
      hm.rehash(64);
      EXPECT(hm.bucket_count() == 64);
      EXPECT(hm.size() == 10);
      EXPECT(alive == 10);
      for (int i = 1; i <= 10; ++i) {
        EXPECT(*hm.at(NonDefaultKey{i}) == i * 10);
      }

      // Erase front of colliding probe chain (exercises backshift move)
      EXPECT(hm.erase(NonDefaultKey{1}) == 1);
      EXPECT(hm.size() == 9);
      EXPECT(alive == 9);
      EXPECT(hm.find(NonDefaultKey{1}) == hm.end());
      for (int i = 2; i <= 10; ++i) {
        EXPECT(*hm.at(NonDefaultKey{i}) == i * 10);
      }

      // Erase tail of colliding probe chain (exercises reset without backshift)
      EXPECT(hm.erase(NonDefaultKey{10}) == 1);
      EXPECT(hm.size() == 8);
      EXPECT(alive == 8);

      // Move-construct and move-assign map
      HashMap<NonDefaultKey, Ptr, CollidingHash> hm2(std::move(hm));
      EXPECT(hm2.size() == 8);
      EXPECT(alive == 8);
      EXPECT(*hm2.at(NonDefaultKey{5}) == 50);

      HashMap<NonDefaultKey, Ptr, CollidingHash> hm3(4, NonDefaultKey{0});
      hm3 = std::move(hm2);
      EXPECT(hm3.size() == 8);
      EXPECT(alive == 8);

      // clear() releases owned resources immediately
      hm3.clear();
      EXPECT(hm3.empty());
      EXPECT(alive == 0);
    }
    EXPECT(alive == 0);
  }

  if (!ok) {
    fprintf(stderr, "FAILED!\n");
  }
  return !ok;
}
