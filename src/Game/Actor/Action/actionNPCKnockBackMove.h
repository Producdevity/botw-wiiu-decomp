// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCKnockBackMove : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mASKeyName_s{};
    gptr<sead::Vector3f> mMoveDir_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCKnockBackMove, mASKeyName_s, 0x10);
        BOTW_CHECK_OFFSET(NPCKnockBackMove, mMoveDir_d, 0x18);
    }
};
BOTW_CHECK_SIZE(NPCKnockBackMove, 0x1c);

} // namespace uking::action
