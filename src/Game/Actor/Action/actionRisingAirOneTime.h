// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RisingAirOneTime : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x3c);
    gptr<const be<f32>> mLostCounter_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(RisingAirOneTime, mLostCounter_s, 0x4c); }
};
BOTW_CHECK_SIZE(RisingAirOneTime, 0x50);

} // namespace uking::action
