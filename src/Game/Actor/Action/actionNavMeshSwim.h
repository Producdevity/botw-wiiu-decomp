// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NavMeshSwim : public ksys::act::ai::Action {
  public:
    void leave_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x64);
    gptr<const be<f32>> mInWaterDepth_s{};
    gptr<const be<f32>> mFloatDepth_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NavMeshSwim, mInWaterDepth_s, 0x74);
        BOTW_CHECK_OFFSET(NavMeshSwim, mFloatDepth_s, 0x78);
        BOTW_CHECK_OFFSET(NavMeshSwim, mASName_s, 0x7c);
    }
};
BOTW_CHECK_SIZE(NavMeshSwim, 0x84);

} // namespace uking::action
