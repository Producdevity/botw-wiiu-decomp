// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkAerialAcrobatics : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mSpeedKeepRatio_s{};
    gptr<const be<f32>> mRotSpeedKeepRatio_s{};
    gptr<const be<f32>> mMinGravityScale_s{};
    gptr<const be<f32>> mGravityPer_s{};
    gptr<const be<f32>> mRetGravityPer_s{};
    gptr<const be<bool>> mIsStopGravitySpeed_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkAerialAcrobatics, mSpeedKeepRatio_s, 0x10);
        BOTW_CHECK_OFFSET(ForkAerialAcrobatics, mRotSpeedKeepRatio_s, 0x14);
        BOTW_CHECK_OFFSET(ForkAerialAcrobatics, mMinGravityScale_s, 0x18);
        BOTW_CHECK_OFFSET(ForkAerialAcrobatics, mGravityPer_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkAerialAcrobatics, mRetGravityPer_s, 0x20);
        BOTW_CHECK_OFFSET(ForkAerialAcrobatics, mIsStopGravitySpeed_s, 0x24);
    }
};
BOTW_CHECK_SIZE(ForkAerialAcrobatics, 0x28);

} // namespace uking::action
