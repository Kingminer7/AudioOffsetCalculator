#pragma once

#include <Geode/ui/Button.hpp>
#include <Geode/ui/Popup.hpp>

class OffsetCalcPopup final : public geode::Popup {
public:
    enum class PopupDesign {
        RobTop = 0,
        RobVibeCoder = 1,
        Geode = 2,
    };
protected:
    geode::Button* m_startBtn = nullptr;
    geode::Button* m_syncBtn = nullptr;
    CCTextInputNode* m_input = nullptr;
    geode::TextInput* m_spInput = nullptr;
    geode::Label* m_label = nullptr;
    asp::Instant m_startTime;
    std::vector<asp::Instant> m_presses;
    int m_current = 0;
    int m_cycles = 0;
    bool m_wasMusicPaused = false;

    bool init(CCTextInputNode* node, PopupDesign design);
    void onSync();
public:
    void onClose(CCObject* sender) override;

    static OffsetCalcPopup* create(CCTextInputNode* node, PopupDesign design);
    static OffsetCalcPopup* create(PopupDesign design, geode::TextInput* node);
};