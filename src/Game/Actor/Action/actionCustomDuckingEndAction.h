#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class CustomDuckingEndAction : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};

} // namespace uking::action
