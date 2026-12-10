#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventBgmStartAction : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    sead::SafeString mBgmName_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(EventBgmStartAction, mBgmName_d, 0x10); }
};
BOTW_CHECK_SIZE(EventBgmStartAction, 0x18);

} // namespace uking::action
