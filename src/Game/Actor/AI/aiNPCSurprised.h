// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class NPCSurprised : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mTerrorLayer_d{};
    gptr<be<bool>> mIsNeedUnEquipWeapon_d{};
    gptr<ksys::act::BaseProcLink> mTerrorEmitter_d{};
    u8 mPad2c[4]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCSurprised, mTerrorLayer_d, 0x20);
        BOTW_CHECK_OFFSET(NPCSurprised, mIsNeedUnEquipWeapon_d, 0x24);
        BOTW_CHECK_OFFSET(NPCSurprised, mTerrorEmitter_d, 0x28);
    }
};
BOTW_CHECK_SIZE(NPCSurprised, 0x30);

} // namespace uking::ai
