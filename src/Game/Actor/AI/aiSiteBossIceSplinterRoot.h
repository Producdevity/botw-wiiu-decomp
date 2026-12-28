// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SiteBossIceSplinterRoot : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  private:
    bool checkLaunchedCollision_();
    void updateFlightRotation_();
    void updateBindState_();
    void startFall_();
    void triggerReflect_();

  protected:
    u8 mStatePad[0xec]{};
    gptr<const be<s32>> mReflectAtkPower_s{};
    gptr<const be<f32>> mChaseAngleMin_s{};
    gptr<const be<f32>> mRotateSpeed_s{};
    sead::SafeString mBindNodeName0_s{};
    sead::SafeString mBindNodeName1_s{};
    sead::SafeString mChaseParentNode_s{};
    gptr<const sead::Vector3f> mBindOffset0_s{};
    gptr<const sead::Vector3f> mBindOffset1_s{};
    gptr<const sead::Vector3f> mBindOffset2_s{};
    gptr<const sead::Vector3f> mBindOffset3_s{};
    gptr<const sead::Vector3f> mBindOffset4_s{};
    gptr<const sead::Vector3f> mBindOffset5_s{};
    gptr<const sead::Vector3f> mBindOffset6_s{};
    gptr<const sead::Vector3f> mBindOffset7_s{};
    gptr<const sead::Vector3f> mBindOffset8_s{};
    gptr<const sead::Vector3f> mRotateSpeedAtHit_s{};
    gptr<const sead::Vector3f> mRotateSpeedAtFall_s{};
    gptr<const be<s32>> mCount_m{};
    be<u8> mIsDetached{};
    be<u8> mPendingReflect{};
    be<u8> mFlag162{};
    be<u8> mPendingFall{};
    be<u8> mResetBodyFlag{};
    BOTW_PAD(0x165, 0x17);
    be<f32> mSpinAngle{};
    BOTW_PAD(0x180, 0x18);
    sead::Vector3f mRotSpeed{};
    BOTW_PAD(0x1a4, 0x04);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossIceSplinterRoot, mReflectAtkPower_s, 0x10c);
        BOTW_CHECK_OFFSET(SiteBossIceSplinterRoot, mChaseAngleMin_s, 0x110);
        BOTW_CHECK_OFFSET(SiteBossIceSplinterRoot, mRotateSpeed_s, 0x114);
        BOTW_CHECK_OFFSET(SiteBossIceSplinterRoot, mBindNodeName0_s, 0x118);
        BOTW_CHECK_OFFSET(SiteBossIceSplinterRoot, mBindNodeName1_s, 0x120);
        BOTW_CHECK_OFFSET(SiteBossIceSplinterRoot, mChaseParentNode_s, 0x128);
        BOTW_CHECK_OFFSET(SiteBossIceSplinterRoot, mBindOffset0_s, 0x130);
        BOTW_CHECK_OFFSET(SiteBossIceSplinterRoot, mBindOffset1_s, 0x134);
        BOTW_CHECK_OFFSET(SiteBossIceSplinterRoot, mBindOffset2_s, 0x138);
        BOTW_CHECK_OFFSET(SiteBossIceSplinterRoot, mBindOffset3_s, 0x13c);
        BOTW_CHECK_OFFSET(SiteBossIceSplinterRoot, mBindOffset4_s, 0x140);
        BOTW_CHECK_OFFSET(SiteBossIceSplinterRoot, mBindOffset5_s, 0x144);
        BOTW_CHECK_OFFSET(SiteBossIceSplinterRoot, mBindOffset6_s, 0x148);
        BOTW_CHECK_OFFSET(SiteBossIceSplinterRoot, mBindOffset7_s, 0x14c);
        BOTW_CHECK_OFFSET(SiteBossIceSplinterRoot, mBindOffset8_s, 0x150);
        BOTW_CHECK_OFFSET(SiteBossIceSplinterRoot, mRotateSpeedAtHit_s, 0x154);
        BOTW_CHECK_OFFSET(SiteBossIceSplinterRoot, mRotateSpeedAtFall_s, 0x158);
        BOTW_CHECK_OFFSET(SiteBossIceSplinterRoot, mCount_m, 0x15c);
        BOTW_CHECK_OFFSET(SiteBossIceSplinterRoot, mIsDetached, 0x160);
        BOTW_CHECK_OFFSET(SiteBossIceSplinterRoot, mPendingReflect, 0x161);
        BOTW_CHECK_OFFSET(SiteBossIceSplinterRoot, mFlag162, 0x162);
        BOTW_CHECK_OFFSET(SiteBossIceSplinterRoot, mPendingFall, 0x163);
        BOTW_CHECK_OFFSET(SiteBossIceSplinterRoot, mResetBodyFlag, 0x164);
        BOTW_CHECK_OFFSET(SiteBossIceSplinterRoot, mSpinAngle, 0x17c);
        BOTW_CHECK_OFFSET(SiteBossIceSplinterRoot, mRotSpeed, 0x198);
    }
};
BOTW_CHECK_SIZE(SiteBossIceSplinterRoot, 0x1a8);

} // namespace uking::ai
