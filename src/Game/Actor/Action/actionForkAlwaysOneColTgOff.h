// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkAlwaysOneColTgOff : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mRigidBodyName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkAlwaysOneColTgOff, mRigidBodyName_s, 0x10);
    }
};
BOTW_CHECK_SIZE(ForkAlwaysOneColTgOff, 0x18);

} // namespace uking::action
