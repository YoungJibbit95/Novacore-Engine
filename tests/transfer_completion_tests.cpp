#include "../engine/src/render/vulkan/resources/TransferCompletion.hpp"
#include <cstdlib>
#include <array>
using namespace novacore::render::detail;
int main() {
    using R = TransferResult;
    auto check = [](std::array<R,3> results, R expected, int count) {
        int calls = 0;
        auto result = confirmTransfer([&] { return results.at(calls++); });
        return result == expected && calls == count;
    };
    return check({R::Complete,R::Unconfirmed,R::Unconfirmed},R::Complete,1)
        && check({R::DeviceLost,R::Complete,R::Complete},R::DeviceLost,1)
        && check({R::Unconfirmed,R::Complete,R::DeviceLost},R::Complete,2)
        && check({R::Unconfirmed,R::Unconfirmed,R::DeviceLost},R::DeviceLost,3)
        && check({R::Unconfirmed,R::Unconfirmed,R::Unconfirmed},R::Unconfirmed,3)
        ? EXIT_SUCCESS : EXIT_FAILURE;
}
