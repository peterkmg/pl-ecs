#include <boost/ut.hpp>

#include "TestClass.h"

namespace ut = boost::ut;

ut::suite<"TestClass1"> some_suite1 = [] {
  using namespace boost::ut;  // NOLINT(google-build-using-namespace)

  "addition test1"_test = [] {
    TestClass testClass;

    should("return 3 when adding 1 and 2") = [&] { expect(testClass.add(1, 2) == 3_i); };
  };
};
