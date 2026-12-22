// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerTurnAndLookToObjectNow : public ksys::act::ai::Action {
  public:
    static PlayerTurnAndLookToObjectNow* construct(PlayerTurnAndLookToObjectNow* self,
                                                   const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool init_(sead::Heap* heap);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x14);
    be<u32> mTurnState{};
    be<u32> mLookMode{};
    BOTW_PAD(0x2c, 0x0d);
    be<u8> mLookFlag39{};
    BOTW_PAD(0x3a, 0x02);
    u8 mField3c[0x08]{};
    u8 mField44[0x3c]{};
    be<u8> mTurnReady{};
    BOTW_PAD(0x81, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerTurnAndLookToObjectNow, mTurnState, 0x24);
        BOTW_CHECK_OFFSET(PlayerTurnAndLookToObjectNow, mLookMode, 0x28);
        BOTW_CHECK_OFFSET(PlayerTurnAndLookToObjectNow, mLookFlag39, 0x39);
        BOTW_CHECK_OFFSET(PlayerTurnAndLookToObjectNow, mField3c, 0x3c);
        BOTW_CHECK_OFFSET(PlayerTurnAndLookToObjectNow, mField44, 0x44);
        BOTW_CHECK_OFFSET(PlayerTurnAndLookToObjectNow, mTurnReady, 0x80);
    }
};
BOTW_CHECK_SIZE(PlayerTurnAndLookToObjectNow, 0x84);

} // namespace uking::action
