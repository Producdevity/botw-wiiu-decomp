#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GroupDisallowEmitAction : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    sead::SafeString mGroupName_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(GroupDisallowEmitAction, mGroupName_d, 0x10); }
};
BOTW_CHECK_SIZE(GroupDisallowEmitAction, 0x18);

} // namespace uking::action
