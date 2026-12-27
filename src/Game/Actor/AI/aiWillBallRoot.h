// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WillBallRoot : public ksys::act::ai::Ai {
  public:
    static WillBallRoot* construct(WillBallRoot* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool handleMessage_(const ksys::Message* message);

  protected:
    gptr<const be<s32>> mMagneLightningTime_s{};
    gptr<const be<s32>> mMinimizedTime_s{};
    gptr<const be<f32>> mImmidiateLightningXZ_s{};
    gptr<const be<f32>> mImmidiateLightningY_s{};
    gptr<const be<f32>> mImmidiateLightningXZTarget_s{};
    gptr<const be<f32>> mImmidiateLightningYTarget_s{};
    gptr<const be<f32>> mLightningTimeMinimizeDist_s{};
    gptr<const be<bool>> mIsExplode_s{};
    struct LinkSlot {
        u8 mData[0x1c]{};
        be<u8> mFlag{};
        u8 mPad[3]{};
        be<u32> mVtable{};
    };
    BOTW_CHECK_SIZE(LinkSlot, 0x24);

    gptr<const be<s32>> mCount_m{};
    u8 mLink44[0x0c]{};
    LinkSlot mLink50{};
    u8 mPad74[0x40]{};
    be<u32> mLinkEvent{};
    u8 mPadb8[0x8]{};
    LinkSlot mLinkC0{};
    BOTW_PAD(0xe4, 0x10);
    be<f32> mTimerF4{};
    be<u8> mFlagF8{};
    u8 mPadF9{};
    be<u8> mFlagFa{};
    u8 mPadFb{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WillBallRoot, mLinkEvent, 0xb4);
        BOTW_CHECK_OFFSET(WillBallRoot, mMagneLightningTime_s, 0x20);
        BOTW_CHECK_OFFSET(WillBallRoot, mMinimizedTime_s, 0x24);
        BOTW_CHECK_OFFSET(WillBallRoot, mImmidiateLightningXZ_s, 0x28);
        BOTW_CHECK_OFFSET(WillBallRoot, mImmidiateLightningY_s, 0x2c);
        BOTW_CHECK_OFFSET(WillBallRoot, mImmidiateLightningXZTarget_s, 0x30);
        BOTW_CHECK_OFFSET(WillBallRoot, mImmidiateLightningYTarget_s, 0x34);
        BOTW_CHECK_OFFSET(WillBallRoot, mLightningTimeMinimizeDist_s, 0x38);
        BOTW_CHECK_OFFSET(WillBallRoot, mIsExplode_s, 0x3c);
        BOTW_CHECK_OFFSET(WillBallRoot, mCount_m, 0x40);
        BOTW_CHECK_OFFSET(WillBallRoot, mLink44, 0x44);
        BOTW_CHECK_OFFSET(WillBallRoot, mLink50, 0x50);
        BOTW_CHECK_OFFSET(WillBallRoot, mLinkC0, 0xc0);
        BOTW_CHECK_OFFSET(WillBallRoot, mTimerF4, 0xf4);
        BOTW_CHECK_OFFSET(WillBallRoot, mFlagF8, 0xf8);
        BOTW_CHECK_OFFSET(WillBallRoot, mFlagFa, 0xfa);
    }
};
BOTW_CHECK_SIZE(WillBallRoot, 0xfc);

} // namespace uking::ai
