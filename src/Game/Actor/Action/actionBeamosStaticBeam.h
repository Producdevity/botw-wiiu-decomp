// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BeamosStaticBeam : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x14]{};
    gptr<const be<f32>> mBeamRange_s{};
    gptr<const be<f32>> mBeamSpeed_s{};
    gptr<const be<bool>> mUseDynamicCutting_s{};
    sead::SafeString mBeamBoneName_s{};
    sead::SafeString mBeamActorName_s{};
    sead::SafeString mBeamActorKey_s{};
    gptr<const sead::Vector3f> mMuzzleOffset_s{};
    gptr<const sead::Vector3f> mBeamDirection_s{};
    gptr<const be<f32>> mBeamRange_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BeamosStaticBeam, mBeamRange_s, 0x24);
        BOTW_CHECK_OFFSET(BeamosStaticBeam, mBeamSpeed_s, 0x28);
        BOTW_CHECK_OFFSET(BeamosStaticBeam, mUseDynamicCutting_s, 0x2c);
        BOTW_CHECK_OFFSET(BeamosStaticBeam, mBeamBoneName_s, 0x30);
        BOTW_CHECK_OFFSET(BeamosStaticBeam, mBeamActorName_s, 0x38);
        BOTW_CHECK_OFFSET(BeamosStaticBeam, mBeamActorKey_s, 0x40);
        BOTW_CHECK_OFFSET(BeamosStaticBeam, mMuzzleOffset_s, 0x48);
        BOTW_CHECK_OFFSET(BeamosStaticBeam, mBeamDirection_s, 0x4c);
        BOTW_CHECK_OFFSET(BeamosStaticBeam, mBeamRange_m, 0x50);
    }
};
BOTW_CHECK_SIZE(BeamosStaticBeam, 0x54);

} // namespace uking::action
