// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerWarpEffectValueSetter : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mChangeType_d{};
    gptr<be<f32>> mSetFrame_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerWarpEffectValueSetter, mChangeType_d, 0x10);
        BOTW_CHECK_OFFSET(PlayerWarpEffectValueSetter, mSetFrame_d, 0x14);
    }
};
BOTW_CHECK_SIZE(PlayerWarpEffectValueSetter, 0x18);

} // namespace uking::action
