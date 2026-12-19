// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LyzalfosFlame : public ksys::act::ai::Action {
  public:
    static LyzalfosFlame* construct(LyzalfosFlame* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x48]{};
    gptr<const be<s32>> mLengthFrame_s{};
    gptr<const be<s32>> mAtResetTime_s{};
    gptr<const be<s32>> mAtChaseFrame_s{};
    gptr<const be<s32>> mBindGrabNodeIdx_s{};
    gptr<const be<f32>> mChaseMax_s{};
    gptr<const be<f32>> mChaseRate_s{};
    gptr<const sead::Vector3f> mOffsetRot_s{};
    BOTW_PAD(0x74, 0xdc);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LyzalfosFlame, mLengthFrame_s, 0x58);
        BOTW_CHECK_OFFSET(LyzalfosFlame, mAtResetTime_s, 0x5c);
        BOTW_CHECK_OFFSET(LyzalfosFlame, mAtChaseFrame_s, 0x60);
        BOTW_CHECK_OFFSET(LyzalfosFlame, mBindGrabNodeIdx_s, 0x64);
        BOTW_CHECK_OFFSET(LyzalfosFlame, mChaseMax_s, 0x68);
        BOTW_CHECK_OFFSET(LyzalfosFlame, mChaseRate_s, 0x6c);
        BOTW_CHECK_OFFSET(LyzalfosFlame, mOffsetRot_s, 0x70);
    }
};
BOTW_CHECK_SIZE(LyzalfosFlame, 0x150);

} // namespace uking::action
