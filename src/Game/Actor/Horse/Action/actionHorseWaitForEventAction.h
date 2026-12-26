// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseWaitForEventAction : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();
    void calc_();

  protected:
    gptr<be<bool>> mIsAngryEnable_d{};
    gptr<be<bool>> mIsEatEnable_d{};
    gptr<be<bool>> mIsLoveEnable_d{};
    gptr<be<bool>> mHasToCue_d{};
    gptr<be<bool>> mIsNoMorph_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseWaitForEventAction, mIsAngryEnable_d, 0x10);
        BOTW_CHECK_OFFSET(HorseWaitForEventAction, mIsEatEnable_d, 0x14);
        BOTW_CHECK_OFFSET(HorseWaitForEventAction, mIsLoveEnable_d, 0x18);
        BOTW_CHECK_OFFSET(HorseWaitForEventAction, mHasToCue_d, 0x1c);
        BOTW_CHECK_OFFSET(HorseWaitForEventAction, mIsNoMorph_d, 0x20);
    }
};
BOTW_CHECK_SIZE(HorseWaitForEventAction, 0x24);

} // namespace uking::action
