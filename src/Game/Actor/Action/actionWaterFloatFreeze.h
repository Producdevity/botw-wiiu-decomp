// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WaterFloatFreeze : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x2c);
    gptr<be<bool>> mIsKeepFreeze_a{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(WaterFloatFreeze, mIsKeepFreeze_a, 0x3c); }
};
BOTW_CHECK_SIZE(WaterFloatFreeze, 0x40);

} // namespace uking::action
