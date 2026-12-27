// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AreaRoot : public ksys::act::ai::Action {
  public:
    static AreaRoot* construct(AreaRoot* self, const InitArg* arg);

    bool init_(sead::Heap* heap);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mAutoSaveInterval_s{};
    gptr<const be<s32>> mCameraPriority_m{};
    gptr<const be<bool>> mAutoSave_m{};
    gptr<const be<bool>> mForceCalcInEvent_m{};
    sead::SafeString mCameraSet_m{};
    sead::SafeString mShape_m{};
    sead::SafeString mWarpDestMapName_m{};
    sead::SafeString mWarpDestPosName_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AreaRoot, mAutoSaveInterval_s, 0x10);
        BOTW_CHECK_OFFSET(AreaRoot, mCameraPriority_m, 0x14);
        BOTW_CHECK_OFFSET(AreaRoot, mAutoSave_m, 0x18);
        BOTW_CHECK_OFFSET(AreaRoot, mForceCalcInEvent_m, 0x1c);
        BOTW_CHECK_OFFSET(AreaRoot, mCameraSet_m, 0x20);
        BOTW_CHECK_OFFSET(AreaRoot, mShape_m, 0x28);
        BOTW_CHECK_OFFSET(AreaRoot, mWarpDestMapName_m, 0x30);
        BOTW_CHECK_OFFSET(AreaRoot, mWarpDestPosName_m, 0x38);
    }
};
BOTW_CHECK_SIZE(AreaRoot, 0x40);

} // namespace uking::action
