// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class RemainsWaterChaseBulletRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool handleMessage_(const ksys::Message& message);

  protected:
    u8 mPad20{};
    be<u8> mFlag21{};
    be<u8> mFlag22{};
    be<u8> mFlag23{};
    be<u8> mFlag24{};
    BOTW_PAD(0x25, 0x0f);
    gptr<const be<s32>> mAtkMinDamage_s{};
    gptr<const be<f32>> mCheckPower_s{};
    gptr<const be<f32>> mHighDamageAddSpd_s{};
    gptr<const be<f32>> mLowDamageAddSpd_s{};
    gptr<const be<f32>> mShootAddSpd_s{};
    sead::SafeString mResetASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletRoot, mAtkMinDamage_s, 0x34);
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletRoot, mCheckPower_s, 0x38);
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletRoot, mHighDamageAddSpd_s, 0x3c);
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletRoot, mLowDamageAddSpd_s, 0x40);
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletRoot, mShootAddSpd_s, 0x44);
        BOTW_CHECK_OFFSET(RemainsWaterChaseBulletRoot, mResetASName_s, 0x48);
    }
};
BOTW_CHECK_SIZE(RemainsWaterChaseBulletRoot, 0x50);

} // namespace uking::ai
