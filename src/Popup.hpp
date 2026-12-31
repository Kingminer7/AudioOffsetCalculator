#pragma once

#include <emerald/ui/Styling.hpp>
#include <Geode/ui/Button.hpp>
#include <Geode/ui/Popup.hpp>

class OffsetCalcPopup final : public geode::Popup {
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

    bool init(CCTextInputNode* node, emerald::ui::style::Style style);
    void onSync();
public:
    void onClose(CCObject* sender) override;

    static OffsetCalcPopup* create(CCTextInputNode* node, emerald::ui::style::Style style);
    static OffsetCalcPopup* create(emerald::ui::style::Style style, geode::TextInput* node);
};