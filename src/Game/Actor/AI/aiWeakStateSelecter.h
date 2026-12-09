// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WeakStateSelecter : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFinished() const;
    bool isFailed() const;

  protected:
    gptr<const be<bool>> mIsAlwaysUpdate_s{};
    gptr<be<bool>> mIsWeakPointAppearMode_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WeakStateSelecter, mIsAlwaysUpdate_s, 0x20);
        BOTW_CHECK_OFFSET(WeakStateSelecter, mIsWeakPointAppearMode_a, 0x24);
    }
};
BOTW_CHECK_SIZE(WeakStateSelecter, 0x28);

} // namespace uking::ai
