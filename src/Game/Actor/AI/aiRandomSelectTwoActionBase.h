// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class RandomSelectTwoActionBase : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool isFinished() const;
    bool isFailed() const;

  protected:
    gptr<const be<s32>> mCorrectRateToA_s{};
    gptr<const be<s32>> mCorrectRateToB_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RandomSelectTwoActionBase, mCorrectRateToA_s, 0x20);
        BOTW_CHECK_OFFSET(RandomSelectTwoActionBase, mCorrectRateToB_s, 0x24);
    }
};
BOTW_CHECK_SIZE(RandomSelectTwoActionBase, 0x28);

} // namespace uking::ai
