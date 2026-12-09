#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class MusicianSpotBgmTriggerAction : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x18];
};
BOTW_CHECK_SIZE(MusicianSpotBgmTriggerAction, 0x28);

} // namespace uking::action
