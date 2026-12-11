// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class RemainsFireDroneNormal : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x4c]{};
    gptr<const be<f32>> mLightLengthOffset_s{};
    gptr<const be<bool>> mAdjustRadius_s{};
    gptr<const be<s32>> mSearchLightType_m{};
    gptr<const be<f32>> mLightLength_m{};
    gptr<const be<f32>> mLightRadius_m{};
    gptr<be<f32>> mTargetSpeed_a{};
    BOTW_PAD(0x84, 0xe0);
    u8 mFlag164{};
    u8 mFlag165{};
    u8 mFlag166{};
    u8 mPad167{};
    BOTW_PAD(0x168, 0x98);
    be<u32> mVal200{};
    BOTW_PAD(0x204, 0xc);
    be<f32> mVal210{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mLightLengthOffset_s, 0x6c);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mAdjustRadius_s, 0x70);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mSearchLightType_m, 0x74);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mLightLength_m, 0x78);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mLightRadius_m, 0x7c);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mTargetSpeed_a, 0x80);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mFlag164, 0x164);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mFlag165, 0x165);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mFlag166, 0x166);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mVal200, 0x200);
        BOTW_CHECK_OFFSET(RemainsFireDroneNormal, mVal210, 0x210);
    }
};
BOTW_CHECK_SIZE(RemainsFireDroneNormal, 0x214);

} // namespace uking::ai
