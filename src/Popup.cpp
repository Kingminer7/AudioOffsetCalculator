#include "Popup.hpp"
#include <Geode/ui/GeodeUI.hpp>
#include <Geode/Geode.hpp>
#include <UIBuilder.hpp>

bool OffsetCalcPopup::init(CCTextInputNode* node, bool oldDesign) {
    if (!Popup::init(240, 160, oldDesign ? "GJ_square01.png" : "GJ_square07.png")) return false;
    setTitle("Audio Sync Calculator");
    setID("OffsetCalcPopup"_spr);
    if (!oldDesign) Build<NineSlice>::create("GJ_square06.png")
        .id("background-inner")
        .color(80, 87, 105)
        .pos(CCDirector::get()->getWinSize() / 2)
        .with([this](auto node) {
            // i am 99% sure this will never be nullptr but you never know
            if (auto layout = typeinfo_cast<CopySizeLayout*>(m_mainLayer->getLayout())) layout->add(node);
        })
        .parent(m_mainLayer);

    m_input = node;

    auto container = Build<CCNode>::create()
        .id("button-container")
        .anchorPoint(.5, .5)
        .contentSize(200, 40)
        .layout(RowLayout::create()->setAutoScale(false))
        .parentAtPos(m_mainLayer, Anchor::Bottom, {0, 30});

    m_startBtn = Build(Button::createWithNode(Build(ButtonSprite::create("Start", 70, 0, 1.f, false, "goldFont.fnt", oldDesign ? "GJ_button_01.png" : "GJ_button_04.png", 35.0)).cascadeColor(true), [this, node = container.collect()](auto) {
        m_startBtn->setVisible(false);
        m_syncBtn->setVisible(true);
        node->updateLayout();
        m_startStamp = duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
        m_cycles = Mod::get()->getSettingValue<int>("audio-cycles");
        m_presses.clear();
        m_label->setString(fmt::format("{}/{}", m_presses.size(), m_cycles).c_str());
        this->runAction(CCSequence::createWithTwoActions(CCDelayTime::create(0.3f), CCRepeat::create(CCSequence::create(CallFuncExt::create([this] {
            m_current++;
            FMODAudioEngine::sharedEngine()->playEffect("kick.ogg"_spr);
        }), CCDelayTime::create(0.75f), CallFuncExt::create([] {
            FMODAudioEngine::sharedEngine()->playEffect("snare.ogg"_spr);
        }), CCDelayTime::create(0.75f), nullptr), m_cycles)));
    })).id("start-button").parent(container);

    m_syncBtn = Build(Button::createWithNode(Build(ButtonSprite::create("Sync", 70, 0, 1.f, false, "goldFont.fnt", oldDesign ? "GJ_button_02.png" : "GJ_button_04.png", 35.0)).cascadeColor(true)))
        .id("sync-button")
        .visible(false)
        .layoutOpts(AxisLayoutOptions::create()->setLength(m_startBtn->getContentWidth()))
        .parent(container);
    m_syncBtn->setSelectCallback([this](auto) {
        if (!m_syncBtn->isVisible()) return;
        m_presses.push_back(duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count());
        m_label->setString(fmt::format("{}/{}", m_presses.size(), m_cycles).c_str());
        if (m_presses.size() >= m_cycles) {
            long offset = 0;
            for (long i = 0; i < m_presses.size(); i++) {
                offset += m_presses[i] - (m_startStamp + 1050 + 1500 * i);
            }
            offset = std::clamp(offset / static_cast<long>(m_presses.size()), 0L, 10000L);
            m_input->setString(numToString(offset));
            Notification::create(fmt::format("Set offset to {} ms.", offset).c_str(), NotificationIcon::Success)->show();
            m_syncBtn->setVisible(false);
            m_startBtn->setVisible(true);
        }
    });
    m_syncBtn->setClickAnimation(CCSequence::createWithTwoActions(CCTintTo::create(0, 150, 150, 150), CCTintTo::create(.3, 255, 255, 255)));

    m_label = Build<Label>::create(fmt::format("0/{}", Mod::get()->getSettingValue<int>("audio-cycles")), "chatFont.fnt")
        .id("count-label")
        .scale(.9f)
        .parentAtPos(m_mainLayer, Anchor::Center, {0, -16.5});

    Build(Button::createWithNode(Build<NineSlice>::create("GJ_button_04.png").contentSize(35.f, 35.f), [](auto) {
        openSettingsPopup(Mod::get());
    })).id("settings-button")
        .child(Build<CCSprite>::createSpriteName("geode.loader/settings.png")
            .scale(.725f)
            .setAnchorOpts(Anchor::Center))
        .layout(AnchorLayout::create())
        .parent(container);

    Build<Label>::create("Once you start, press the \"Sync\" button whenever the snare (second) sound plays.", "chatFont.fnt")
        .scale(.9f)
        .id("info-label")
        .with([](auto lab) {
            lab->setMaxWidth(230);
            lab->setAlignment(Label::Alignment::Center);
        })
        .parentAtPos(m_mainLayer, Anchor::Center, {0, 20});

    FMODAudioEngine::sharedEngine()->m_backgroundMusicChannel->getPaused(&m_wasMusicPaused);
    FMODAudioEngine::sharedEngine()->m_backgroundMusicChannel->setPaused(true);

    container.updateLayout();
    m_mainLayer->updateLayout();

    return true;
}

void OffsetCalcPopup::onClose(CCObject* sender) {
    Popup::onClose(sender);
    FMODAudioEngine::sharedEngine()->m_backgroundMusicChannel->setPaused(m_wasMusicPaused);
}

OffsetCalcPopup* OffsetCalcPopup::create(CCTextInputNode* node, bool oldDesign) {
    auto popup = new OffsetCalcPopup();
    if (popup->init(node, oldDesign)) {
        popup->autorelease();
        return popup;
    }
    delete popup;
    return nullptr;
}