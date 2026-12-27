// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class KeeseNormal : public ksys::act::ai::Ai {
  public:
    static KeeseNormal* construct(KeeseNormal* self, const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad0[0x284]{};
    gptr<const be<f32>> mRoamHeightFromGlowObj_s{};
    gptr<const be<bool>> mIsCreateOnFace_m{};
    u8 mStatePad1[0x34]{};
    sead::Vector3f mHomePos{};
    sead::Vector3f mRoamPos{};
    be<bool> mIsAlerted{};
    u8 mAlignPad[0x3]{};
    be<f32> mTimerA{};
    be<f32> mTimerB{};
    be<f32> mSpeedScale{};
    u8 mStatePad2[0x4]{};
    u8 mGlowSensor[0x4]{};
    BOTW_PAD(0x310, 0x20);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(KeeseNormal, mRoamHeightFromGlowObj_s, 0x2a4);
        BOTW_CHECK_OFFSET(KeeseNormal, mIsCreateOnFace_m, 0x2a8);
        BOTW_CHECK_OFFSET(KeeseNormal, mHomePos, 0x2e0);
        BOTW_CHECK_OFFSET(KeeseNormal, mRoamPos, 0x2ec);
        BOTW_CHECK_OFFSET(KeeseNormal, mIsAlerted, 0x2f8);
        BOTW_CHECK_OFFSET(KeeseNormal, mTimerA, 0x2fc);
        BOTW_CHECK_OFFSET(KeeseNormal, mTimerB, 0x300);
        BOTW_CHECK_OFFSET(KeeseNormal, mSpeedScale, 0x304);
        BOTW_CHECK_OFFSET(KeeseNormal, mGlowSensor, 0x30c);
    }
};
BOTW_CHECK_SIZE(KeeseNormal, 0x330);

} // namespace uking::ai
