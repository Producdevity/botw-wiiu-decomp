// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class InitFromInCarryBoxSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

    bool isFinished() const;
    bool isFailed() const;

  protected:
    gptr<const be<bool>> mIsResetInCarryBoxFlag_s{};
    gptr<be<bool>> mIsInitFromCarryBox_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(InitFromInCarryBoxSelect, mIsResetInCarryBoxFlag_s, 0x20);
        BOTW_CHECK_OFFSET(InitFromInCarryBoxSelect, mIsInitFromCarryBox_a, 0x24);
    }
};
BOTW_CHECK_SIZE(InitFromInCarryBoxSelect, 0x28);

} // namespace uking::ai
