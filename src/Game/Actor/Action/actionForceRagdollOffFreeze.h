// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForceRagdollOffFreeze : public ksys::act::ai::Action {
  public:
    static void destroy(ForceRagdollOffFreeze* self, u32 flags);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x30);
    gptr<void> mCRBOffsetUnit_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForceRagdollOffFreeze, mCRBOffsetUnit_a, 0x40);
    }
};
BOTW_CHECK_SIZE(ForceRagdollOffFreeze, 0x44);

} // namespace uking::action
