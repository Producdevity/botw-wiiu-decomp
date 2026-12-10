#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DummyAction : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};

} // namespace uking::action
