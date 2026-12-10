// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkGanonBeastBeamShoot : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mBeamRange_s{};
    sead::SafeString mBeamBoneName_s{};
    sead::SafeString mBeamActorKey_s{};
    sead::SafeString mBeamActorName_s{};
    gptr<const sead::Vector3f> mMuzzleOffset_s{};
    gptr<const sead::Vector3f> mBeamDir_s{};
    u8 mBeamCtrl[0x0c]{};
    sead::Vector3f mSavedMuzzleOffset{};
    BOTW_PAD(0x4c, 0x80);
    be<bool> mBeamActive{};
    BOTW_PAD(0xcd, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkGanonBeastBeamShoot, mBeamRange_s, 0x10);
        BOTW_CHECK_OFFSET(ForkGanonBeastBeamShoot, mBeamBoneName_s, 0x14);
        BOTW_CHECK_OFFSET(ForkGanonBeastBeamShoot, mBeamActorKey_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkGanonBeastBeamShoot, mBeamActorName_s, 0x24);
        BOTW_CHECK_OFFSET(ForkGanonBeastBeamShoot, mMuzzleOffset_s, 0x2c);
        BOTW_CHECK_OFFSET(ForkGanonBeastBeamShoot, mBeamDir_s, 0x30);
        BOTW_CHECK_OFFSET(ForkGanonBeastBeamShoot, mBeamCtrl, 0x34);
        BOTW_CHECK_OFFSET(ForkGanonBeastBeamShoot, mSavedMuzzleOffset, 0x40);
        BOTW_CHECK_OFFSET(ForkGanonBeastBeamShoot, mBeamActive, 0xcc);
    }
};
BOTW_CHECK_SIZE(ForkGanonBeastBeamShoot, 0xd0);

} // namespace uking::action
