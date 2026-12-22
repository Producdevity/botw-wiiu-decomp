// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class OwnedHorseObserveAction : public ksys::act::ai::Action {
  public:
    struct StateEntry {
        be<s32> mValue{};
        u8 mFlag{};
        BOTW_PAD(0x05, 0x03);
    };
    BOTW_CHECK_SIZE(StateEntry, 0x08);

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0xc);
    sead::SafeString mSaveFlag_m{};
    be<s32> mStateCount{};
    gptr<StateEntry> mStates{};
    u8 mFlag2c{};
    u8 mFlag2d{};
    BOTW_PAD(0x2e, 0x02);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OwnedHorseObserveAction, mSaveFlag_m, 0x1c);
        BOTW_CHECK_OFFSET(OwnedHorseObserveAction, mStateCount, 0x24);
        BOTW_CHECK_OFFSET(OwnedHorseObserveAction, mStates, 0x28);
        BOTW_CHECK_OFFSET(OwnedHorseObserveAction, mFlag2c, 0x2c);
        BOTW_CHECK_OFFSET(OwnedHorseObserveAction, mFlag2d, 0x2d);
    }
};
BOTW_CHECK_SIZE(OwnedHorseObserveAction, 0x30);

} // namespace uking::action
