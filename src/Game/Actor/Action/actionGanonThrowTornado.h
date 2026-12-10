// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GanonThrowTornado : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mInitVelocity_s{};
    gptr<const be<f32>> mCreateHeight_s{};
    sead::SafeString mASName_s{};
    gptr<const sead::Vector3f> mAppearOffset_s{};
    sead::SafeString mThrowPartsName_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonThrowTornado, mInitVelocity_s, 0x10);
        BOTW_CHECK_OFFSET(GanonThrowTornado, mCreateHeight_s, 0x14);
        BOTW_CHECK_OFFSET(GanonThrowTornado, mASName_s, 0x18);
        BOTW_CHECK_OFFSET(GanonThrowTornado, mAppearOffset_s, 0x20);
        BOTW_CHECK_OFFSET(GanonThrowTornado, mThrowPartsName_d, 0x24);
        BOTW_CHECK_OFFSET(GanonThrowTornado, mTargetPos_d, 0x2c);
        BOTW_CHECK_OFFSET(GanonThrowTornado, mTargetActor_d, 0x30);
    }
};
BOTW_CHECK_SIZE(GanonThrowTornado, 0x34);

} // namespace uking::action
