// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class DungeonMoveTagCont : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mMoveDis_m{};
    gptr<const be<f32>> mReturnDisFromCurrentPos_m{};
    gptr<const be<f32>> mReturnSpeedFromCurrentPos_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DungeonMoveTagCont, mMoveDis_m, 0x20);
        BOTW_CHECK_OFFSET(DungeonMoveTagCont, mReturnDisFromCurrentPos_m, 0x24);
        BOTW_CHECK_OFFSET(DungeonMoveTagCont, mReturnSpeedFromCurrentPos_m, 0x28);
    }
};
BOTW_CHECK_SIZE(DungeonMoveTagCont, 0x2c);

} // namespace uking::ai
