#pragma once

#include <ui/PopupWithCorners.hpp>

namespace switcher {

class AstroPlusPopup : public PopupWithCorners {
public:
    static AstroPlusPopup* create();
    bool init() override;

private:
    void openPlayerEditor();
    void showDestination(const char* title, const char* message);
};

}
