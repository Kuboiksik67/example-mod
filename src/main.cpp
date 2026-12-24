#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(MyMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto btnSprite = CCSprite::createWithSpriteFrameName("GJ_musicIcon_001.png");
        auto btn = CCMenuItemSpriteExtra::create(
            btnSprite,
            this,
            menu_selector(MyMenuLayer::onMashupsButton)
        );

        if (auto menu = this->getChildByID("bottom-menu")) {
            menu->addChild(btn);
            menu->updateLayout();
        }

    
        return true;
    }

    void onMashupsButton(CCObject*) {
        FLAlertLayer::create(
            "Mashupy",
            "Lista mashupow z Discorda pojawi sie tutaj wkrotce.",
            "OK"
        )->show();
    }
};
