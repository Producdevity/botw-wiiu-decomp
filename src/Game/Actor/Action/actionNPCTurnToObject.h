// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCTurnToObject : public ksys::act::ai::Action {
  public:
    void enter_();
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mObjectId_d{};
    gptr<be<f32>> mTurnDirection_d{};
    sead::SafeString mActorName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCTurnToObject, mObjectId_d, 0x10);
        BOTW_CHECK_OFFSET(NPCTurnToObject, mTurnDirection_d, 0x14);
        BOTW_CHECK_OFFSET(NPCTurnToObject, mActorName_d, 0x18);
    }
};
BOTW_CHECK_SIZE(NPCTurnToObject, 0x20);

} // namespace uking::action
