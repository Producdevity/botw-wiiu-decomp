// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ElectricAttack : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x24]{};
    gptr<const be<f32>> mVoltage_s{};
    gptr<const be<s32>> mMaxTimer_s{};
    gptr<const be<s32>> mMaxKeepTimer_s{};
    gptr<const be<s32>> mHitAfterTime_s{};
    sead::SafeString mElectricActorName_s{};
    sead::SafeString mElectricActorKey_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ElectricAttack, mVoltage_s, 0x34);
        BOTW_CHECK_OFFSET(ElectricAttack, mMaxTimer_s, 0x38);
        BOTW_CHECK_OFFSET(ElectricAttack, mMaxKeepTimer_s, 0x3c);
        BOTW_CHECK_OFFSET(ElectricAttack, mHitAfterTime_s, 0x40);
        BOTW_CHECK_OFFSET(ElectricAttack, mElectricActorName_s, 0x44);
        BOTW_CHECK_OFFSET(ElectricAttack, mElectricActorKey_s, 0x4c);
    }
};
BOTW_CHECK_SIZE(ElectricAttack, 0x54);

} // namespace uking::action
