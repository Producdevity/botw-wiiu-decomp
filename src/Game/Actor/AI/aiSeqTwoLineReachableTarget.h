// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SeqTwoLineReachableTarget : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mReachableCheckType1_s{};
    gptr<const be<s32>> mReachableCheckType2_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SeqTwoLineReachableTarget, mReachableCheckType1_s, 0x20);
        BOTW_CHECK_OFFSET(SeqTwoLineReachableTarget, mReachableCheckType2_s, 0x24);
    }
};
BOTW_CHECK_SIZE(SeqTwoLineReachableTarget, 0x28);

} // namespace uking::ai
