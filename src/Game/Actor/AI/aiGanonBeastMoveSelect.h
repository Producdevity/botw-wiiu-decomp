// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GanonBeastMoveSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mDist_s{};
    gptr<const be<f32>> mFrontOffset_s{};
    gptr<const be<f32>> mWallDist_s{};
    gptr<const be<bool>> mIsMoveFinishEnd_s{};
    gptr<const sead::Vector3f> mCentralPoint_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonBeastMoveSelect, mDist_s, 0x20);
        BOTW_CHECK_OFFSET(GanonBeastMoveSelect, mFrontOffset_s, 0x24);
        BOTW_CHECK_OFFSET(GanonBeastMoveSelect, mWallDist_s, 0x28);
        BOTW_CHECK_OFFSET(GanonBeastMoveSelect, mIsMoveFinishEnd_s, 0x2c);
        BOTW_CHECK_OFFSET(GanonBeastMoveSelect, mCentralPoint_s, 0x30);
    }
};
BOTW_CHECK_SIZE(GanonBeastMoveSelect, 0x34);

} // namespace uking::ai
