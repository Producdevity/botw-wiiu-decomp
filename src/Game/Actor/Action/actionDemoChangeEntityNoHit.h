// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DemoChangeEntityNoHit : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mSetMotionType_s{};
    gptr<const be<bool>> mIsNoHit_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DemoChangeEntityNoHit, mSetMotionType_s, 0x10);
        BOTW_CHECK_OFFSET(DemoChangeEntityNoHit, mIsNoHit_s, 0x14);
    }
};
BOTW_CHECK_SIZE(DemoChangeEntityNoHit, 0x18);

} // namespace uking::action
