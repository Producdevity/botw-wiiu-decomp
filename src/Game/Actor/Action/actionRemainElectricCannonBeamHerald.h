// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RemainElectricCannonBeamHerald : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mHeraldTime_s{};
    gptr<be<bool>> mWillBeProtected_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainElectricCannonBeamHerald, mHeraldTime_s, 0x10);
        BOTW_CHECK_OFFSET(RemainElectricCannonBeamHerald, mWillBeProtected_d, 0x14);
    }
};
BOTW_CHECK_SIZE(RemainElectricCannonBeamHerald, 0x18);

} // namespace uking::action
