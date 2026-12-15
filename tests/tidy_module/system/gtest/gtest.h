// What the cases of house-test-file take of GoogleTest: its macros of a test,
// each expanded through a second macro as GoogleTest's are, so that what they
// declare comes from a macro within a macro.

#ifndef GTEST_GTEST_H_
#define GTEST_GTEST_H_

namespace testing {

class Test {
 public:
  virtual ~Test() {}
  virtual void TestBody() = 0;
};

template <typename T>
class TestWithParam : public Test {
 public:
  static T GetParam() { return T{}; }
};

template <typename... Ts>
struct Types {};

template <typename T>
struct Values {};

// The values of a parameterized suite from an array, as a table of cases.
template <typename T, unsigned long N>
Values<T> ValuesIn(T const (&/*values*/)[N]) {
  return Values<T>{};
}

}  // namespace testing

#define GTEST_TEST_(suite, name, parent)               \
  class suite##_##name##_Test : public parent {        \
   public:                                             \
    void TestBody() override;                          \
  };                                                   \
  int const suite##_##name##_registered_{0};           \
  void suite##_##name##_Test::TestBody()

#define GTEST_TEST(suite, name) GTEST_TEST_(suite, name, ::testing::Test)
#define TEST(suite, name) GTEST_TEST(suite, name)
#define TEST_F(fixture, name) GTEST_TEST_(fixture, name, fixture)
#define TEST_P(fixture, name) GTEST_TEST_(fixture, name, fixture)

// Its values are used, as GoogleTest's generator uses them.
#define GTEST_INSTANTIATE_(prefix, suite, ...) \
  auto const prefix##_##suite##_instantiated_ = __VA_ARGS__
#define INSTANTIATE_TEST_SUITE_P(prefix, suite, ...) \
  GTEST_INSTANTIATE_(prefix, suite, __VA_ARGS__)
#define INSTANTIATE_TEST_CASE_P(prefix, suite, ...) \
  GTEST_INSTANTIATE_(prefix, suite, __VA_ARGS__)

// A typed suite: the list of its types by a typedef, and each test a class
// template over them, its body a member defined after the macro.
#define TYPED_TEST_SUITE(suite, types) typedef types gtest_type_params_##suite##_
#define TYPED_TEST(suite, name)                          \
  template <typename TypeParam>                          \
  class suite##_##name##_Test : public suite<TypeParam> { \
   public:                                               \
    void TestBody() override;                            \
  };                                                     \
  template <typename TypeParam>                          \
  void suite##_##name##_Test<TypeParam>::TestBody()

#define EXPECT_TRUE(condition) static_cast<void>(condition)
#define EXPECT_EQ(actual, expected) static_cast<void>((actual) == (expected))

#endif  // GTEST_GTEST_H_
