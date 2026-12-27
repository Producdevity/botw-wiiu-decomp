// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GiantDoubleGroundPunch : public ksys::act::ai::Action {
  public:
    static GiantDoubleGroundPunch* construct(GiantDoubleGroundPunch* self,
                                             const ksys::act::ai::ActionBase::InitArg& arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    struct PunchSlot {
        sead::SafeString mCoBodyName_s{};
        be<u8> mActive{};
        u8 mPad9[3]{};
        gptr<void> mCoBodyHandle{};
    };
    BOTW_CHECK_SIZE(PunchSlot, 0x10);

    BOTW_PAD(0x10, 0x60);
    gptr<const be<f32>> mRotOffset_s[3]{};
    sead::SafeString mASName{};
    sead::SafeString mASName2_s{};
    gptr<const be<f32>> mRotSpeedMax_s{};
    gptr<const sead::Vector3f> mPunchAimPosL_s[3]{};
    gptr<const sead::Vector3f> mPunchAimPosR_s[3]{};
    gptr<sead::Vector3f> mTargetPos_d{};
    PunchSlot mSlots[4]{};
    be<u32> mFieldEc{};
    be<u8> mFlagF0{};
    be<u8> mFlagF1{};
    BOTW_PAD(0xf2, 0x26);
    be<f32> mField118{};
    BOTW_PAD(0x11c, 0x24);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GiantDoubleGroundPunch, mRotOffset_s, 0x70);
        BOTW_CHECK_OFFSET(GiantDoubleGroundPunch, mASName, 0x7c);
        BOTW_CHECK_OFFSET(GiantDoubleGroundPunch, mASName2_s, 0x84);
        BOTW_CHECK_OFFSET(GiantDoubleGroundPunch, mRotSpeedMax_s, 0x8c);
        BOTW_CHECK_OFFSET(GiantDoubleGroundPunch, mPunchAimPosL_s, 0x90);
        BOTW_CHECK_OFFSET(GiantDoubleGroundPunch, mPunchAimPosR_s, 0x9c);
        BOTW_CHECK_OFFSET(GiantDoubleGroundPunch, mTargetPos_d, 0xa8);
        BOTW_CHECK_OFFSET(GiantDoubleGroundPunch, mSlots, 0xac);
        BOTW_CHECK_OFFSET(GiantDoubleGroundPunch, mFieldEc, 0xec);
        BOTW_CHECK_OFFSET(GiantDoubleGroundPunch, mFlagF0, 0xf0);
        BOTW_CHECK_OFFSET(GiantDoubleGroundPunch, mFlagF1, 0xf1);
        BOTW_CHECK_OFFSET(GiantDoubleGroundPunch, mField118, 0x118);
    }
};
BOTW_CHECK_SIZE(GiantDoubleGroundPunch, 0x140);

} // namespace uking::action
