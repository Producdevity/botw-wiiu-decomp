// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WeaponTrueFormEftCtrl : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    sead::SafeString mTransformKey_s{};
    sead::SafeString mTrueFormKey_s{};
    BOTW_PAD(0x20, 0x10);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WeaponTrueFormEftCtrl, mTransformKey_s, 0x10);
        BOTW_CHECK_OFFSET(WeaponTrueFormEftCtrl, mTrueFormKey_s, 0x18);
    }
};
BOTW_CHECK_SIZE(WeaponTrueFormEftCtrl, 0x30);

} // namespace uking::action
