#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SceneSoundNotifyTalkAction : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    sead::SafeString mCtrlType_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SceneSoundNotifyTalkAction, mCtrlType_d, 0x10);
    }
};
BOTW_CHECK_SIZE(SceneSoundNotifyTalkAction, 0x18);

} // namespace uking::action
