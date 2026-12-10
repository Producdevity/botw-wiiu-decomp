#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class FootStepCalcOn : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    sead::SafeString mActor_d{};
    sead::SafeString mInstanceName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FootStepCalcOn, mActor_d, 0x10);
        BOTW_CHECK_OFFSET(FootStepCalcOn, mInstanceName_d, 0x18);
    }
};
BOTW_CHECK_SIZE(FootStepCalcOn, 0x20);

} // namespace uking::action
