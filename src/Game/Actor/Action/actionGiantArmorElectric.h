// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GiantArmorElectric : public ksys::act::ai::Action {
  public:
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x28]{};
    gptr<const be<s32>> mTimeMin_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(GiantArmorElectric, mTimeMin_s, 0x38); }
};
BOTW_CHECK_SIZE(GiantArmorElectric, 0x3c);

} // namespace uking::action
