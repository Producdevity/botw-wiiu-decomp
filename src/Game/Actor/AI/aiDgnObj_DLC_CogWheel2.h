// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class DgnObj_DLC_CogWheel2 : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    bool handleMessage_(const ksys::Message* message);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mSub20[0x18]{};
    gptr<const be<bool>> mCorrectConstraint_s{};
    gptr<const be<f32>> mGearRatio_m{};
    gptr<const be<bool>> mRegistFromBeginning_m{};
    gptr<const be<bool>> mJoinSystemGroup_m{};
    gptr<be<f32>> mRotationOffset_a{};
    gptr<void> mSub4C{};
    be<f32> mVec50[3]{};
    be<u32> mField5C{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel2, mSub20, 0x20);
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel2, mCorrectConstraint_s, 0x38);
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel2, mGearRatio_m, 0x3c);
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel2, mRegistFromBeginning_m, 0x40);
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel2, mJoinSystemGroup_m, 0x44);
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel2, mRotationOffset_a, 0x48);
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel2, mSub4C, 0x4c);
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel2, mVec50, 0x50);
        BOTW_CHECK_OFFSET(DgnObj_DLC_CogWheel2, mField5C, 0x5c);
    }
};
BOTW_CHECK_SIZE(DgnObj_DLC_CogWheel2, 0x60);

} // namespace uking::ai
