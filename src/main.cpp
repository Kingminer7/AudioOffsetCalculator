#include <Geode/Geode.hpp>
#include <Geode/ui/GeodeUI.hpp>
#include <Geode/modify/GameSettingsLayer.hpp>
// #include <alphalaneous.alphas_geode_utils/include/ObjectModify.hpp>
#include "Popup.hpp"

using namespace geode::prelude;

class $modify(CalcOptionsLayer, GameSettingsLayer) {
    struct Fields {
        CCMenuItemSpriteExtra* offsetCalc;
    };

    bool init(GJBaseGameLayer* bgl, int p1) {
        if (!GameSettingsLayer::init(bgl, p1)) return false;
        auto menu = m_mainLayer->getChildByID("audio-offset");
        if (!menu) {
            log::error("Missing the audio offset menu! This is probably bad.");
            return true;
        }
        auto input = typeinfo_cast<CCTextInputNode*>(menu->getChildByID("input"));
        m_fields->offsetCalc = CCMenuItemExt::createSpriteExtra(
            // thanks robtop (i stole- "borrowed" your code)
            ButtonSprite::create("Calc" /* (short for calculator) */, 0x46, 0, 0.6, false, "goldFont.fnt", "GJ_button_04.png", 25.0),
            [this, input](auto) {
                if (!input) return FLAlertLayer::create(
                    "Error",
                    "The audio offset input could not be found. Before reporting as a bug, check if you have another mod that changes the settings menu.",
                    "Ok"
                )->show();
                OffsetCalcPopup::create(input)->show();
            }
        );
        m_fields->offsetCalc->setScale(.84f);
        m_fields->offsetCalc->m_baseScale = .84f;
        m_fields->offsetCalc->setID("offset-calc"_spr);
        m_fields->offsetCalc->setVisible(false);
        m_fields->offsetCalc->setPosition({150, 31.9});

        m_mainLayer->getChildByID("audio-offset")->addChild(m_fields->offsetCalc);
        addObjectToPage(m_fields->offsetCalc, 7); // tab
        addObjectToGroup(m_fields->offsetCalc, 0); // page of tab
        m_fields->offsetCalc->setVisible(m_page == 7);

        return true;
    }
};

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
