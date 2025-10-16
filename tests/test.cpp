#include <algorithm>
#include <cctype>
#include <gtest/gtest.h>

#include <fstream>
#include <stdexcept>
#include <string>
#include <string_view>

static constexpr std::string_view tool = "/workspaces/yp-cpp-s8/build/refactor_tool";

template <class T>
inline void hash_combine(std::size_t &seed, const T &v) {
    seed ^= std::hash<T>{}(v) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
}

bool equalsRef(std::string_view test_path, std::string_view ref_path) {
    std::ifstream test_file(test_path.data());
    if (!test_file) {
        throw std::runtime_error("cannot open test file");
    }

    std::ifstream ref_file(ref_path.data());
    if (!ref_file) {
        throw std::runtime_error("cannot open ref file");
    }

    auto sanitize = [](std::string &str) {
        str.erase(std::remove_if(str.begin(), str.end(), [](char c) { return std::iscntrl(c); }), str.end());
    };

    std::string test_line;
    std::string ref_line;

    std::size_t test_hash = 0;
    std::size_t ref_hash = 0;

    while (std::getline(test_file, test_line) && std::getline(ref_file, ref_line)) {
        sanitize(test_line);
        sanitize(ref_line);

        hash_combine(test_hash, test_line);
        hash_combine(ref_hash, ref_line);

        if (test_hash != ref_hash) {
            std::cout << "TEST: " << test_line << '\n' << "REF: " << ref_line << '\n';
            return false;
        }
    }
    if (std::getline(test_file, test_line) || std::getline(ref_file, ref_line)) {
        return false;
    }

    return true;
}

TEST(TestNVDtor, Explicit) {
    std::string_view test_path = "/workspaces/yp-cpp-s8/tests/tests_data/test_nvdtor_explicit.cpp";
    std::string_view ref_path = "/workspaces/yp-cpp-s8/tests/tests_data/test_nvdtor_explicit_ref.cpp";

    std::string cmd = std::string(tool) + " " + std::string(test_path);
    ASSERT_EQ(system(cmd.data()), 0);

    ASSERT_TRUE(equalsRef(test_path, ref_path));
}

TEST(TestNVDtor, Implicit) {
    std::string_view test_path = "/workspaces/yp-cpp-s8/tests/tests_data/test_nvdtor_implicit.cpp";
    std::string_view ref_path = "/workspaces/yp-cpp-s8/tests/tests_data/test_nvdtor_implicit_ref.cpp";

    std::string cmd = std::string(tool) + " " + std::string(test_path);
    ASSERT_EQ(system(cmd.data()), 0);

    ASSERT_TRUE(equalsRef(test_path, ref_path));
}

TEST(TestNVDtor, Chained) {
    std::string_view test_path = "/workspaces/yp-cpp-s8/tests/tests_data/test_nvdtor_chained.cpp";
    std::string_view ref_path = "/workspaces/yp-cpp-s8/tests/tests_data/test_nvdtor_chained_ref.cpp";

    std::string cmd = std::string(tool) + " " + std::string(test_path);
    ASSERT_EQ(system(cmd.data()), 0);

    ASSERT_TRUE(equalsRef(test_path, ref_path));
}

TEST(TestOverride, Simple) {
    std::string_view test_path = "/workspaces/yp-cpp-s8/tests/tests_data/test_override_simple.cpp";
    std::string_view ref_path = "/workspaces/yp-cpp-s8/tests/tests_data/test_override_simple_ref.cpp";

    std::string cmd = std::string(tool) + " " + std::string(test_path);
    ASSERT_EQ(system(cmd.data()), 0);

    ASSERT_TRUE(equalsRef(test_path, ref_path));
}

TEST(TestOverride, Specifiers) {
    std::string_view test_path = "/workspaces/yp-cpp-s8/tests/tests_data/test_override_specifiers.cpp";
    std::string_view ref_path = "/workspaces/yp-cpp-s8/tests/tests_data/test_override_specifiers_ref.cpp";

    std::string cmd = std::string(tool) + " " + std::string(test_path);
    ASSERT_EQ(system(cmd.data()), 0);

    ASSERT_TRUE(equalsRef(test_path, ref_path));
}

TEST(NonRefConstVal, Simple) {
    std::string_view test_path = "/workspaces/yp-cpp-s8/tests/tests_data/test_nrcv_simple.cpp";
    std::string_view ref_path = "/workspaces/yp-cpp-s8/tests/tests_data/test_nrcv_simple_ref.cpp";

    std::string cmd = std::string(tool) + " " + std::string(test_path);
    ASSERT_EQ(system(cmd.data()), 0);

    ASSERT_TRUE(equalsRef(test_path, ref_path));
}

TEST(NonRefConstVal, Auto) {
    std::string_view test_path = "/workspaces/yp-cpp-s8/tests/tests_data/test_nrcv_auto.cpp";
    std::string_view ref_path = "/workspaces/yp-cpp-s8/tests/tests_data/test_nrcv_auto_ref.cpp";

    std::string cmd = std::string(tool) + " " + std::string(test_path);
    ASSERT_EQ(system(cmd.data()), 0);

    ASSERT_TRUE(equalsRef(test_path, ref_path));
}
