#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SpotBgmTriggerAction : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    sead::SafeString mSound_d{};
    gptr<const be<bool>> mIsStopWithoutReductionY_m{};
    sead::SafeString mSound_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SpotBgmTriggerAction, mSound_d, 0x10);
        BOTW_CHECK_OFFSET(SpotBgmTriggerAction, mIsStopWithoutReductionY_m, 0x18);
        BOTW_CHECK_OFFSET(SpotBgmTriggerAction, mSound_m, 0x1c);
    }
};
BOTW_CHECK_SIZE(SpotBgmTriggerAction, 0x24);

} // namespace uking::action
