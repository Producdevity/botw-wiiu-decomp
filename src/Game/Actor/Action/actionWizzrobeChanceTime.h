// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WizzrobeChanceTime : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x18]{};
    gptr<const be<f32>> mDefaultCounter_s{};
    gptr<const be<f32>> mDamageCounter_s{};
    sead::SafeString mASName_s{};
    gptr<ksys::act::Actor> mTimerActor{};
    be<f32> mCounter{};
    be<f32> mInitialCounter{};
    be<f32> mRate{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WizzrobeChanceTime, mDefaultCounter_s, 0x28);
        BOTW_CHECK_OFFSET(WizzrobeChanceTime, mDamageCounter_s, 0x2c);
        BOTW_CHECK_OFFSET(WizzrobeChanceTime, mASName_s, 0x30);
        BOTW_CHECK_OFFSET(WizzrobeChanceTime, mTimerActor, 0x38);
        BOTW_CHECK_OFFSET(WizzrobeChanceTime, mCounter, 0x3c);
        BOTW_CHECK_OFFSET(WizzrobeChanceTime, mInitialCounter, 0x40);
        BOTW_CHECK_OFFSET(WizzrobeChanceTime, mRate, 0x44);
    }
};
BOTW_CHECK_SIZE(WizzrobeChanceTime, 0x48);

} // namespace uking::action
