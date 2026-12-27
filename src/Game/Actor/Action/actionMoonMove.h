// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class MoonMove : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x04);
    gptr<void> mEffectHandle1{};
    be<u32> mEffectGen1{};
    gptr<void> mEffectHandle2{};
    be<u32> mEffectGen2{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MoonMove, mEffectHandle1, 0x14);
        BOTW_CHECK_OFFSET(MoonMove, mEffectGen1, 0x18);
        BOTW_CHECK_OFFSET(MoonMove, mEffectHandle2, 0x1c);
        BOTW_CHECK_OFFSET(MoonMove, mEffectGen2, 0x20);
    }
};
BOTW_CHECK_SIZE(MoonMove, 0x24);

} // namespace uking::action
