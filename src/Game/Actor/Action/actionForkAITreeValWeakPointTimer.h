// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkAITreeValWeakPointTimer : public ksys::act::ai::Action {
  public:
    void calc_();
    void loadParams_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x8);
    gptr<const be<s32>> mTimer_s{};
    gptr<void> mWeakPointCounter_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkAITreeValWeakPointTimer, mTimer_s, 0x18);
        BOTW_CHECK_OFFSET(ForkAITreeValWeakPointTimer, mWeakPointCounter_a, 0x1c);
    }
};
BOTW_CHECK_SIZE(ForkAITreeValWeakPointTimer, 0x20);

} // namespace uking::action
