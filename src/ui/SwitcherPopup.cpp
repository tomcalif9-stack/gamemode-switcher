#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <array>
#include <string>
#include <ui/SwitcherPopup.hpp>
#include <hooks/PlayLayer.hpp>

using namespace geode::prelude;

namespace switcher {

class FinishLevelPopup : public PopupWithCorners {
public:
    static FinishLevelPopup* create() {
        auto ret = new FinishLevelPopup();
        if (ret->init()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }

    bool init() override {
        if (!Popup::init(300, 180, "geode.loader/GE_square02.png")) return false;
        setTitle("Finish Level");
        addCorners(Corner::Blue, Corner::Blue);

        auto info = CCLabelBMFont::create("Practice-only instant finish uses the game's end animation", "bigFont.fnt");
        info->setScale(0.36f);
        m_mainLayer->addChildAtPosition(info, Anchor::Center, ccp(0, 48));

        m_menu = CCMenu::create();
        m_mainLayer->addChildAtPosition(m_menu, Anchor::Center, ccp(0, 8));

        // Keep the same menu item alive when its state changes. Removing and
        // recreating a CCMenuItem from inside its own callback can invalidate
        // the item while Cocos is still processing the touch.
        const bool enabled = Mod::get()->getSettingValue<bool>("finish-level-enabled");
        m_toggleButton = CCMenuItemExt::createSpriteExtra(
            ButtonSprite::create(enabled ? "AUTO FINISH: ON" : "AUTO FINISH: OFF"),
            [this](CCObject* sender) {
                const bool newValue = !Mod::get()->getSettingValue<bool>("finish-level-enabled");
                Mod::get()->setSettingValue<bool>("finish-level-enabled", newValue);

                auto item = static_cast<CCMenuItemSpriteExtra*>(sender);
                item->setSprite(ButtonSprite::create(newValue ? "AUTO FINISH: ON" : "AUTO FINISH: OFF"));
                item->updateSprite();
            }
        );
        m_toggleButton->setPosition(0, 35);
        m_menu->addChild(m_toggleButton);

        auto finishNow = CCMenuItemExt::createSpriteExtra(
            ButtonSprite::create("FINISH LEVEL NOW"),
            [this](CCObject*) {
                auto layer = HookPlayLayer::get();
                if (!layer) {
                    log::warn("Finish Now pressed without an active PlayLayer");
                    return;
                }
                if (!layer->m_isPracticeMode) {
                    log::warn("Instant finish is available only in Practice Mode");
                    return;
                }
                if (layer->m_fields->m_finishQueued || layer->m_fields->m_finishTriggered) return;
                layer->m_fields->m_finishQueued = true;
                log::info("Finish Now queued");
                // Close the modal first; PlayLayer::postUpdate starts the
                // game's end animation once the player is active again.
                this->onClose(nullptr);
            }
        );
        finishNow->setPosition(0, -30);
        m_menu->addChild(finishNow);
        m_menu->setTouchEnabled(true);
        return true;
    }

private:
    CCMenu* m_menu = nullptr;
    CCMenuItemSpriteExtra* m_toggleButton = nullptr;
};

class FinishCodePopup : public PopupWithCorners {
public:
    static FinishCodePopup* create() {
        auto ret = new FinishCodePopup();
        if (ret->init()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }

    bool init() override {
        if (!Popup::init(300, 260, "geode.loader/GE_square02.png")) return false;
        setTitle("Enter code");
        addCorners(Corner::Blue, Corner::Blue);

        m_codeLabel = CCLabelBMFont::create("------", "bigFont.fnt");
        m_codeLabel->setScale(0.65f);
        m_mainLayer->addChildAtPosition(m_codeLabel, Anchor::Center, ccp(0, 92));

        m_statusLabel = CCLabelBMFont::create("", "bigFont.fnt");
        m_statusLabel->setScale(0.35f);
        m_mainLayer->addChildAtPosition(m_statusLabel, Anchor::Center, ccp(0, 72));

        addKeyRow({"1", "2", "3"}, 42);
        addKeyRow({"4", "5", "6"}, 7);
        addKeyRow({"7", "8", "9"}, -28);
        addKeyRow({"CLR", "0", "OK"}, -63);
        return true;
    }

private:
    std::string m_code;
    CCLabelBMFont* m_codeLabel = nullptr;
    CCLabelBMFont* m_statusLabel = nullptr;

    void updateCodeLabel() {
        std::string display = m_code;
        while (display.size() < 6) display += "-";
        m_codeLabel->setString(display.c_str());
    }

    void addKeyRow(std::array<std::string, 3> keys, float y) {
        auto row = CCMenu::create();
        row->setLayout(RowLayout::create()->setGap(7.f));

        for (const auto& key : keys) {
            auto sprite = ButtonSprite::create(key.c_str());
            auto item = CCMenuItemExt::createSpriteExtra(sprite, [this, key](CCObject*) {
                if (key == "CLR") {
                    m_code.clear();
                    m_statusLabel->setString("");
                } else if (key == "OK") {
                    if (m_code == "190611") {
                        this->onClose(nullptr);
                        FinishLevelPopup::create()->show();
                        return;
                    }
                    m_code.clear();
                    m_statusLabel->setString("Incorrect code");
                } else if (m_code.size() < 6) {
                    m_code += key;
                    m_statusLabel->setString("");
                }
                updateCodeLabel();
            });
            row->addChild(item);
        }

        row->updateLayout();
        m_mainLayer->addChildAtPosition(row, Anchor::Center, ccp(0, y));
    }
};

SwitcherPopup* SwitcherPopup::create() {
    SwitcherPopup* ret = new SwitcherPopup();
    if(ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}
bool SwitcherPopup::init() {
    if (!Popup::init(400, 280, "geode.loader/GE_square02.png"))
        return false;

    setTitle("Edit Player", "bigFont.fnt");
    addCorners(Corner::Blue, Corner::Blue);

    auto closeSpr = ButtonSprite::create("OK");
    closeSpr->setScale(0.9f);
    setCloseButtonSpr(closeSpr);

    m_closeBtn->setPosition(m_mainLayer->getContentWidth() / 2, 25);

    m_gamemodeMenu = CCMenu::create();
    m_gamemodeMenu->setLayout(RowLayout::create()->setGap(15));
    m_mainLayer->addChildAtPosition(m_gamemodeMenu, Anchor::Center, ccp(0, 60));

    m_speedMenu = CCMenu::create();
    m_speedMenu->setLayout(RowLayout::create()->setGap(15));
    m_mainLayer->addChildAtPosition(m_speedMenu, Anchor::Center, ccp(0, 5));

    m_miscMenu = CCMenu::create();
    m_miscMenu->setLayout(RowLayout::create()->setGap(15));
    m_mainLayer->addChildAtPosition(m_miscMenu, Anchor::Center, ccp(0, -50));

    auto activeLayer = HookPlayLayer::get();
    if (!activeLayer || !activeLayer->m_player1) {
        log::error("SwitcherPopup has no active player");
        return false;
    }
    m_localGamemodeState = activeLayer->getCurrentPlayerState();
    m_localSpeedState = activeLayer->getCurrentBoostState();

    m_gamemodeBtns = {
        createGamemode("gj_iconBtn_on_001.png",   "gj_iconBtn_off_001.png",   0),
        createGamemode("gj_shipBtn_on_001.png",   "gj_shipBtn_off_001.png",   1),
        createGamemode("gj_ballBtn_on_001.png",   "gj_ballBtn_off_001.png",   2),
        createGamemode("gj_birdBtn_on_001.png",   "gj_birdBtn_off_001.png",   3),
        createGamemode("gj_dartBtn_on_001.png",   "gj_dartBtn_off_001.png",   4),
        createGamemode("gj_robotBtn_on_001.png",  "gj_robotBtn_off_001.png",  5),
        createGamemode("gj_spiderBtn_on_001.png", "gj_spiderBtn_off_001.png", 6),
        createGamemode("gj_swingBtn_on_001.png",  "gj_swingBtn_off_001.png",  7)
    };

    m_speedBtns = {
        createSpeed("boost_01_001.png", 8),
        createSpeed("boost_02_001.png", 9),
        createSpeed("boost_03_001.png", 10),
        createSpeed("boost_04_001.png", 11),
        createSpeed("boost_05_001.png", 12)
    };
    
    m_miscBtns = {
        createMiscToggler("platOn.png"_spr,    "platOff.png"_spr,    13),
        createMiscToggler("sizeOn.png"_spr,    "sizeOff.png"_spr,    14),
        createMiscToggler("gravOn.png"_spr,    "gravOff.png"_spr,    15),
        createMiscToggler("reverseOn.png"_spr, "reverseOff.png"_spr, 16)
    };

    for(const auto& btn : m_gamemodeBtns) {
        if(!btn) continue;
        m_gamemodeMenu->addChild(btn);
    }
    m_gamemodeMenu->updateLayout();

    for(const auto& btn : m_speedBtns) {
        if(!btn) continue;
        m_speedMenu->addChild(btn);
    }
    m_speedMenu->updateLayout();

    for(const auto& btn : m_miscBtns) {
        if(!btn) break;
        m_miscMenu->addChild(btn);
    }
    m_miscMenu->updateLayout();

    // Dedicated portal toggle. Apply immediately on tap rather than storing
    // it in m_actions, so it works independently of the popup's close action.
    auto portalMenu = CCMenu::create();
    auto layer = HookPlayLayer::get();
    if (!layer) {
        log::error("SwitcherPopup opened without an active PlayLayer");
        return false;
    }
    const bool portalsEnabled = layer->m_fields->m_portalsEnabled;
    auto portalButton = CCMenuItemExt::createSpriteExtra(
        CCSprite::createWithSpriteFrameName(portalsEnabled ? "portalOn.png"_spr : "portalOff.png"_spr),
        [](CCObject* sender) {
            auto playLayer = HookPlayLayer::get();
            if (!playLayer) return;
            const bool enabled = !playLayer->m_fields->m_portalsEnabled;
            playLayer->m_fields->m_portalsEnabled = enabled;

            auto item = static_cast<CCMenuItemSpriteExtra*>(sender);
            item->setSprite(CCSprite::createWithSpriteFrameName(enabled ? "portalOn.png"_spr : "portalOff.png"_spr));
            item->updateSprite();
            log::info("Portal bypass toggled: {}", enabled ? "OFF" : "ON");
        }
    );
    portalButton->setScale(0.9f);
    portalMenu->addChild(portalButton);
    portalMenu->setTouchEnabled(true);
    m_mainLayer->addChildAtPosition(portalMenu, Anchor::Center, ccp(0, -95.f));

    // Secret menu shortcut: bottom-right lock icon.
    auto lockMenu = CCMenu::create();
    auto lockButton = CCMenuItemExt::createSpriteExtraWithFrameName("GJ_lock_001.png", 0.6f, [](CCObject*) {
        FinishCodePopup::create()->show();
    });
    lockMenu->addChild(lockButton);
    lockMenu->setPosition(m_mainLayer->getContentWidth() - 28.f, 28.f);
    m_mainLayer->addChild(lockMenu);

    return true;
}

void SwitcherPopup::onClose(CCObject* sender) {
    if (auto layer = HookPlayLayer::get()) {
        layer->performActionsOnPlayer(std::span{m_actions});
    } else {
        log::warn("SwitcherPopup closed after PlayLayer was destroyed");
    }
    Popup::onClose(sender);
}

geode::Ref<CCMenuItemSpriteExtra> SwitcherPopup::createGamemode(const char* spriteOn, const char* spriteOff, int action) {
    geode::Ref<CCMenuItemSpriteExtra> ret = CCMenuItemExt::createSpriteExtraWithFrameName(spriteOff, 0.9f, [this](CCObject* sender){
        auto layer = HookPlayLayer::get();
        if (!layer) return;
        const auto action = static_cast<Action>(sender->getTag());
        layer->performActionOnPlayer(action);
        m_localGamemodeState = sender->getTag();
        updateGamemodeButtons();
        log::info("Gamemode button applied action {}", sender->getTag());
    });

    ret->setTag(action);

    auto disabledImage = CCSprite::createWithSpriteFrameName(spriteOn);
    disabledImage->setScale(0.9f);
    
    ret->setDisabledImage(disabledImage);
    ret->setEnabled(action != m_localGamemodeState);

    return ret;
}

geode::Ref<CCMenuItemSpriteExtra> SwitcherPopup::createSpeed(const char* sprite, int action) {
    auto normalImage = CCSprite::createWithSpriteFrameName(sprite);
    normalImage->setScale(0.85f);
    normalImage->setOpacity(150);

    geode::Ref<CCMenuItemSpriteExtra> ret = CCMenuItemExt::createSpriteExtra(normalImage, [this](CCObject* sender){
        auto layer = HookPlayLayer::get();
        if (!layer) return;
        const auto action = static_cast<Action>(sender->getTag());
        layer->performActionOnPlayer(action);
        m_localSpeedState = sender->getTag() - 8;
        updateSpeedButtons();
        log::info("Speed button applied action {}", sender->getTag());
    });

    ret->setTag(action);
    auto disabledImage = CCSprite::createWithSpriteFrameName(sprite);
    disabledImage->setScale(0.85f);

    ret->setDisabledImage(disabledImage);
    ret->setEnabled(action != m_localSpeedState + 8);
    return ret;
}

geode::Ref<CCMenuItemToggler> SwitcherPopup::createMiscToggler(const char* spriteOn, const char* spriteOff, int action) {
    geode::Ref<CCMenuItemToggler> ret = CCMenuItemExt::createTogglerWithFrameName(spriteOn, spriteOff, 0.9f, [this](auto sender){
        auto layer = HookPlayLayer::get();
        if (!layer) return;
        const auto action = static_cast<Action>(sender->getTag());
        layer->performActionOnPlayer(action);
        log::info("Misc button applied action {}", sender->getTag());
    });

    ret->setTag(action);

    auto disabledImage = CCSprite::createWithSpriteFrameName(spriteOn);
    disabledImage->setScale(0.9f);

    ret->toggle(disabledImage);
    switch(action) {
        case 13: ret->toggle(HookPlayLayer::get()->m_player1->m_isPlatformer); break;
        case 14: ret->toggle(HookPlayLayer::get()->m_player1->m_vehicleSize == 0.6f); break;
        case 15: ret->toggle(HookPlayLayer::get()->m_player1->m_isUpsideDown); break;
        case 16: ret->toggle(HookPlayLayer::get()->m_player1->m_isGoingLeft); break;
        case 17: ret->toggle(HookPlayLayer::get()->m_fields->m_portalsEnabled); break;
        default: ret->toggle(false); break;
    }
    return ret;
}

void SwitcherPopup::updateGamemodeButtons() {
    for(const auto& btn : m_gamemodeBtns) {
        btn->setEnabled(btn->getTag() != m_localGamemodeState);
    }
}

void SwitcherPopup::updateSpeedButtons() {
    for(const auto& btn : m_speedBtns) {
        btn->setEnabled(btn->getTag() != m_localSpeedState + 8);
    }
}

}
