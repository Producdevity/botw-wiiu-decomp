// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ReturnFromReactionSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

    bool isFailed() const;

  protected:
    gptr<const be<bool>> mIsChangeToNormalByFinish_s{};
    gptr<const be<bool>> mIsEnableRetFromDamage_s{};
    gptr<const be<bool>> mIsEnableRetFromGuard_s{};
    gptr<const be<bool>> mIsEnableRetFromRebound_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ReturnFromReactionSelect, mIsChangeToNormalByFinish_s, 0x20);
        BOTW_CHECK_OFFSET(ReturnFromReactionSelect, mIsEnableRetFromDamage_s, 0x24);
        BOTW_CHECK_OFFSET(ReturnFromReactionSelect, mIsEnableRetFromGuard_s, 0x28);
        BOTW_CHECK_OFFSET(ReturnFromReactionSelect, mIsEnableRetFromRebound_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(ReturnFromReactionSelect, 0x30);

} // namespace uking::ai
