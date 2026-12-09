// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GiantSleep : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    sead::SafeString mRidableRigidBodyName_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GiantSleep, mRidableRigidBodyName_s, 0x18);
        BOTW_CHECK_OFFSET(GiantSleep, mASName_s, 0x20);
    }
};
BOTW_CHECK_SIZE(GiantSleep, 0x28);

} // namespace uking::action
