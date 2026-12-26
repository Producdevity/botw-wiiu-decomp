// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BlownOff : public ksys::act::ai::Action {
  public:
    static void destroy(BlownOff* self, u32 flags);
    void leave_();
    bool isChangeable() const;
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();
    void calc_();

  protected:
    u8 mPad10[0x50]{};
    be<f32> mElapsedTime{};
    u8 mPad64[0x28]{};
    be<u32> mBlownState{};
    u8 mPad90[0x1c]{};
    gptr<const be<s32>> mAddTime_s{};
    gptr<const be<f32>> mLifeReflexRatio_s{};
    gptr<const be<f32>> mImpulseRatio_s{};
    u8 mPadb8[0x14]{};
    be<s32> mRemainingTime{};
    u8 mIsStarted{};
    u8 mPadd1[0x3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BlownOff, mElapsedTime, 0x60);
        BOTW_CHECK_OFFSET(BlownOff, mBlownState, 0x8c);
        BOTW_CHECK_OFFSET(BlownOff, mAddTime_s, 0xac);
        BOTW_CHECK_OFFSET(BlownOff, mLifeReflexRatio_s, 0xb0);
        BOTW_CHECK_OFFSET(BlownOff, mImpulseRatio_s, 0xb4);
        BOTW_CHECK_OFFSET(BlownOff, mRemainingTime, 0xcc);
        BOTW_CHECK_OFFSET(BlownOff, mIsStarted, 0xd0);
    }
};
BOTW_CHECK_SIZE(BlownOff, 0xd4);

} // namespace uking::action
