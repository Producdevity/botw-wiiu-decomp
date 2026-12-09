// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LandOnCeil : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mRotRatio_s{};
    gptr<const be<f32>> mGravityScale_s{};
    gptr<const be<bool>> mIsCreateOnFace_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LandOnCeil, mRotRatio_s, 0x10);
        BOTW_CHECK_OFFSET(LandOnCeil, mGravityScale_s, 0x14);
        BOTW_CHECK_OFFSET(LandOnCeil, mIsCreateOnFace_m, 0x18);
    }
};
BOTW_CHECK_SIZE(LandOnCeil, 0x1c);

} // namespace uking::action
