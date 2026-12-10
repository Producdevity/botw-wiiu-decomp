// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AtOnWaitNoHitRope : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x4);
    gptr<const be<s32>> mAtkAttrType_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(AtOnWaitNoHitRope, mAtkAttrType_s, 0x14); }
};
BOTW_CHECK_SIZE(AtOnWaitNoHitRope, 0x18);

} // namespace uking::action
