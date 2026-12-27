// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LandHumEnemyFindBait : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();

    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x1c]{};
    gptr<const be<s32>> mRepathTime_s{};
    gptr<ksys::act::BaseProcLink> mTargetBait_d{};
    gptr<const be<bool>> mIsDropWeapon_s{};
    gptr<const be<bool>> mIsValidForceNeck_s{};
    gptr<be<bool>> mIsNotice_d{};
    u8 mStatePad50[0x18]{};
    be<f32> mWaitTimer68{};
    be<s32> mWaitMin6C{};
    be<s32> mWaitMax70{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LandHumEnemyFindBait, mRepathTime_s, 0x3c);
        BOTW_CHECK_OFFSET(LandHumEnemyFindBait, mTargetBait_d, 0x40);
        BOTW_CHECK_OFFSET(LandHumEnemyFindBait, mIsDropWeapon_s, 0x44);
        BOTW_CHECK_OFFSET(LandHumEnemyFindBait, mIsValidForceNeck_s, 0x48);
        BOTW_CHECK_OFFSET(LandHumEnemyFindBait, mIsNotice_d, 0x4c);
        BOTW_CHECK_OFFSET(LandHumEnemyFindBait, mWaitTimer68, 0x68);
        BOTW_CHECK_OFFSET(LandHumEnemyFindBait, mWaitMin6C, 0x6c);
        BOTW_CHECK_OFFSET(LandHumEnemyFindBait, mWaitMax70, 0x70);
    }
};
BOTW_CHECK_SIZE(LandHumEnemyFindBait, 0x74);

} // namespace uking::ai
