// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GoronHeroDescendentRoot : public ksys::act::ai::Ai {
  public:
    static GoronHeroDescendentRoot* construct(GoronHeroDescendentRoot* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void calc_();
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool handleMessage_(const ksys::Message& message);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mGuardEndDelayTime_s{};
    gptr<const be<s32>> mWhistleReactTimeGo_s{};
    gptr<const be<s32>> mWhistleReactTimeStop_s{};
    gptr<const be<s32>> mAppearWaitTime_s{};
    gptr<const be<f32>> mPlayerNearDist_s{};
    gptr<const be<f32>> mPlayerLeaveDist_s{};
    gptr<const be<f32>> mPlayerSeparateDist_s{};
    sead::SafeString mFollowModeFlagName_s{};
    gptr<const sead::Vector3f> mPlayerFollowOffset_s{};
    u8 mFlag48{};
    u8 mFlag49{};
    u8 mFlag4A{};
    u8 mFlag4B{};
    u8 mFlag4C{};
    BOTW_PAD(0x4d, 0x73);
    be<u32> mFieldC0{};
    BOTW_PAD(0xc4, 0x0c);
    be<f32> mFloatD0{};
    be<f32> mFloatD4{};
    be<f32> mFloatD8{};
    BOTW_PAD(0xdc, 0x4c);
    u8 mSub128[0x1c]{};
    u8 mFlag144{};
    BOTW_PAD(0x145, 0x03);
    gptr<void> mSub128Vtbl{};
    u8 mSub14C[0x1c]{};
    u8 mFlag168{};
    BOTW_PAD(0x169, 0x03);
    gptr<void> mSub14CVtbl{};
    BOTW_PAD(0x170, 0x28);
    u8 mFlag198{};
    BOTW_PAD(0x199, 0x03);
    u8 mSub19C[0x04]{};
    BOTW_PAD(0x1a0, 0x0c);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GoronHeroDescendentRoot, mGuardEndDelayTime_s, 0x20);
        BOTW_CHECK_OFFSET(GoronHeroDescendentRoot, mWhistleReactTimeGo_s, 0x24);
        BOTW_CHECK_OFFSET(GoronHeroDescendentRoot, mWhistleReactTimeStop_s, 0x28);
        BOTW_CHECK_OFFSET(GoronHeroDescendentRoot, mAppearWaitTime_s, 0x2c);
        BOTW_CHECK_OFFSET(GoronHeroDescendentRoot, mPlayerNearDist_s, 0x30);
        BOTW_CHECK_OFFSET(GoronHeroDescendentRoot, mPlayerLeaveDist_s, 0x34);
        BOTW_CHECK_OFFSET(GoronHeroDescendentRoot, mPlayerSeparateDist_s, 0x38);
        BOTW_CHECK_OFFSET(GoronHeroDescendentRoot, mFollowModeFlagName_s, 0x3c);
        BOTW_CHECK_OFFSET(GoronHeroDescendentRoot, mPlayerFollowOffset_s, 0x44);
        BOTW_CHECK_OFFSET(GoronHeroDescendentRoot, mFlag48, 0x48);
        BOTW_CHECK_OFFSET(GoronHeroDescendentRoot, mFieldC0, 0xc0);
        BOTW_CHECK_OFFSET(GoronHeroDescendentRoot, mFloatD0, 0xd0);
        BOTW_CHECK_OFFSET(GoronHeroDescendentRoot, mSub128, 0x128);
        BOTW_CHECK_OFFSET(GoronHeroDescendentRoot, mSub14C, 0x14c);
        BOTW_CHECK_OFFSET(GoronHeroDescendentRoot, mFlag198, 0x198);
        BOTW_CHECK_OFFSET(GoronHeroDescendentRoot, mSub19C, 0x19c);
    }
};
BOTW_CHECK_SIZE(GoronHeroDescendentRoot, 0x1ac);

} // namespace uking::ai
