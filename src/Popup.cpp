#include "Popup.hpp"

#include <emerald/make/Make.hpp>
#include <emerald/utils/Settings.hpp>
#include <emerald/utils/IDs.hpp>
#include <Geode/ui/GeodeUI.hpp>
#include <Geode/ui/Style.hpp>
#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace emerald;

bool OffsetCalcPopup::init(CCTextInputNode* node, PopupDesign design) {
    switch (design) {
        case PopupDesign::RobTop: {
            if (!Popup::init(240, 160, "GJ_square01.png")) return false;
            break;
        }
        case PopupDesign::RobVibeCoder: {
            if (!Popup::init(240, 160, "GJ_square07.png")) return false;
            Make<NineSlice>::create("GJ_square06.png")
                .id("background-inner")
                .color(80, 87, 105)
                .pos(CCDirector::get()->getWinSize() / 2)
                .with([this](auto node) {
                    if (auto layout = typeinfo_cast<CopySizeLayout*>(m_mainLayer->getLayout())) layout->add(node);
                })
                .parent(m_mainLayer);
            break;
        }
        case PopupDesign::Geode: {
            if (!Popup::init(240, 160, "GE_square01.png"_gode)) return false;
            setCloseButtonSpr(CircleButtonSprite::createWithSpriteFrameName("close.png"_gode, .85f,
                isGeodeTheme(false) ? CircleBaseColor::DarkPurple : CircleBaseColor::Green), .8f);
            break;
        }
    }
    setTitle("Audio Sync Calculator");
    setID("OffsetCalcPopup"_spr);

    m_input = node;

    auto container = Make<CCNode>::create()
        .id("button-container")
        .anchor(.5, .5)
        .size(200, 40)
        .layout(Make<RowLayout>::create().autoScale(false))
        .parentAtPos(m_mainLayer, Anchor::Bottom, {0, 30});

    const char* btnBg = nullptr;
    switch (design) {
        case PopupDesign::RobTop: {
            btnBg = "GJ_button_01.png";
            break;
        }
        case PopupDesign::RobVibeCoder: {
            btnBg = "GJ_button_04.png";
            break;
        }
        case PopupDesign::Geode: {
            btnBg = "GE_button_05.png"_gode;
            break;
        }
    }

    m_startBtn = Make<Button>::createNode(Make<ButtonSprite>::create("Start", 70, 0, 1.f, false, "goldFont.fnt", btnBg, 35.f).cascadeColor(true))
        .setOnActivate([this, node = *container](auto) {
            if (!m_startBtn->isVisible()) return;
            m_startBtn->setVisible(false);
            m_syncBtn->setVisible(true);
            node->updateLayout();

            m_cycles = Mod::get()->getSettingValue<int>("audio-cycles");
            m_presses.clear();
            m_label->setString(fmt::format("{}/{}", m_presses.size(), m_cycles).c_str());

            runAction(CCSequence::create(
                CallFuncExt::create([this] {
                    m_startTime = asp::Instant::now();
                }),
                CCDelayTime::create(0.75f),
                CCRepeat::create(CCSequence::create(
                    CallFuncExt::create([this] {
                        m_current++;
                        FMODAudioEngine::sharedEngine()->playEffect("kick.ogg"_spr);
                    }),
                    CCDelayTime::create(0.75f),
                    CallFuncExt::create([] {
                        FMODAudioEngine::sharedEngine()->playEffect("snare.ogg"_spr);
                    }),
                    CCDelayTime::create(0.75f),
                    nullptr),
                m_cycles), nullptr));
        })
        .id("start-button")
        .parent(container);

    m_syncBtn = Make(Button::createWithNode(Make(ButtonSprite::create("Sync", 70, 0, 1.f, false, "goldFont.fnt", btnBg, 35.0)).cascadeColor(true)))
        .id("sync-button")
        .visible(false)
        .layoutOpts(AxisLayoutOptions::create()->setLength(m_startBtn->getContentWidth()))
        .parent(container)
        .setOnSelect([this](auto) { onSync(); })
        .clickAnim(CCSequence::createWithTwoActions(CCTintTo::create(0, 150, 150, 150), CCTintTo::create(.3, 255, 255, 255)));

    m_label = Make<Label>::create(fmt::format("0/{}", Mod::get()->getSettingValue<int>("audio-cycles")), "chatFont.fnt")
        .id("count-label")
        .scale(.9f)
        .parentAtPos(m_mainLayer, Anchor::Center, {0, -16.5});

    Make(Button::createWithNode(Make<NineSlice>::create(btnBg).size(35.f, 35.f), [](auto) {
        openSettingsPopup(Mod::get());
    })).id("settings-button")
        .childAtPos(Make<CCSprite>::createFrameName("geode.loader/settings.png").scale(.725f), Anchor::Center)
        .parent(container);

    Make<Label>::create("Once you start, press the \"Sync\" button whenever the snare (second) sound plays.", "chatFont.fnt")
        .scale(.9f)
        .id("info-label")
        .maxWidth(230)
        .align(Label::Alignment::Center)
        .parentAtPos(m_mainLayer, Anchor::Center, {0, 20});

    addEventListener(
        KeybindSettingPressedEventV3(Mod::get(), "sync-key"),
        [this](Keybind const&, bool down, bool repeat, double) {
            if (down && !repeat) onSync();
        }
    );

    auto channel = FMODAudioEngine::sharedEngine()->m_backgroundMusicChannel;
    channel->getPaused(&m_wasMusicPaused);
    channel->setPaused(true);

    container.updateLayout();
    m_mainLayer->updateLayout();

    return true;
}

void OffsetCalcPopup::onSync() {
    if (!m_syncBtn->isVisible()) return;
    m_presses.push_back(asp::Instant::now());
    m_label->setString(fmt::format("{}/{}", m_presses.size(), m_cycles).c_str());

    if (m_presses.size() >= m_cycles) {
        stopAllActions();
        int total = 0;
        for (int i = 0; i < m_presses.size(); i++) {
            auto& press = m_presses.at(i);
            total += press.durationSince(m_startTime.saturatingAdd(asp::Duration::fromSecs(1.5f * i))).millis<int>() - 1500;
        }
        auto res = std::clamp(total / m_cycles, 0, 10000);
        if (m_input) {
            m_input->setString(numToString(res));
        } else if (m_spInput) {
            m_spInput->setString(numToString(res));
        } else {
            FMODAudioEngine::get()->m_musicOffset = res;
        }
        Notification::create(fmt::format("Set offset to {}ms.", res).c_str(), NotificationIcon::Success)->show();
        m_syncBtn->setVisible(false);
        m_startBtn->setVisible(true);
    }
}

void OffsetCalcPopup::onClose(CCObject* sender) {
    Popup::onClose(sender);
    FMODAudioEngine::sharedEngine()->m_backgroundMusicChannel->setPaused(m_wasMusicPaused);
}

OffsetCalcPopup* OffsetCalcPopup::create(CCTextInputNode* node, PopupDesign oldDesign) {
    auto popup = new OffsetCalcPopup();
    if (popup->init(node, oldDesign)) {
        popup->autorelease();
        return popup;
    }
    delete popup;
    return nullptr;
}

OffsetCalcPopup* OffsetCalcPopup::create(PopupDesign oldDesign, TextInput* node) {
    auto popup = new OffsetCalcPopup();
    popup->m_spInput = node;
    if (popup->init(nullptr, oldDesign)) {
        popup->autorelease();
        return popup;
    }
    delete popup;
    return nullptr;
}
