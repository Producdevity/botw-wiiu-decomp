#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SceneSoundKillDuckingAction : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    sead::SafeString mDuckerType_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SceneSoundKillDuckingAction, mDuckerType_d, 0x10);
    }
};
BOTW_CHECK_SIZE(SceneSoundKillDuckingAction, 0x18);

} // namespace uking::action
