#include "Popup.hpp"
#include <Geode/ui/GeodeUI.hpp>
#include <Geode/Geode.hpp>

bool OffsetCalcPopup::init(CCTextInputNode* node) {
    if (!Popup::init(240, 160)) return false;
    setTitle("Audio Sync Calculator");
    setID("OffsetCalcPopup"_spr);
    m_mainLayer->setID("main-layer");
    m_buttonMenu->setID("button-menu");
    m_title->setID("title-label");
    m_closeBtn->setID("close-button");
    m_bgSprite->setID("background");

    m_input = node;

    m_startBtn = Button::createWithNode(ButtonSprite::create("Start", 70, 0, 1.f, false, "goldFont.fnt", "GJ_button_01.png", 35.0), [this](auto) {
        m_startBtn->setVisible(false);
        m_syncBtn->setVisible(true);
        m_startStamp = duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
        m_cycles = Mod::get()->getSettingValue<int>("audio-cycles");
        m_presses.clear();
        m_label->setString(fmt::format("{}/{}", m_presses.size(), m_cycles).c_str());
        auto sequence = CCSequence::create(
            CallFuncExt::create([this] {
                m_current++;
                FMODAudioEngine::sharedEngine()->playEffect("kick.ogg"_spr);
            }),
            CCDelayTime::create(0.75f),
            CallFuncExt::create([] {
                FMODAudioEngine::sharedEngine()->playEffect("snare.ogg"_spr);
            }),
            CCDelayTime::create(0.75f),
            nullptr
        );
        auto repeatAction = CCRepeat::create(sequence, m_cycles);
        this->runAction(CCSequence::createWithTwoActions(
            CCDelayTime::create(0.3f),
            repeatAction
        ));
    });
    typeinfo_cast<CCNodeRGBA*>(m_startBtn->getDisplayNode())->setCascadeColorEnabled(true);
    m_startBtn->setID("start-button");

    m_syncBtn = Button::createWithNode(ButtonSprite::create("Sync", 70, 0, 1.f, false, "goldFont.fnt", "GJ_button_02.png", 35.0));
    m_syncBtn->setSelectCallback([this](auto) {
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
    typeinfo_cast<CCNodeRGBA*>(m_syncBtn->getDisplayNode())->setCascadeColorEnabled(true);
    m_syncBtn->setClickAnimation(CCSequence::createWithTwoActions(CCTintTo::create(0, 150, 150, 150), CCTintTo::create(.3, 255, 255, 255)));
    m_syncBtn->setID("sync-button");
    m_syncBtn->setVisible(false);

    m_label = Label::create(fmt::format("0/{}", Mod::get()->getSettingValue<int>("audio-cycles")), "chatFont.fnt");
    m_label->setID("count-label");
    m_label->setScale(.9f);
    m_mainLayer->addChildAtPosition(m_label, Anchor::Center, {0, -16.5});

    auto settings = Button::createWithSpriteFrameName("accountBtn_settings_001.png", [](auto) {
        openSettingsPopup(Mod::get(), true);
    });
    settings->setScale(.875f);
    settings->setID("settings-button");

    auto total = (m_startBtn->getScaledContentWidth() + settings->getScaledContentWidth() + 3) / 2;

    m_buttonMenu->addChildAtPosition(settings, Anchor::Bottom, {total - settings->getScaledContentWidth() / 2, 30});
    m_buttonMenu->addChildAtPosition(m_startBtn, Anchor::Bottom, {-total + m_startBtn->getScaledContentWidth() / 2, 30});
    m_buttonMenu->addChildAtPosition(m_syncBtn, Anchor::Bottom, {-total + m_startBtn->getScaledContentWidth() / 2, 30});

    auto lab = Label::create("Once you start, press the \"Sync\" button whenever the snare (second) sound plays.", "chatFont.fnt");
    lab->setMaxWidth(230);
    lab->setScale(.9f);
    lab->setAlignment(Label::Alignment::Center);
    lab->setID("info-label");
    m_mainLayer->addChildAtPosition(lab, Anchor::Center, {0, 20});

    FMODAudioEngine::sharedEngine()->m_backgroundMusicChannel->getPaused(&m_wasMusicPaused);
    FMODAudioEngine::sharedEngine()->m_backgroundMusicChannel->setPaused(true);

    return true;
}

void OffsetCalcPopup::onClose(CCObject* sender) {
    Popup::onClose(sender);
    FMODAudioEngine::sharedEngine()->m_backgroundMusicChannel->setPaused(m_wasMusicPaused);
}

OffsetCalcPopup* OffsetCalcPopup::create(CCTextInputNode* node) {
    auto popup = new OffsetCalcPopup();
    if (popup->init(node)) {
        popup->autorelease();
        return popup;
    }
    delete popup;
    return nullptr;
}