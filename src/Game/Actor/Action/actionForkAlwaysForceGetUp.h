// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkAlwaysForceGetUp : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<void> mCRBOffsetUnit_a{};
    gptr<const be<f32>> mRotRatio_s{};
    gptr<const be<f32>> mRotSpdMin_s{};
    gptr<const be<f32>> mRotSpdMax_s{};
    gptr<const be<bool>> mIsUseCRBOffsetUnit_s{};
    u8 mTargetMtx[0x0c]{};
    u8 mGetUpCtrl[0x24]{};
    gptr<gptr<void>> mOffsetUnitPtr{};
    be<u8> mIsFinishedGetUp{};
    BOTW_PAD(0x59, 3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkAlwaysForceGetUp, mCRBOffsetUnit_a, 0x10);
        BOTW_CHECK_OFFSET(ForkAlwaysForceGetUp, mRotRatio_s, 0x14);
        BOTW_CHECK_OFFSET(ForkAlwaysForceGetUp, mRotSpdMin_s, 0x18);
        BOTW_CHECK_OFFSET(ForkAlwaysForceGetUp, mRotSpdMax_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkAlwaysForceGetUp, mIsUseCRBOffsetUnit_s, 0x20);
        BOTW_CHECK_OFFSET(ForkAlwaysForceGetUp, mTargetMtx, 0x24);
        BOTW_CHECK_OFFSET(ForkAlwaysForceGetUp, mGetUpCtrl, 0x30);
        BOTW_CHECK_OFFSET(ForkAlwaysForceGetUp, mOffsetUnitPtr, 0x54);
        BOTW_CHECK_OFFSET(ForkAlwaysForceGetUp, mIsFinishedGetUp, 0x58);
    }
};
BOTW_CHECK_SIZE(ForkAlwaysForceGetUp, 0x5c);

} // namespace uking::action
