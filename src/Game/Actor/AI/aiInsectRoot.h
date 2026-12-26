// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class InsectRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool handleMessage_(const ksys::Message* message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mPad20[0x4c]{};
    be<f32> mEscapeTime{};
    be<f32> mEscapeDistance{};
    be<f32> mEscapeTimer{};
    u8 mPad78[0x28]{};
    gptr<const be<bool>> mIsEscapeInWater_s{};
    be<f32> mDespawnTimer{};
    be<f32> mTimerA8{};
    be<f32> mTimerAC{};
    u8 mIsEscaping{};
    u8 mPadb1[0x3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(InsectRoot, mEscapeTime, 0x6c);
        BOTW_CHECK_OFFSET(InsectRoot, mEscapeDistance, 0x70);
        BOTW_CHECK_OFFSET(InsectRoot, mEscapeTimer, 0x74);
        BOTW_CHECK_OFFSET(InsectRoot, mIsEscapeInWater_s, 0xa0);
        BOTW_CHECK_OFFSET(InsectRoot, mDespawnTimer, 0xa4);
        BOTW_CHECK_OFFSET(InsectRoot, mTimerA8, 0xa8);
        BOTW_CHECK_OFFSET(InsectRoot, mTimerAC, 0xac);
        BOTW_CHECK_OFFSET(InsectRoot, mIsEscaping, 0xb0);
    }
};
BOTW_CHECK_SIZE(InsectRoot, 0xb4);

} // namespace uking::ai
