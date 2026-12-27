// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class IceMakerBlock : public ksys::act::ai::Ai {
  public:
    static IceMakerBlock* construct(IceMakerBlock* self, const InitArg* arg);
    void calc_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x14]{};
    gptr<const be<f32>> mSubRigidStartOffset_s{};
    gptr<const be<f32>> mSubRigidEndOffset_s{};
    gptr<const be<f32>> mSubRigidExOffset_s{};
    BOTW_PAD(0x40, 0xb8);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(IceMakerBlock, mSubRigidStartOffset_s, 0x34);
        BOTW_CHECK_OFFSET(IceMakerBlock, mSubRigidEndOffset_s, 0x38);
        BOTW_CHECK_OFFSET(IceMakerBlock, mSubRigidExOffset_s, 0x3c);
    }
};
BOTW_CHECK_SIZE(IceMakerBlock, 0xf8);

} // namespace uking::ai
