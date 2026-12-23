// Compile with C++20 and the MATLAB external include directory.
// Exercise both converter argument types and the element-wise result type.
#include "../mex_type_utils.h"
#include "../mex_input_getter.h"

#include <deque>
#include <map>
#include <string_view>
#include <utility>
#include <vector>

void conversions(int count, const mxArray** args)
{
    const auto lengths = mxTypes::FromMatlab<std::deque<int>>(count, args, 0, "test", 0,
        [](std::string_view text) { return static_cast<int>(text.size()); });
    const auto numbers = mxTypes::FromMatlab<std::vector<double>>(count, args, 1, "test", 0,
        [](int x) { return static_cast<double>(x); });
    const auto tuple = mxTypes::FromMatlab<std::pair<int, double>>(count, args, 2, "test", 0);

    mxDestroyArray(mxTypes::ToMatlab(lengths));
    mxDestroyArray(mxTypes::ToMatlab(numbers));
    mxDestroyArray(mxTypes::ToMatlab(tuple));
    mxDestroyArray(mxTypes::ToMatlab(std::vector{tuple}));
    mxDestroyArray(mxTypes::ToMatlab(std::map<std::string, int>{{"value", 3}}));
}
