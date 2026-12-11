// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RemainsWindBarrier : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<void> mBody10{};
    gptr<void> mBody14{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainsWindBarrier, mBody10, 0x10);
        BOTW_CHECK_OFFSET(RemainsWindBarrier, mBody14, 0x14);
    }
};
BOTW_CHECK_SIZE(RemainsWindBarrier, 0x18);

} // namespace uking::action
