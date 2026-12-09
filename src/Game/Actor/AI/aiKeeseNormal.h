// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class KeeseNormal : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x284]{};
    gptr<const be<f32>> mRoamHeightFromGlowObj_s{};
    gptr<const be<bool>> mIsCreateOnFace_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(KeeseNormal, mRoamHeightFromGlowObj_s, 0x2a4);
        BOTW_CHECK_OFFSET(KeeseNormal, mIsCreateOnFace_m, 0x2a8);
    }
};
BOTW_CHECK_SIZE(KeeseNormal, 0x2ac);

} // namespace uking::ai
