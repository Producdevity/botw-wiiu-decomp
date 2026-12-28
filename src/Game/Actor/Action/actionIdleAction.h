// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class IdleAction : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<bool>> mDisablePhysics_d{};
    be<u8> mSavedPhysicsDisabled{};
    BOTW_PAD(0x15, 0x3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(IdleAction, mDisablePhysics_d, 0x10);
        BOTW_CHECK_OFFSET(IdleAction, mSavedPhysicsDisabled, 0x14);
    }
};
BOTW_CHECK_SIZE(IdleAction, 0x18);

} // namespace uking::action
