// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossShootIceSplinter : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mThrowIdxOffset_s{};
    gptr<const be<f32>> mInitVelocity_s{};
    sead::SafeString mThrowASName_s{};
    sead::SafeString mBindNodeName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossShootIceSplinter, mThrowIdxOffset_s, 0x10);
        BOTW_CHECK_OFFSET(SiteBossShootIceSplinter, mInitVelocity_s, 0x14);
        BOTW_CHECK_OFFSET(SiteBossShootIceSplinter, mThrowASName_s, 0x18);
        BOTW_CHECK_OFFSET(SiteBossShootIceSplinter, mBindNodeName_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossShootIceSplinter, mTargetPos_d, 0x28);
        BOTW_CHECK_OFFSET(SiteBossShootIceSplinter, mTargetActor_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(SiteBossShootIceSplinter, 0x30);

} // namespace uking::action
