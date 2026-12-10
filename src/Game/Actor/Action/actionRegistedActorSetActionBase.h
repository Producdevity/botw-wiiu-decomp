// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RegistedActorSetActionBase : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x290]{};
    gptr<const be<bool>> mTeachSelfRegistedActor_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RegistedActorSetActionBase, mTeachSelfRegistedActor_s, 0x2a0);
    }
};
BOTW_CHECK_SIZE(RegistedActorSetActionBase, 0x2a4);

} // namespace uking::action
