// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkEmitChmFieldByContact : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x4c);
    sead::SafeString mRigidBodyName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkEmitChmFieldByContact, mRigidBodyName_s, 0x5c);
    }
};
BOTW_CHECK_SIZE(ForkEmitChmFieldByContact, 0x64);

} // namespace uking::action
