// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GiantDoubleGroundPunch : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    struct PunchSlot {
        BOTW_PAD(0x00, 0x08);
        be<u8> mActive{};
        BOTW_PAD(0x09, 0x07);
    };
    BOTW_CHECK_SIZE(PunchSlot, 0x10);

    BOTW_PAD(0x10, 0x6c);
    sead::SafeString mASName{};
    BOTW_PAD(0x84, 0x28);
    PunchSlot mSlots[4]{};
    be<u32> mFieldEc{};
    be<u8> mFlagF0{};
    be<u8> mFlagF1{};
    BOTW_PAD(0xf2, 0x26);
    be<f32> mField118{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GiantDoubleGroundPunch, mASName, 0x7c);
        BOTW_CHECK_OFFSET(GiantDoubleGroundPunch, mSlots, 0xac);
        BOTW_CHECK_OFFSET(GiantDoubleGroundPunch, mFieldEc, 0xec);
        BOTW_CHECK_OFFSET(GiantDoubleGroundPunch, mFlagF0, 0xf0);
        BOTW_CHECK_OFFSET(GiantDoubleGroundPunch, mFlagF1, 0xf1);
        BOTW_CHECK_OFFSET(GiantDoubleGroundPunch, mField118, 0x118);
    }
};
BOTW_CHECK_SIZE(GiantDoubleGroundPunch, 0x11c);

} // namespace uking::action
