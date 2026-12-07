#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <ui/AstroPlusPopup.hpp>
#include <ui/SwitcherPopup.hpp>

using namespace geode::prelude;

namespace switcher {

AstroPlusPopup* AstroPlusPopup::create() {
    auto ret = new AstroPlusPopup();
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool AstroPlusPopup::init() {
    if (!Popup::init(420.f, 280.f, "geode.loader/GE_square02.png"))
        return false;

    setTitle("ASTROPLUS", "bigFont.fnt");
    addCorners(Corner::Blue, Corner::Dark);

    auto closeSpr = ButtonSprite::create("CLOSE");
    closeSpr->setScale(0.8f);
    setCloseButtonSpr(closeSpr);
    m_closeBtn->setPosition(m_mainLayer->getContentWidth() / 2.f, 18.f);

    // A lightweight animated starfield, built from existing GD font assets.
    // Keep effects deliberately small so the hub stays responsive on mobile.
    for (int i = 0; i < 18; ++i) {
        auto star = CCLabelBMFont::create("*", "bigFont.fnt");
        if (!star) continue;
        star->setScale(0.35f + (i % 3) * 0.12f);
        star->setOpacity(90 + (i % 5) * 25);
        star->setColor(ccc3(130, 190, 255));
        const float x = -190.f + static_cast<float>((i * 73) % 380);
        const float y = -112.f + static_cast<float>((i * 47) % 220);
        star->setPosition(ccp(x, y));
        m_mainLayer->addChild(star, -1);
        star->runAction(CCRepeatForever::create(CCSequence::create(
            CCFadeTo::create(0.7f + (i % 4) * 0.2f, 45),
            CCFadeTo::create(0.7f + (i % 3) * 0.2f, 210),
            nullptr
        )));
    }

    auto sun = CCLabelBMFont::create("ASTRO", "bigFont.fnt");
    if (sun) {
        sun->setColor(ccc3(255, 205, 90));
        sun->setScale(0.8f);
        sun->setPosition(ccp(0.f, 0.f));
        m_mainLayer->addChild(sun, 0);
        sun->runAction(CCRepeatForever::create(CCSequence::create(
            CCScaleTo::create(1.0f, 0.84f),
            CCScaleTo::create(1.0f, 0.76f),
            nullptr
        )));
    }

    auto menu = CCMenu::create();
    menu->setPosition(CCPointZero);
    m_mainLayer->addChild(menu, 2);

    struct Destination {
        const char* label;
        const char* title;
        const char* message;
        float x;
        float y;
        bool playerEditor;
    };

    const Destination destinations[] = {
        { "MERCURY", "Player Editor", "Opening the original player editor.", -135.f, 54.f, true },
        { "VENUS", "Level Editor", "Editor quality-of-life tools are planned for a later AstroPlus update.", -45.f, 54.f, false },
        { "EARTH", "Gauntlets", "A Geometry Dash-style gauntlet navigation panel is planned.", 45.f, 54.f, false },
        { "MARS", "Quests", "A quest and daily menu destination is planned.", 135.f, 54.f, false },
        { "JUPITER", "Astro Settings", "AstroPlus settings are planned for a later update.", -90.f, -34.f, false },
        { "SATURN", "Hyperjump", "Inter-system travel and the animated solar-system navigator are planned.", 90.f, -34.f, false }
    };

    for (int i = 0; i < 6; ++i) {
        auto sprite = ButtonSprite::create(destinations[i].label);
        if (!sprite) continue;
        sprite->setScale(0.68f);
        auto item = CCMenuItemExt::createSpriteExtra(sprite, [this, i, destinations](CCObject*) {
            if (destinations[i].playerEditor) {
                this->onClose(nullptr);
                SwitcherPopup::create()->show();
                return;
            }
            showDestination(destinations[i].title, destinations[i].message);
        });
        item->setPosition(ccp(destinations[i].x, destinations[i].y));
        item->setScale(0.82f);
        item->runAction(CCSequence::create(
            CCDelayTime::create(0.035f * i),
            CCEaseBackOut::create(CCScaleTo::create(0.28f, 1.f)),
            nullptr
        ));
        menu->addChild(item);
    }

    auto hint = CCLabelBMFont::create("SELECT A PLANET  -  KEEP EXPLORING", "bigFont.fnt");
    if (hint) {
        hint->setScale(0.38f);
        hint->setColor(ccc3(155, 190, 235));
        hint->setPosition(ccp(0.f, -88.f));
        m_mainLayer->addChild(hint);
        hint->setOpacity(0);
        hint->runAction(CCFadeIn::create(0.5f));
    }

    m_mainLayer->setOpacity(0);
    m_mainLayer->runAction(CCFadeIn::create(0.22f));
    return true;
}

void AstroPlusPopup::openPlayerEditor() {
    this->onClose(nullptr);
    SwitcherPopup::create()->show();
}

void AstroPlusPopup::showDestination(const char* title, const char* message) {
    FLAlertLayer::create(title, message, "OK")->show();
}

}
