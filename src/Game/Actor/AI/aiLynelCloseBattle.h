// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LynelCloseBattle : public ksys::act::ai::Ai {
  public:
    bool isFailed() const;
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x2c]{};
    gptr<const be<s32>> mBackAngleAction_s{};
    gptr<const be<f32>> mBackAngle_s{};
    gptr<be<s32>> mLynelAIFlags_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LynelCloseBattle, mBackAngleAction_s, 0x4c);
        BOTW_CHECK_OFFSET(LynelCloseBattle, mBackAngle_s, 0x50);
        BOTW_CHECK_OFFSET(LynelCloseBattle, mLynelAIFlags_a, 0x54);
    }
};
BOTW_CHECK_SIZE(LynelCloseBattle, 0x58);

} // namespace uking::ai
