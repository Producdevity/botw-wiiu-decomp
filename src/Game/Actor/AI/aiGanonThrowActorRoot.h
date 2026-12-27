// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GanonThrowActorRoot : public ksys::act::ai::Ai {
  public:
    static void destroy(GanonThrowActorRoot* self, u32 flags);
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mAttackDamage_s{};
    gptr<const be<s32>> mAtMinDamage_s{};
    gptr<const be<s32>> mAddAtackPower_s{};
    gptr<const be<bool>> mIsThrowQuick_s{};
    gptr<const be<bool>> mIsWaitBulletDelete_s{};
    gptr<const be<bool>> mIsSetSystemGroupHandler_s{};
    gptr<const be<bool>> mIsSendDeleteMessageAtLeave_s{};
    sead::SafeString mThrowActorName_s{};
    sead::SafeString mRegisterPartsName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mViewPos_d{};
    u8 mFlag54{};
    BOTW_PAD(0x55, 3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonThrowActorRoot, mAttackDamage_s, 0x20);
        BOTW_CHECK_OFFSET(GanonThrowActorRoot, mAtMinDamage_s, 0x24);
        BOTW_CHECK_OFFSET(GanonThrowActorRoot, mAddAtackPower_s, 0x28);
        BOTW_CHECK_OFFSET(GanonThrowActorRoot, mIsThrowQuick_s, 0x2c);
        BOTW_CHECK_OFFSET(GanonThrowActorRoot, mIsWaitBulletDelete_s, 0x30);
        BOTW_CHECK_OFFSET(GanonThrowActorRoot, mIsSetSystemGroupHandler_s, 0x34);
        BOTW_CHECK_OFFSET(GanonThrowActorRoot, mIsSendDeleteMessageAtLeave_s, 0x38);
        BOTW_CHECK_OFFSET(GanonThrowActorRoot, mThrowActorName_s, 0x3c);
        BOTW_CHECK_OFFSET(GanonThrowActorRoot, mRegisterPartsName_s, 0x44);
        BOTW_CHECK_OFFSET(GanonThrowActorRoot, mTargetPos_d, 0x4c);
        BOTW_CHECK_OFFSET(GanonThrowActorRoot, mViewPos_d, 0x50);
        BOTW_CHECK_OFFSET(GanonThrowActorRoot, mFlag54, 0x54);
    }
};
BOTW_CHECK_SIZE(GanonThrowActorRoot, 0x58);

} // namespace uking::ai
