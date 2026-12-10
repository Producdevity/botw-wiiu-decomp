// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerTurnAndLookToObject : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void loadParams_();

  protected:
    u8 mStatePad[0x70]{};
    gptr<be<bool>> mIsUseSlowTurn_d{};
    gptr<be<bool>> mIsTurnToLookAtPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerTurnAndLookToObject, mIsUseSlowTurn_d, 0x80);
        BOTW_CHECK_OFFSET(PlayerTurnAndLookToObject, mIsTurnToLookAtPos_d, 0x84);
    }
};
BOTW_CHECK_SIZE(PlayerTurnAndLookToObject, 0x88);

} // namespace uking::action
