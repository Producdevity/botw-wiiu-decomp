// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BeeDamaged : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<s32>> mTime_s{};
    gptr<const be<f32>> mSubActorSpeed_s{};
    gptr<const be<f32>> mAddYSpeed_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BeeDamaged, mTime_s, 0x10);
        BOTW_CHECK_OFFSET(BeeDamaged, mSubActorSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(BeeDamaged, mAddYSpeed_s, 0x18);
    }
};
BOTW_CHECK_SIZE(BeeDamaged, 0x1c);

} // namespace uking::action
