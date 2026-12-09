// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GanonBeastDamageASPlay : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x18]{};
    gptr<const be<bool>> mIsStateChange_s{};
    gptr<be<s32>> mLastDamageWeakPointIdx_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonBeastDamageASPlay, mIsStateChange_s, 0x28);
        BOTW_CHECK_OFFSET(GanonBeastDamageASPlay, mLastDamageWeakPointIdx_a, 0x2c);
    }
};
BOTW_CHECK_SIZE(GanonBeastDamageASPlay, 0x30);

} // namespace uking::action
