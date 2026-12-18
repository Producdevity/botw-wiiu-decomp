// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class BirdEscape : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();

    bool isChangeable() const;

  protected:
    gptr<const be<s32>> mForceEndTimer_s{};
    gptr<const be<bool>> mIsUseEscapeBefore_s{};
    gptr<const be<bool>> mIsUseEscapeEnd_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<const be<bool>> mIsLocatorCreate_m{};
    u8 mSub34[0x8]{};
    be<f32> mTimer{};
    be<f32> mTimer40{};
    be<f32> mTimer44{};
    u8 mFlag48{};
    BOTW_PAD(0x49, 0x3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BirdEscape, mForceEndTimer_s, 0x20);
        BOTW_CHECK_OFFSET(BirdEscape, mIsUseEscapeBefore_s, 0x24);
        BOTW_CHECK_OFFSET(BirdEscape, mIsUseEscapeEnd_s, 0x28);
        BOTW_CHECK_OFFSET(BirdEscape, mTargetPos_d, 0x2c);
        BOTW_CHECK_OFFSET(BirdEscape, mIsLocatorCreate_m, 0x30);
        BOTW_CHECK_OFFSET(BirdEscape, mSub34, 0x34);
        BOTW_CHECK_OFFSET(BirdEscape, mTimer, 0x3c);
        BOTW_CHECK_OFFSET(BirdEscape, mTimer40, 0x40);
        BOTW_CHECK_OFFSET(BirdEscape, mTimer44, 0x44);
        BOTW_CHECK_OFFSET(BirdEscape, mFlag48, 0x48);
    }
};
BOTW_CHECK_SIZE(BirdEscape, 0x4c);

} // namespace uking::ai
