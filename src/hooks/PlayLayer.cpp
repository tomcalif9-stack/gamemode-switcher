#include "enums.hpp"
#include <hooks/PlayLayer.hpp>

using namespace geode::prelude;

namespace switcher {

bool HookPlayLayer::init(GJGameLevel* level, bool useReplay) {
    if (!PlayLayer::init(level, useReplay)) {
        return false;
    }

    // Auto-finish is an explicit Geode setting (default OFF), so users can
    // disable it from the mod's settings page even if a level completes
    // immediately after loading.
    const bool finishOnLoad = Mod::get()->getSettingValue<bool>("finish-level-enabled");
    m_fields->m_finishOnNextLoad = finishOnLoad && !m_isPracticeMode;
    m_fields->m_finishQueued = false;
    m_fields->m_finishTriggered = false;
    m_fields->m_hasRespawnedWithCheckpoint = false;
    return true;
}

void HookPlayLayer::update(float dt) {
    PlayLayer::update(dt);

    // The optional load-time finish is kept separate from the manual button.
    if (m_fields->m_finishOnNextLoad && !m_isPracticeMode) {
        m_fields->m_finishOnNextLoad = false;
        this->levelComplete();
    }
}

void HookPlayLayer::postUpdate(float dt) {
    PlayLayer::postUpdate(dt);

    // Follow the stable QOLMod pattern: wait until the player is active,
    // then request the game's end animation once instead of calling
    // levelComplete() directly from a menu callback.
    if (m_fields->m_finishQueued && m_player1 && m_player1->isRunning()) {
        m_fields->m_finishQueued = false;
        m_fields->m_finishTriggered = true;
        log::info("Instant finish: starting end animation (practice={})", m_isPracticeMode);
        this->playPlatformerEndAnimationToPos(ccp(2, 2), false);
    }
}

void HookPlayLayer::resetLevel() {
    m_fields->m_hasRespawnedWithCheckpoint = false;
    m_fields->m_finishTriggered = false;
    PlayLayer::resetLevel();
}

void HookPlayLayer::loadFromCheckpoint(CheckpointObject* checkpoint) {
    m_fields->m_hasRespawnedWithCheckpoint = true;
    PlayLayer::loadFromCheckpoint(checkpoint);
}

void HookPlayLayer::levelComplete() {
    const bool instantFinish = m_fields->m_finishTriggered;
    m_fields->m_finishTriggered = false;

    // Practice completion follows QOLMod's one-attempt rule: a finish
    // without checkpoint respawns can count as a completion; after a
    // checkpoint, preserve practice mode and do not award a normal clear.
    if (instantFinish && m_isPracticeMode) {
        m_isPracticeMode = m_fields->m_hasRespawnedWithCheckpoint;
        log::info("Instant finish reached levelComplete (checkpoint-used={})", m_fields->m_hasRespawnedWithCheckpoint);
    }

    PlayLayer::levelComplete();
}

int HookPlayLayer::getCurrentPlayerState() {
    if(m_player1->isInNormalMode()) return 0;
    else if(m_player1->m_isShip) return 1;
    else if(m_player1->m_isBall) return 2;
    else if(m_player1->m_isBird) return 3;
    else if(m_player1->m_isDart) return 4;
    else if(m_player1->m_isRobot) return 5;
    else if(m_player1->m_isSpider) return 6;
    else if(m_player1->m_isSwing) return 7;

    return -1;
}

int HookPlayLayer::getCurrentBoostState() {
    float speed = m_player1->m_playerSpeed;

    if(speed == 0.7f) return 0;
    if(speed == 0.9f) return 1;
    if(speed == 1.1f) return 2;
    if(speed == 1.3f) return 3;
    if(speed == 1.6f) return 4;

    return -1;
}

HookPlayLayer* HookPlayLayer::get() {
    return static_cast<HookPlayLayer*>(GameManager::get()->m_playLayer);
}

void HookPlayLayer::performActionsOnPlayer(std::span<Action> actions) {
    for(const auto& action : actions) {
        performActionOnPlayer(action);
    }
}

void HookPlayLayer::performActionOnPlayer(Action action) {
    auto fields = m_fields.self();

    switch(action) {
        using enum Action;
        // 0-7 gamemode actions
        case Cube: {
            m_player1->toggleFlyMode(false, false);
            m_player1->toggleRollMode(false, false);
            m_player1->toggleBirdMode(false, false);
            m_player1->toggleDartMode(false, false);
            m_player1->toggleRobotMode(false, false);
            m_player1->toggleSpiderMode(false, false);
            m_player1->toggleSwingMode(false, false);
            break;
        }
        case Ship: {
            m_player1->toggleFlyMode(true, true);
            break;
        }
        case Ball: {
            m_player1->toggleRollMode(true, true);
            break;
        }
        case Bird: {
            m_player1->toggleBirdMode(true, true);
            break;
        }
        case Dart: {
            m_player1->toggleDartMode(true, true);
            break;
        }
        case Robot: {
            m_player1->toggleRobotMode(true, true);
            break;
        }
        case Spider: {
            m_player1->toggleSpiderMode(true, true);
            break;
        }
        case Swing: {
            m_player1->toggleSwingMode(true, true);
            break;
        }

        case Speed0p5x: {
            m_player1->m_playerSpeed = 0.7f;
            break;
        }
        case Speed1x: {
            m_player1->m_playerSpeed = 0.9f;
            break;
        }
        case Speed2x: {
            m_player1->m_playerSpeed = 1.1f;
            break;
        }
        case Speed3x: {
            m_player1->m_playerSpeed = 1.3f;
            break;
        }
        case Speed4x: {
            m_player1->m_playerSpeed = 1.6f;
            break;
        }

        //13-17 misc
        case PlatformerToggle: {
            // Keep the game layer and player objects in sync. Updating only
            // PlayerObject can leave the layer/input state in normal mode.
            const bool platformer = !m_isPlatformer;
            m_isPlatformer = platformer;
            m_player1->m_isPlatformer = platformer;
            if (m_player2) {
                m_player2->m_isPlatformer = platformer;
            }
#ifdef GEODE_IS_MOBILE
            m_uiLayer->togglePlatformerMode(platformer);
#endif
            break;
        }
        case ScaleToggle: {
            m_player1->togglePlayerScale(m_player1->m_vehicleSize != 0.6f, true);
            break;
        }
        case GravityToggle: {
            m_player1->flipGravity(!m_player1->m_isUpsideDown, true);
            break;
        }
        case ReverseToggle: {
            m_player1->doReversePlayer(!m_player1->m_isGoingLeft);
            break;
        }
        case PortalsToggle: {
            m_fields->m_portalsEnabled = !m_fields->m_portalsEnabled;
            break;
        }

        default:
            break;
    }

    if(static_cast<int>(action) <= 7 && action != Action::None) {
        if (!fields->m_object) {
            auto obj = TeleportPortalObject::create("edit_eGameRotBtn_001.png", true);
            obj->retain();
            obj->m_cameraIsFreeMode = true;
            fields->m_object = obj;
        }
        this->playerWillSwitchMode(m_player1, fields->m_object);
    }
}

}
