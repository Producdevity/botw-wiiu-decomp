// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class KorokTargetRailMove : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

  protected:
    u8 mStatePad[0x5c]{};
    gptr<const be<f32>> mRotSpd_s{};
    gptr<const be<s32>> mKorokTargetAppearFrame_m{};
    gptr<const be<s32>> mKorokTargetVanishFrame_m{};
    gptr<const be<bool>> mIsNoAppearEffect_m{};
    BOTW_PAD(0x8c, 0x4);
    be<u32> mState90{};
    BOTW_PAD(0x94, 0x10);
    u8 mFlagA4{};
    u8 mPadA5[3]{};
    be<f32> mRotSpdCur{};
    be<f32> mRotSpdBase{};
    BOTW_PAD(0xb0, 0x4);
    u8 mSubB4[0x24]{};
    u8 mFlagD8{};
    u8 mPadD9[3]{};
    be<u32> mValDC{};
    u8 mFlagE0{};
    u8 mPadE1[3]{};
    be<f32> mValE4{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(KorokTargetRailMove, mRotSpd_s, 0x7c);
        BOTW_CHECK_OFFSET(KorokTargetRailMove, mKorokTargetAppearFrame_m, 0x80);
        BOTW_CHECK_OFFSET(KorokTargetRailMove, mKorokTargetVanishFrame_m, 0x84);
        BOTW_CHECK_OFFSET(KorokTargetRailMove, mIsNoAppearEffect_m, 0x88);
        BOTW_CHECK_OFFSET(KorokTargetRailMove, mState90, 0x90);
        BOTW_CHECK_OFFSET(KorokTargetRailMove, mFlagA4, 0xa4);
        BOTW_CHECK_OFFSET(KorokTargetRailMove, mRotSpdCur, 0xa8);
        BOTW_CHECK_OFFSET(KorokTargetRailMove, mRotSpdBase, 0xac);
        BOTW_CHECK_OFFSET(KorokTargetRailMove, mSubB4, 0xb4);
        BOTW_CHECK_OFFSET(KorokTargetRailMove, mFlagD8, 0xd8);
        BOTW_CHECK_OFFSET(KorokTargetRailMove, mValDC, 0xdc);
        BOTW_CHECK_OFFSET(KorokTargetRailMove, mFlagE0, 0xe0);
        BOTW_CHECK_OFFSET(KorokTargetRailMove, mValE4, 0xe4);
    }
};
BOTW_CHECK_SIZE(KorokTargetRailMove, 0xe8);

} // namespace uking::ai
