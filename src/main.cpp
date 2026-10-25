#include <Geode/Geode.hpp>
#include <Geode/ui/GeodeUI.hpp>
#include <Geode/modify/GameSettingsLayer.hpp>
#include <Geode/modify/MoreOptionsLayer.hpp>
// #include <alphalaneous.alphas_geode_utils/include/ObjectModify.hpp>
#include <UIBuilder.hpp>

#include "Popup.hpp"

using namespace geode::prelude;

class $modify(CalcSettingsLayer, GameSettingsLayer) {

    bool init(GJBaseGameLayer* bgl, int p1) {
        if (!GameSettingsLayer::init(bgl, p1)) return false;
        auto menu = m_mainLayer->getChildByID("audio-offset");
        if (!menu) {
            log::error("Missing the audio offset menu! This is probably bad.");
            return true;
        }
        auto input = typeinfo_cast<CCTextInputNode*>(menu->getChildByID("input"));
        auto btn = Build(CCMenuItemExt::createSpriteExtra(
            ButtonSprite::create("Calc" /* (short for calculator) */, 0x46, 0, 0.6, false, "goldFont.fnt", "GJ_button_04.png", 25.0),
            [this, input](auto) {
                if (!input) return FLAlertLayer::create(
                    "Error",
                    "The audio offset input could not be found. Before reporting as a bug, check if you have another mod that changes the settings menu.",
                    "Ok"
                )->show();
                OffsetCalcPopup::create(input)->show();
            }
        )).scale(.84f)
            .id("offset-calc"_spr)
            .visible(false)
            .pos({150, 31.9})
            .visible(m_page == 7)
            .parent(menu);

        btn->m_baseScale = .84f;
        addObjectToPage(btn, 7); // tab
        addObjectToGroup(btn, 0); // page of tab

        // this thing is bad
        auto slider = menu->getChildByID("slider");
        slider->setScale(0); // it becomes visible again on page switch so uh setvisible isnt an option

        return true;
    }
};

#if defined(GEODE_IS_MACOS) || defined(GEODE_IS_ANDROID)

class $modify(CalcOptionsLayer, MoreOptionsLayer) {
    bool init() {
        if (!MoreOptionsLayer::init()) return false;

        auto btn = Build(CCMenuItemExt::createSpriteExtra(
            ButtonSprite::create("Calc" /* (short for calculator) */, 0x46, 0, 0.6, false, "goldFont.fnt", "GJ_button_04.png", 25.0),
            [this](auto) {
                if (!m_offsetInput) return FLAlertLayer::create(
                    "Error",
                    "The audio offset input could not be found. Before reporting as a bug, check if you have another mod that changes the settings menu.",
                    "Ok"
                )->show();
                OffsetCalcPopup::create(m_offsetInput, true)->show();
            }
        ))
            .id("offset-calc"_spr)
            .visible(false)
            .pos({-40, -105})
            .parent(m_buttonMenu);
        objectsForPage(5)->addObject(btn);

        getChildByIDRecursive("fmod-debug-button")->setPositionY(-105);

        return true;
    }
};

#endif

// class $nodeModify(MySettingCell, SettingCell) {
//     void modify() {
//         if (getID() != "Song Offset (MS)") return;
//         // thanks robtop (i stole- "borrowed" your code)
//         auto spr = ButtonSprite::create("Sync", 0x46, 0, 0.6, false, "goldFont.fnt", "GJ_button_04.png", 25.0);
//         spr->setScale(.75f);
//         auto offsetCalc = CCMenuItemExt::createSpriteExtra(spr, [this](auto btn) {
//             auto gti = static_cast<TextInput*>(this->getChildByIDRecursive("input"));
//             if (!gti) return FLAlertLayer::create("Error", "The audio offset input could not be found.", "Ok")->show();
//             OffsetCalcPopup::create(gti->getInputNode())->show();
//         });
//         offsetCalc->setID("offset-calc");
//         offsetCalc->setPosition({-90.f, 0});
//         this->getChildByID("button-menu")->addChild(offsetCalc);
//     }
// };
