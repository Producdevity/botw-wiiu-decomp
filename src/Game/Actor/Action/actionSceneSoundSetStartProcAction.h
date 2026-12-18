#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SceneSoundSetStartProcAction : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    sead::SafeString mBgmCtrlType_d{};
    sead::SafeString mSeCtrlType_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SceneSoundSetStartProcAction, mBgmCtrlType_d, 0x10);
        BOTW_CHECK_OFFSET(SceneSoundSetStartProcAction, mSeCtrlType_d, 0x18);
    }
};
BOTW_CHECK_SIZE(SceneSoundSetStartProcAction, 0x20);

} // namespace uking::action
