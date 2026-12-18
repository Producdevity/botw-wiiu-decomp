// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCTurnToPosition : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<f32>> mPosX_d{};
    gptr<be<f32>> mPosY_d{};
    gptr<be<f32>> mPosZ_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCTurnToPosition, mPosX_d, 0x10);
        BOTW_CHECK_OFFSET(NPCTurnToPosition, mPosY_d, 0x14);
        BOTW_CHECK_OFFSET(NPCTurnToPosition, mPosZ_d, 0x18);
    }
};
BOTW_CHECK_SIZE(NPCTurnToPosition, 0x1c);

} // namespace uking::action
