// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WizzrobeChanceTime : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x18]{};
    gptr<const be<f32>> mDefaultCounter_s{};
    gptr<const be<f32>> mDamageCounter_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WizzrobeChanceTime, mDefaultCounter_s, 0x28);
        BOTW_CHECK_OFFSET(WizzrobeChanceTime, mDamageCounter_s, 0x2c);
        BOTW_CHECK_OFFSET(WizzrobeChanceTime, mASName_s, 0x30);
    }
};
BOTW_CHECK_SIZE(WizzrobeChanceTime, 0x38);

} // namespace uking::action
