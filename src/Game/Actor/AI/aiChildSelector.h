// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ChildSelector : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFinished() const;

  protected:
    gptr<const be<bool>> mIsNoChildForceEnd_s{};
    gptr<const be<bool>> mIsCheckEveryFrame_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ChildSelector, mIsNoChildForceEnd_s, 0x20);
        BOTW_CHECK_OFFSET(ChildSelector, mIsCheckEveryFrame_s, 0x24);
    }
};
BOTW_CHECK_SIZE(ChildSelector, 0x28);

} // namespace uking::ai
