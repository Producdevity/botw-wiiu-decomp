// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GuardianMiniGuardNavMeshWalk : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x64);
    gptr<const be<s32>> mASSlot_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianMiniGuardNavMeshWalk, mASSlot_s, 0x74);
        BOTW_CHECK_OFFSET(GuardianMiniGuardNavMeshWalk, mASName_s, 0x78);
    }
};
BOTW_CHECK_SIZE(GuardianMiniGuardNavMeshWalk, 0x80);

} // namespace uking::action
