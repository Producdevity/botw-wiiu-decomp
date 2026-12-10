// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GrabAttack : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x18);
    sead::SafeString mASName_s{};
    sead::SafeString mAtRigidBodyName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GrabAttack, mASName_s, 0x28);
        BOTW_CHECK_OFFSET(GrabAttack, mAtRigidBodyName_s, 0x30);
    }
};
BOTW_CHECK_SIZE(GrabAttack, 0x38);

} // namespace uking::action
