// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkGanonBeastBeamShoot : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mBeamRange_s{};
    sead::SafeString mBeamBoneName_s{};
    sead::SafeString mBeamActorKey_s{};
    sead::SafeString mBeamActorName_s{};
    gptr<const sead::Vector3f> mMuzzleOffset_s{};
    gptr<const sead::Vector3f> mBeamDir_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkGanonBeastBeamShoot, mBeamRange_s, 0x10);
        BOTW_CHECK_OFFSET(ForkGanonBeastBeamShoot, mBeamBoneName_s, 0x14);
        BOTW_CHECK_OFFSET(ForkGanonBeastBeamShoot, mBeamActorKey_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkGanonBeastBeamShoot, mBeamActorName_s, 0x24);
        BOTW_CHECK_OFFSET(ForkGanonBeastBeamShoot, mMuzzleOffset_s, 0x2c);
        BOTW_CHECK_OFFSET(ForkGanonBeastBeamShoot, mBeamDir_s, 0x30);
    }
};
BOTW_CHECK_SIZE(ForkGanonBeastBeamShoot, 0x34);

} // namespace uking::action
