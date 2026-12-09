// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PreductVacuumBurstShoot : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0xa8]{};
    gptr<const be<f32>> mBulletOffset_s{};
    sead::SafeString mPartsKey2_s{};
    sead::SafeString mPartsKey3_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PreductVacuumBurstShoot, mBulletOffset_s, 0xb8);
        BOTW_CHECK_OFFSET(PreductVacuumBurstShoot, mPartsKey2_s, 0xbc);
        BOTW_CHECK_OFFSET(PreductVacuumBurstShoot, mPartsKey3_s, 0xc4);
    }
};
BOTW_CHECK_SIZE(PreductVacuumBurstShoot, 0xcc);

} // namespace uking::action
