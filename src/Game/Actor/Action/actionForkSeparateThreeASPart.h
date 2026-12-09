// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkSeparateThreeASPart : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    sead::SafeString mRootNode_s{};
    sead::SafeString mSlot1StartNode_s{};
    sead::SafeString mSlot2StartNode_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkSeparateThreeASPart, mRootNode_s, 0x10);
        BOTW_CHECK_OFFSET(ForkSeparateThreeASPart, mSlot1StartNode_s, 0x18);
        BOTW_CHECK_OFFSET(ForkSeparateThreeASPart, mSlot2StartNode_s, 0x20);
    }
};
BOTW_CHECK_SIZE(ForkSeparateThreeASPart, 0x28);

} // namespace uking::action
