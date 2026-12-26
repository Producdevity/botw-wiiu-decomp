// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RodMagicPhysBallDivision : public ksys::act::ai::Action {
  public:
    static void destroy(RodMagicPhysBallDivision* self, u32 flags);
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x118]{};
    gptr<const be<s32>> mDivNum_s{};
    gptr<const be<f32>> mDivDist_s{};
    gptr<const be<f32>> mDivAngle_s{};
    sead::SafeString mChildName_s{};
    u8 mPad13c[0x30]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RodMagicPhysBallDivision, mDivNum_s, 0x128);
        BOTW_CHECK_OFFSET(RodMagicPhysBallDivision, mDivDist_s, 0x12c);
        BOTW_CHECK_OFFSET(RodMagicPhysBallDivision, mDivAngle_s, 0x130);
        BOTW_CHECK_OFFSET(RodMagicPhysBallDivision, mChildName_s, 0x134);
    }
};
BOTW_CHECK_SIZE(RodMagicPhysBallDivision, 0x16c);

} // namespace uking::action
