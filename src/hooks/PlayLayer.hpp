#pragma once

#include <Geode/modify/PlayLayer.hpp>

#include <enums.hpp>

namespace switcher {

struct HookPlayLayer : geode::Modify<HookPlayLayer, PlayLayer> {
    struct Fields {
        bool m_portalsEnabled = true;
        bool m_finishQueued = false;
        bool m_finishTriggered = false;
        TeleportPortalObject* m_object = nullptr;

        ~Fields() {
            if (m_object) {
                m_object->release();
            }
        }
    };

    bool init(GJGameLevel* level, bool useReplay);
    void update(float dt);
    void postUpdate(float dt);

    int getCurrentPlayerState();
    int getCurrentBoostState();

    void performActionsOnPlayer(std::span<Action> actions);
    inline void performActionOnPlayer(Action action);

    static HookPlayLayer* get();
};

}