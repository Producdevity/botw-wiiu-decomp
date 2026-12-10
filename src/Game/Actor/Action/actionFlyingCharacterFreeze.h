// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class FlyingCharacterFreeze : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    bool init_(sead::Heap* heap);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x40);
    gptr<const be<f32>> mStopTime_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(FlyingCharacterFreeze, mStopTime_s, 0x50); }
};
BOTW_CHECK_SIZE(FlyingCharacterFreeze, 0x54);

} // namespace uking::action
