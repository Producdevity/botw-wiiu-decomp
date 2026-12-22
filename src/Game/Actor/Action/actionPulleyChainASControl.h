// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PulleyChainASControl : public ksys::act::ai::Action {
  public:
    static PulleyChainASControl* construct(PulleyChainASControl* self, const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mTargetIdx_s{};
    gptr<const be<s32>> mSeqBankIdx_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PulleyChainASControl, mTargetIdx_s, 0x10);
        BOTW_CHECK_OFFSET(PulleyChainASControl, mSeqBankIdx_s, 0x14);
        BOTW_CHECK_OFFSET(PulleyChainASControl, mASName_s, 0x18);
    }
};
BOTW_CHECK_SIZE(PulleyChainASControl, 0x20);

} // namespace uking::action
