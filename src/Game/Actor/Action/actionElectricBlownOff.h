// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ElectricBlownOff : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0xc4]{};
    gptr<const be<f32>> mVoltage_s{};
    gptr<const be<s32>> mMaxTimer_s{};
    gptr<const be<s32>> mMaxKeepTimer_s{};
    sead::SafeString mElectricActorName_s{};
    sead::SafeString mElectricActorKey_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ElectricBlownOff, mVoltage_s, 0xd4);
        BOTW_CHECK_OFFSET(ElectricBlownOff, mMaxTimer_s, 0xd8);
        BOTW_CHECK_OFFSET(ElectricBlownOff, mMaxKeepTimer_s, 0xdc);
        BOTW_CHECK_OFFSET(ElectricBlownOff, mElectricActorName_s, 0xe0);
        BOTW_CHECK_OFFSET(ElectricBlownOff, mElectricActorKey_s, 0xe8);
    }
};
BOTW_CHECK_SIZE(ElectricBlownOff, 0xf0);

} // namespace uking::action
