// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RodMagicPhysBall : public ksys::act::ai::Action {
  public:
    static RodMagicPhysBall* construct(RodMagicPhysBall* self, const InitArg* arg);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x6c]{};
    sead::SafeString mCreateActorName_s{};
    gptr<const be<s32>> mChemicalType_s{};
    gptr<const be<f32>> mBgCheckHeight_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RodMagicPhysBall, mCreateActorName_s, 0x7c);
        BOTW_CHECK_OFFSET(RodMagicPhysBall, mChemicalType_s, 0x84);
        BOTW_CHECK_OFFSET(RodMagicPhysBall, mBgCheckHeight_s, 0x88);
    }
};
BOTW_CHECK_SIZE(RodMagicPhysBall, 0x8c);

} // namespace uking::action
