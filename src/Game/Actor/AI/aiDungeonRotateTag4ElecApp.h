// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class DungeonRotateTag4ElecApp : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mCtrlDgnRemainsElectricBodyPart_m{};
    gptr<const be<f32>> mInitDgnRotRad_m{};
    be<f32> mTargetAngleDeg{};
    be<u32> mCurrentDir{};
    be<u32> mNextDir{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DungeonRotateTag4ElecApp, mCtrlDgnRemainsElectricBodyPart_m, 0x20);
        BOTW_CHECK_OFFSET(DungeonRotateTag4ElecApp, mInitDgnRotRad_m, 0x24);
        BOTW_CHECK_OFFSET(DungeonRotateTag4ElecApp, mTargetAngleDeg, 0x28);
        BOTW_CHECK_OFFSET(DungeonRotateTag4ElecApp, mCurrentDir, 0x2c);
        BOTW_CHECK_OFFSET(DungeonRotateTag4ElecApp, mNextDir, 0x30);
    }
};
BOTW_CHECK_SIZE(DungeonRotateTag4ElecApp, 0x34);

} // namespace uking::ai
