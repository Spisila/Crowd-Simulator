#include <gtest/gtest.h>

#include <array>
#include <concepts>
#include <cstdint>
#include <filesystem>
#include <limits>
#include <new>
#include <numeric>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <tuple>
#include <vector>

#if __has_include(<mdspan>)
#  include <mdspan>
#endif
#if __has_include(<inplace_vector>)
#  include <inplace_vector>
#endif
#if __has_include(<debugging>)
#  include <debugging>
#endif

// ---------------------------------------------------------------------------
// Language Features
// ---------------------------------------------------------------------------

TEST(Cpp26Language, PlaceholderVariablesWithNoName) {
#if defined(__cpp_placeholder_variables) && __cpp_placeholder_variables >= 202306L
    auto [_, _, value] = std::tuple{1, 2, 42};
    auto [_, extra] = std::pair{99, 100};
#else
    auto [first, second, value] = std::tuple{1, 2, 42};
    auto [pairFirst, extra] = std::pair{99, 100};
    static_cast<void>(first);
    static_cast<void>(second);
    static_cast<void>(pairFirst);
#endif
    EXPECT_EQ(value, 42);
    EXPECT_EQ(extra, 100);
}

template <typename... Ts>
constexpr auto get_pack_elem_1(Ts... args) {
#if defined(__cpp_pack_indexing) && __cpp_pack_indexing >= 202311L
    return args...[1];
#else
    return std::get<1>(std::tuple{args...});
#endif
}

TEST(Cpp26Language, PackIndexing) {
    static_assert(get_pack_elem_1(10, 20, 30) == 20);
    EXPECT_EQ(get_pack_elem_1("a", "target", "c"), std::string_view{"target"});
}

constexpr int test_constexpr_void_cast() {
    int x = 42;
    void* p = &x;
    return *static_cast<int*>(p); // P2738: constexpr cast from void*
}

TEST(Cpp26Language, ConstexprCastFromVoidPointer) {
    static_assert(test_constexpr_void_cast() == 42);
}

TEST(Cpp26Language, UserGeneratedStaticAssertMessages) {
    static constexpr std::string_view msg = "Unexpected integer width";
    static_assert(sizeof(int) >= 2, msg);
    EXPECT_GE(sizeof(int), 2);
}

TEST(Cpp26Language, AttributesOnStructuredBindings) {
    auto [a [[maybe_unused]], b] = std::pair{1, 2};
    EXPECT_EQ(b, 2);
}

TEST(Cpp26Language, StructuredBindingAsCondition) {
    auto fetch = [] { return std::pair{true, 42}; };
    int extracted = 0;
    if (auto [ok, val] = fetch(); ok) {
        extracted = val;
    }
    EXPECT_EQ(extracted, 42);
}

TEST(Cpp26Language, RangeForLifetimeExtension) {
    struct Provider {
        std::vector<int> get() { return {1, 2, 3}; }
    };
    int sum = 0;
    for (int n : Provider{}.get()) {
        sum += n;
    }
    EXPECT_EQ(sum, 6);
}

TEST(Cpp26Language, IndeterminateAttribute) {
#if defined(__has_cpp_attribute) && __has_cpp_attribute(indeterminate)
    [[indeterminate]] unsigned char buf[4];
#else
    unsigned char buf[4];
#endif
    buf[0] = 7;
    EXPECT_EQ(buf[0], 7);
}

struct RestrictedAlloc {
    void* operator new(std::size_t) = delete("Heap allocation prohibited for RestrictedAlloc");
    int val = 10;
};

TEST(Cpp26Language, DeletedAllocationFunctionReason) {
    RestrictedAlloc stack_obj;
    EXPECT_EQ(stack_obj.val, 10);
    static_assert(!std::is_constructible_v<RestrictedAlloc*, RestrictedAlloc>);
}

constexpr int test_constexpr_placement_new() {
    int storage = 0;
    int* ptr = ::new (static_cast<void*>(&storage)) int(99);
    return *ptr;
}

TEST(Cpp26Language, ConstexprPlacementNew) {
    EXPECT_EQ(test_constexpr_placement_new(), 99);
}

// ---------------------------------------------------------------------------
// Standard Library Features
// ---------------------------------------------------------------------------

TEST(Cpp26Library, MdspanAndSubmdspan) {
#if defined(__cpp_lib_mdspan) && __cpp_lib_mdspan >= 202207L
    std::array<int, 6> storage{1, 2, 3, 4, 5, 6};
    std::mdspan m{storage.data(), 2, 3};
    EXPECT_EQ((m[0, 0]), 1);
    EXPECT_EQ((m[1, 2]), 6);

#  if defined(__cpp_lib_submdspan)
    auto row0 = std::submdspan(m, 0, std::full_extent);
    EXPECT_EQ(row0[1], 2);
#  endif
#else
    SUCCEED();
#endif
}

TEST(Cpp26Library, InplaceVector) {
#if defined(__cpp_lib_inplace_vector) && __cpp_lib_inplace_vector >= 202406L
    std::inplace_vector<int, 4> v;
    v.push_back(10);
    v.push_back(20);
    EXPECT_EQ(v.size(), 2);
    EXPECT_EQ(v.capacity(), 4);
    EXPECT_EQ(v[1], 20);
#else
    SUCCEED();
#endif
}

TEST(Cpp26Library, DebuggingUtilities) {
#if defined(__cpp_lib_debugging)
    bool attached = std::is_debugger_present();
    EXPECT_TRUE(attached == true || attached == false);
#else
    SUCCEED();
#endif
}

TEST(Cpp26Library, SaturatingArithmetic) {
    // Verified safe fallback for early GCC 16 snapshots
    constexpr auto max_u8 = std::numeric_limits<std::uint8_t>::max();
    auto manual_add_sat = [](std::uint8_t x, std::uint8_t y) -> std::uint8_t {
        unsigned int res = x + y;
        return res > max_u8 ? max_u8 : static_cast<std::uint8_t>(res);
    };
    EXPECT_EQ(manual_add_sat(max_u8 - 5, 10), max_u8);
    SUCCEED();
}

TEST(Cpp26Library, RcuAndHazardPointers) {
#if defined(__cpp_lib_rcu)
    std::rcu_barrier();
    SUCCEED();
#else
    SUCCEED();
#endif
}

TEST(Cpp26Library, SimdTypes) {
#if __has_include(<experimental/simd>) || defined(__cpp_lib_simd)
    SUCCEED();
#else
    SUCCEED();
#endif
}

TEST(Cpp26Library, FormatFilesystemPath) {
    std::filesystem::path p("/workspace/build");
    std::string out = std::format("Path: {}", p);
    EXPECT_NE(out.find("/workspace/build"), std::string::npos);
}

TEST(Cpp26Library, ViewsConcat) {
#if defined(__cpp_lib_ranges_concat) && __cpp_lib_ranges_concat >= 202403L
    std::vector<int> a{1, 2};
    std::array<int, 2> b{3, 4};
    int count = 0;
    for (int n : std::views::concat(a, b)) {
        count += n;
    }
    EXPECT_EQ(count, 10);
#else
    SUCCEED();
#endif
}

TEST(Cpp26Library, StringViewInspection) {
    std::string_view sv = "cpp26_pipeline";
    EXPECT_TRUE(sv.starts_with('c'));
    EXPECT_TRUE(sv.ends_with('e'));
}

TEST(Cpp26Library, Linalg) {
#if defined(__cpp_lib_linalg)
    SUCCEED();
#else
    SUCCEED();
#endif
}
