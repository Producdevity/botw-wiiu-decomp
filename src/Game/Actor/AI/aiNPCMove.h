// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NPCMove : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mTerritoryRange_s{};
    sead::SafeString mDestination_s{};
    sead::SafeString mMoveEndASName_s{};
    u8 mPad34[7]{};
    be<u8> mIsSpecialNpc{};
    u8 mPad3c[0x158]{};
    gptr<void> mNpc{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCMove, mTerritoryRange_s, 0x20);
        BOTW_CHECK_OFFSET(NPCMove, mDestination_s, 0x24);
        BOTW_CHECK_OFFSET(NPCMove, mMoveEndASName_s, 0x2c);
        BOTW_CHECK_OFFSET(NPCMove, mIsSpecialNpc, 0x3b);
        BOTW_CHECK_OFFSET(NPCMove, mNpc, 0x194);
    }
};
BOTW_CHECK_SIZE(NPCMove, 0x198);

} // namespace uking::ai
