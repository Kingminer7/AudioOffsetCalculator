#include <Geode/Geode.hpp>
#include <Geode/modify/GameSettingsLayer.hpp>
#include <Geode/modify/MoreOptionsLayer.hpp>
#include <alphalaneous.alphas_geode_utils/ObjectModify.hpp>
#include <emerald/Emerald.hpp>

#include "Popup.hpp"

using namespace geode::prelude;
using namespace emerald::prelude;

class $modify(CalcSettingsLayer, GameSettingsLayer) {
    void addSpecialContent() {
        GameSettingsLayer::addSpecialContent();
        // node ids are added after this and i dont really feel like hooking create so yeah
        runAction(CallFuncExt::create([this] {
            auto menu = m_mainLayer->getChildByID("audio-offset");
            if (!menu) {
                log::error("Missing the audio offset menu! This is probably bad.");
                return;
            }
            auto input = typeinfo_cast<CCTextInputNode*>(menu->getChildByID("input"));
            auto btn = Make<CCMenuItemSpriteExtra>::createCB(
                ButtonSprite::create("Calc" /* (short for calculator) */, 0x46, 0, 0.6, false, "goldFont.fnt", "GJ_button_04.png", 25.0),
                [this, input](auto) {
                    if (!input) return FLAlertLayer::create(
                        "Error",
                        "The audio offset input could not be found. Before reporting as a bug, check if you have another mod that changes the settings menu.",
                        "Ok"
                    )->show();
                    if (PlayLayer::get()) return FLAlertLayer::create(
                        "Error",
                        "Audio Offset Calculator is disabled in levels because of sound issues. Please exit the level to use it.",
                        "Ok"
                    )->show();
                    OffsetCalcPopup::create(input, RobVibed2209)->show();
                }
            ).scale(.84f)
                .baseScale(.84f)
                .id("offset-calc"_spr)
                .pos({150, 31.9})
                .visible(m_page == 7)
                .parent(menu);

            addObjectToPage(btn, 7); // tab
            addObjectToGroup(btn, 0); // page of tab

            // this thing is bad.
            auto slider = menu->getChildByType<Slider>();
            slider->setScale(0); // it becomes visible again on page switch so uh setvisible isnt an option
        }));
    }
};

// optimized out on windows and ios
#if defined(GEODE_IS_MACOS) || defined(GEODE_IS_ANDROID)

class $modify(CalcOptionsLayer, MoreOptionsLayer) {
    bool init() {
        if (!MoreOptionsLayer::init()) return false;

        auto btn = Make(CCMenuItemExt::createSpriteExtra(
            ButtonSprite::create("Calc" /* (short for calculator) */, 0x46, 0, 0.6, false, "goldFont.fnt", "GJ_button_04.png", 25.0),
            [this](auto) {
                if (!m_offsetInput) return FLAlertLayer::create(
                    "Error",
                    "The audio offset input could not be found. Before reporting as a bug, check if you have another mod that changes the settings menu.",
                    "Ok"
                )->show();
                OffsetCalcPopup::create(m_offsetInput, Standard)->show();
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

class $nodeModify(MySettingCell, SettingCell) {
    void modify() {
        if (getID() != "Song Offset (MS)") return;
        // thanks robtop (i stole- "borrowed" your code)
        auto spr = ButtonSprite::create("Sync", 0x46, 0, 0.6, false, "goldFont.fnt", "GJ_button_04.png", 25.0);
        spr->setScale(.75f);
        auto offsetCalc = CCMenuItemExt::createSpriteExtra(spr, [this](auto btn) {
            auto gti = static_cast<TextInput*>(this->getChildByIDRecursive("input"));
            if (!gti) return FLAlertLayer::create("Error", "The audio offset input could not be found.", "Ok")->show();
            OffsetCalcPopup::create(Standard, gti)->show();
        });
        offsetCalc->setID("offset-calc");
        offsetCalc->setPosition({-90.f, 0});
        this->getChildByID("button-menu")->addChild(offsetCalc);
    }
};

$on_mod(Loaded) {
    ButtonSettingPressedEventV3(Mod::get(), "open-btn").listen([] (auto buttonKey) {
        if (buttonKey == "open") {
            if (CCScene::get()->getChildByType<OffsetCalcPopup>()) {
                FLAlertLayer::create("Sorry!", "Only one instance of the popup can be open at a time.", "Ok")->show();
                return;
            }
            OffsetCalcPopup::create(nullptr, Geode)->show();
        }
    }).leak();

    ButtonSettingPressedEventV3(Mod::get(), "thx").listen([] (auto buttonKey) {
        static std::vector<ThanksPopup::Credit> credits = {
            PlayerCredit{
                .username = "RobTop",
                .accountId = 71,
                .userId = 16,
                .whatFor = "Sound effects from the sound library.",
                .btns = {
                    {"gj_twIcon_001.png", "https://x.com/RobTopGames"},
                    {"homepage.png"_gode, "https://robtopgames.com"}
                }
            },
            PlayerCredit{
                .username = "Italian APK Downloader",
                .accountId = 2352134,
                .userId = 12079683,
                .whatFor = "Created this idea in his 2.11 Android mod menu.",
                .btns = {
                    {"gj_twIcon_001.png", "https://x.com/IAD_Official_"},
                    {"gj_ytIcon_001.png", "https://www.youtube.com/user/italianapkdownloader"}
                }
            },
            PlayerCredit{
                .username = "MysticAxolotl",
                .accountId = 16117243,
                .userId = 159151843,
                .whatFor = "Suggested customizing the number of beats",
                .btns = {
                    {"github.png"_gode, "https://github.com/MysticAx0lotl"}
                }
            },
            PlayerCredit{
                .username = "anasisma02",
                .accountId = -1,
                .userId = -1,
                .whatFor = "PRing the keybind setting (don't know gd profile)",
                .btns = {
                    {"source_generic.png"_gode, "https://codeberg.org/anasisma02"}
                },
                .icon = std::nullopt,
            },
        };
        ThanksPopup::create(Geode, credits)->show();
    }).leak();
}
