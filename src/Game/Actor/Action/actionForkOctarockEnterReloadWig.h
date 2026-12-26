// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkOctarockEnterReloadWig : public ksys::act::ai::Action {
  public:
    void leave_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mPad10[0x8]{};
    gptr<gptr<void>> mWig_a{};
    u8 mIsReloaded{};
    u8 mPad1d[0x3]{};
    u8 mPad20[0x14]{};
    be<u32> mLoadState{};
    u8 mPad38[0x8]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkOctarockEnterReloadWig, mWig_a, 0x18);
        BOTW_CHECK_OFFSET(ForkOctarockEnterReloadWig, mIsReloaded, 0x1c);
        BOTW_CHECK_OFFSET(ForkOctarockEnterReloadWig, mLoadState, 0x34);
    }
};
BOTW_CHECK_SIZE(ForkOctarockEnterReloadWig, 0x40);

} // namespace uking::action
