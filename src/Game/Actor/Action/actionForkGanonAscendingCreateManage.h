// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkGanonAscendingCreateManage : public ksys::act::ai::Action {
  public:
    static ForkGanonAscendingCreateManage* construct(ForkGanonAscendingCreateManage* self,
                                                     const InitArg* arg);
    bool init_(sead::Heap* heap);
    void calc_();
    bool hasUpdateForPreDeleteCb();
    bool updateForPreDelete();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

  protected:
    gptr<const be<s32>> mMaxNum_s{};
    sead::SafeString mCreateGrudgeName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkGanonAscendingCreateManage, mMaxNum_s, 0x10);
        BOTW_CHECK_OFFSET(ForkGanonAscendingCreateManage, mCreateGrudgeName_s, 0x14);
    }
};
BOTW_CHECK_SIZE(ForkGanonAscendingCreateManage, 0x1c);

} // namespace uking::action
