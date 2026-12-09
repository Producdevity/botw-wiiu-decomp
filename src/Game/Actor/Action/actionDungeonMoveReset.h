// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DungeonMoveReset : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mAccel_s{};
    gptr<be<f32>> mDynMoveDis_d{};
    gptr<be<f32>> mDynMoveSpeed_d{};
    gptr<const be<s32>> mInitDgnPriority_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DungeonMoveReset, mAccel_s, 0x10);
        BOTW_CHECK_OFFSET(DungeonMoveReset, mDynMoveDis_d, 0x14);
        BOTW_CHECK_OFFSET(DungeonMoveReset, mDynMoveSpeed_d, 0x18);
        BOTW_CHECK_OFFSET(DungeonMoveReset, mInitDgnPriority_m, 0x1c);
    }
};
BOTW_CHECK_SIZE(DungeonMoveReset, 0x20);

} // namespace uking::action
