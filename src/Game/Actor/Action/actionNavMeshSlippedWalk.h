// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NavMeshSlippedWalk : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x64);
    gptr<const be<f32>> mAccRatio_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NavMeshSlippedWalk, mAccRatio_s, 0x74);
        BOTW_CHECK_OFFSET(NavMeshSlippedWalk, mASName_s, 0x78);
    }
};
BOTW_CHECK_SIZE(NavMeshSlippedWalk, 0x80);

} // namespace uking::action
