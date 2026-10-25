#pragma once

// #include <Geode/Geode.hpp>
#include <Geode/ui/Button.hpp>

using namespace geode::prelude;

class OffsetCalcPopup final : public Popup {
protected:
    Button* m_startBtn = nullptr;
    Button* m_syncBtn = nullptr;
    CCTextInputNode* m_input = nullptr;
    Label* m_label = nullptr;
    long m_startStamp = 0;
    int m_current = 0;
    int m_cycles = 0;
    std::vector<long> m_presses;
    bool m_wasMusicPaused = false;

    bool init(CCTextInputNode* node, bool oldDesign);
public:
    static OffsetCalcPopup* create(CCTextInputNode* node, bool oldDesign = false);

    void onClose(CCObject* sender) override;
};