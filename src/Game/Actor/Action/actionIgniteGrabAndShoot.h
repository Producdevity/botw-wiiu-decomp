// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class IgniteGrabAndShoot : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mRotSpd_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(IgniteGrabAndShoot, mRotSpd_s, 0x10); }
};
BOTW_CHECK_SIZE(IgniteGrabAndShoot, 0x14);

} // namespace uking::action
