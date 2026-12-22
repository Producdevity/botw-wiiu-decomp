// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ForestGiantReaction : public ksys::act::ai::Ai {
  public:
    static ForestGiantReaction* construct(ForestGiantReaction* self, const InitArg* arg);

    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x1c]{};
    gptr<const be<s32>> mRightLegArmorSlot_s{};
    gptr<const be<s32>> mLeftLegArmorSlot_s{};
    sead::SafeString mTgLegL_s{};
    sead::SafeString mBgLegL_s{};
    sead::SafeString mTgLegR_s{};
    sead::SafeString mBgLegR_s{};
    sead::SafeString mTgArmR_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForestGiantReaction, mRightLegArmorSlot_s, 0x3c);
        BOTW_CHECK_OFFSET(ForestGiantReaction, mLeftLegArmorSlot_s, 0x40);
        BOTW_CHECK_OFFSET(ForestGiantReaction, mTgLegL_s, 0x44);
        BOTW_CHECK_OFFSET(ForestGiantReaction, mBgLegL_s, 0x4c);
        BOTW_CHECK_OFFSET(ForestGiantReaction, mTgLegR_s, 0x54);
        BOTW_CHECK_OFFSET(ForestGiantReaction, mBgLegR_s, 0x5c);
        BOTW_CHECK_OFFSET(ForestGiantReaction, mTgArmR_s, 0x64);
    }
};
BOTW_CHECK_SIZE(ForestGiantReaction, 0x6c);

} // namespace uking::ai
