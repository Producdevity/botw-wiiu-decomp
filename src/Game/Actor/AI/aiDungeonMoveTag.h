// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class DungeonMoveTag : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mInitDgnMoveDis_m{};
    gptr<const be<f32>> mMoveDis_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DungeonMoveTag, mInitDgnMoveDis_m, 0x20);
        BOTW_CHECK_OFFSET(DungeonMoveTag, mMoveDis_m, 0x24);
    }
};
BOTW_CHECK_SIZE(DungeonMoveTag, 0x28);

} // namespace uking::ai
