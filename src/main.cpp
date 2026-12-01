
#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <chrono>
#include <array>
#include <algorithm>

using namespace geode::prelude;

namespace {
    using Clock = std::chrono::steady_clock;
    std::array<Clock::time_point, 2> lastClick = {
        Clock::time_point::min(),
        Clock::time_point::min()
    };
}

class $modify(NoExtraClicks, GJBaseGameLayer) {
    void handleButton(bool down, int button, bool player1) {
        if (!down || button != 1 ||
            !Mod::get()->getSettingValue<bool>("enabled")) {
            return GJBaseGameLayer::handleButton(down, button, player1);
        }

        int ms = std::clamp(
            Mod::get()->getSettingValue<int>("window-ms"), 0, 500
        );

        auto now = Clock::now();
        auto& last = lastClick[player1 ? 0 : 1];

        if (last != Clock::time_point::min() &&
            now - last < std::chrono::milliseconds(ms)) {
            return;
        }

        last = now;
        GJBaseGameLayer::handleButton(down, button, player1);
    }
};
