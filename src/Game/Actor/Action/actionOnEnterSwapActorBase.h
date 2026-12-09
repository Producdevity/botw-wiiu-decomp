// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class OnEnterSwapActorBase : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    gptr<const be<bool>> mOnGroundPos_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(OnEnterSwapActorBase, mOnGroundPos_s, 0x18); }
};
BOTW_CHECK_SIZE(OnEnterSwapActorBase, 0x1c);

} // namespace uking::action
