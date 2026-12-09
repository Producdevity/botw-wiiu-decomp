#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCArtistAnchorWait : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x60];
};
BOTW_CHECK_SIZE(NPCArtistAnchorWait, 0x70);

} // namespace uking::action
