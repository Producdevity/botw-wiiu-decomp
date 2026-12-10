// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ScrapEquip : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mDropSpd_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ScrapEquip, mWeaponIdx_s, 0x18);
        BOTW_CHECK_OFFSET(ScrapEquip, mDropSpd_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(ScrapEquip, 0x20);

} // namespace uking::action
