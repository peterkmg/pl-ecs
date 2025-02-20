#include <boost/ut.hpp>

#include "TestGameClass.h"

namespace ut = boost::ut;

ut::suite<"TestClass"> some_suite = [] {
  using namespace boost::ut;  // NOLINT(google-build-using-namespace)

  "addition test2"_test = [] {
    should("return 3 when adding 1 and 2") = [&] { expect(TestGameClass::add(1, 3) == 3_i); };
  };
};
