// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerTurnAndLookToObject : public ksys::act::ai::Action {
  public:
    static PlayerTurnAndLookToObject* construct(PlayerTurnAndLookToObject* self,
                                                const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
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
    be<u8> mTurnFlag{};
    be<u8> mLookFlag{};
    BOTW_PAD(0x8a, 0x2);
    u8 mTempStr[0x4c]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerTurnAndLookToObject, mIsUseSlowTurn_d, 0x80);
        BOTW_CHECK_OFFSET(PlayerTurnAndLookToObject, mIsTurnToLookAtPos_d, 0x84);
        BOTW_CHECK_OFFSET(PlayerTurnAndLookToObject, mTurnFlag, 0x88);
        BOTW_CHECK_OFFSET(PlayerTurnAndLookToObject, mLookFlag, 0x89);
        BOTW_CHECK_OFFSET(PlayerTurnAndLookToObject, mTempStr, 0x8c);
    }
};
BOTW_CHECK_SIZE(PlayerTurnAndLookToObject, 0xd8);

} // namespace uking::action
