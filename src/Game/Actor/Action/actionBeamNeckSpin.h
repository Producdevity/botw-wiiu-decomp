// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BeamNeckSpin : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x2c]{};
    gptr<const be<f32>> mBeamRange_s{};
    sead::SafeString mBeamBoneName_s{};
    sead::SafeString mBeamActorKey_s{};
    sead::SafeString mBeamActorName_s{};
    gptr<const sead::Vector3f> mMuzzleOffset_s{};
    gptr<const sead::Vector3f> mBeamDirection_s{};
    gptr<const be<f32>> mBeamRange_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BeamNeckSpin, mBeamRange_s, 0x3c);
        BOTW_CHECK_OFFSET(BeamNeckSpin, mBeamBoneName_s, 0x40);
        BOTW_CHECK_OFFSET(BeamNeckSpin, mBeamActorKey_s, 0x48);
        BOTW_CHECK_OFFSET(BeamNeckSpin, mBeamActorName_s, 0x50);
        BOTW_CHECK_OFFSET(BeamNeckSpin, mMuzzleOffset_s, 0x58);
        BOTW_CHECK_OFFSET(BeamNeckSpin, mBeamDirection_s, 0x5c);
        BOTW_CHECK_OFFSET(BeamNeckSpin, mBeamRange_m, 0x60);
    }
};
BOTW_CHECK_SIZE(BeamNeckSpin, 0x64);

} // namespace uking::action
