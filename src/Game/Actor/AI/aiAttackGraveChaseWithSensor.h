// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AttackGraveChaseWithSensor : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x1c]{};
    sead::SafeString mRigidBodyGroupName_s{};
    sead::SafeString mRigidBodyName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AttackGraveChaseWithSensor, mRigidBodyGroupName_s, 0x3c);
        BOTW_CHECK_OFFSET(AttackGraveChaseWithSensor, mRigidBodyName_s, 0x44);
    }
};
BOTW_CHECK_SIZE(AttackGraveChaseWithSensor, 0x4c);

} // namespace uking::ai
