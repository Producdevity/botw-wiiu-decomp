// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WarpToPos : public ksys::act::ai::Action {
  public:
    static WarpToPos* construct(WarpToPos* self, const InitArg* arg);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mTargetRot_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WarpToPos, mTargetPos_d, 0x10);
        BOTW_CHECK_OFFSET(WarpToPos, mTargetRot_d, 0x14);
    }
};
BOTW_CHECK_SIZE(WarpToPos, 0x18);

} // namespace uking::action
