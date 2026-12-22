// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GolemPartRoot : public ksys::act::ai::Ai {
  public:
    static GolemPartRoot* construct(GolemPartRoot* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void loadParams_();

    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x38]{};
    gptr<const be<f32>> mChemFieldScale_s{};
    sead::SafeString mNormalAS_s{};
    sead::SafeString mActiveAS_s{};
    gptr<be<bool>> mGolemPartInitialIceMagic_a{};
    gptr<be<bool>> mGolemPartInitialBurn_a{};
    be<u32> mSub74[3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GolemPartRoot, mChemFieldScale_s, 0x58);
        BOTW_CHECK_OFFSET(GolemPartRoot, mNormalAS_s, 0x5c);
        BOTW_CHECK_OFFSET(GolemPartRoot, mActiveAS_s, 0x64);
        BOTW_CHECK_OFFSET(GolemPartRoot, mGolemPartInitialIceMagic_a, 0x6c);
        BOTW_CHECK_OFFSET(GolemPartRoot, mGolemPartInitialBurn_a, 0x70);
        BOTW_CHECK_OFFSET(GolemPartRoot, mSub74, 0x74);
    }
};
BOTW_CHECK_SIZE(GolemPartRoot, 0x80);

} // namespace uking::ai
