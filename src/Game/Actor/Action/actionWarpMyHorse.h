// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WarpMyHorse : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<f32>> mPositionX_d{};
    gptr<be<f32>> mPositionY_d{};
    gptr<be<f32>> mPositionZ_d{};
    gptr<be<f32>> mDirection_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WarpMyHorse, mPositionX_d, 0x10);
        BOTW_CHECK_OFFSET(WarpMyHorse, mPositionY_d, 0x14);
        BOTW_CHECK_OFFSET(WarpMyHorse, mPositionZ_d, 0x18);
        BOTW_CHECK_OFFSET(WarpMyHorse, mDirection_d, 0x1c);
    }
};
BOTW_CHECK_SIZE(WarpMyHorse, 0x20);

} // namespace uking::action
