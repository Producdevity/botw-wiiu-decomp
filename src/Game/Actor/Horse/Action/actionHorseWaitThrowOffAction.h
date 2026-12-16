// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseWaitThrowOffAction : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mSucceedGear_s{};
    gptr<const be<bool>> mSetRideAttentionInvalid_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseWaitThrowOffAction, mSucceedGear_s, 0x10);
        BOTW_CHECK_OFFSET(HorseWaitThrowOffAction, mSetRideAttentionInvalid_s, 0x14);
    }
};
BOTW_CHECK_SIZE(HorseWaitThrowOffAction, 0x18);

} // namespace uking::action
