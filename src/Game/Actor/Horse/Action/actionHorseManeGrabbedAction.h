// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseManeGrabbedAction : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    struct ConstraintSlot {
        u8 data[0x80]{};
    };
    BOTW_CHECK_SIZE(ConstraintSlot, 0x80);

    u8 mBindSub10[0x18]{};
    be<u32> mSlotCount{};
    gptr<ConstraintSlot> mSlots{};
    BOTW_PAD(0x30, 0x600);
    be<u8> mGrabFlags{};
    BOTW_PAD(0x631, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseManeGrabbedAction, mBindSub10, 0x10);
        BOTW_CHECK_OFFSET(HorseManeGrabbedAction, mSlotCount, 0x28);
        BOTW_CHECK_OFFSET(HorseManeGrabbedAction, mSlots, 0x2c);
        BOTW_CHECK_OFFSET(HorseManeGrabbedAction, mGrabFlags, 0x630);
    }
};
BOTW_CHECK_SIZE(HorseManeGrabbedAction, 0x634);

} // namespace uking::action
