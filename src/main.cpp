
#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/CCKeyboardDispatcher.hpp>

#include <chrono>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>

using namespace geode::prelude;

namespace {
    using Clock = std::chrono::steady_clock;

    struct InputEvent {
        double milliseconds;
        bool pressed;
    };

    std::vector<InputEvent> events;
    Clock::time_point startTime;
    bool recordingStarted = false;

    void recordInput(bool pressed) {
        auto now = Clock::now();

        if (!recordingStarted) {
            startTime = now;
            recordingStarted = true;
        }

        double ms = std::chrono::duration<double, std::milli>(
            now - startTime
        ).count();

        events.push_back({ms, pressed});
    }

    void showReport() {
        std::ostringstream report;

        int presses = 0;
        int releases = 0;

        for (const auto& event : events) {
            if (event.pressed) {
                presses++;
            } else {
                releases++;
            }
        }

        report << "Recorded inputs: " << events.size() << "\n";
        report << "Presses: " << presses << "\n";
        report << "Releases: " << releases << "\n\n";

        report << "Recent input timings:\n";

        if (events.empty()) {
            report << "No inputs recorded yet.";
        } else {
            size_t start = events.size() > 15
                ? events.size() - 15
                : 0;

            for (size_t i = start; i < events.size(); i++) {
                report << (events[i].pressed ? "CLICK" : "RELEASE");
                report << "  ";
                report << std::fixed << std::setprecision(2);
                report << events[i].milliseconds << " ms\n";
            }
        }

        report << "\nThese are measured timings, not";
        report << " early/perfect/late judgments.";

        FLAlertLayer::create(
            "GD Practice Analyzer",
            report.str(),
            "OK"
        )->show();

        events.clear();
        recordingStarted = false;
    }
}

class $modify(AnalyzerPlayer, PlayerObject) {
    void pushButton(PlayerButton button) {
        recordInput(true);
        PlayerObject::pushButton(button);
    }

    bool releaseButton(PlayerButton button) {
        recordInput(false);
        return PlayerObject::releaseButton(button);
    }
};

class $modify(AnalyzerKeyboard, CCKeyboardDispatcher) {
    bool dispatchKeyboardMSG(
        enumKeyCodes key,
        bool isDown,
        bool isRepeat,
        double timestamp
    ) {
        if (key == KEY_F8 && isDown && !isRepeat) {
            showReport();
        }

        return CCKeyboardDispatcher::dispatchKeyboardMSG(
            key,
            isDown,
            isRepeat,
            timestamp
        );
    }
};
