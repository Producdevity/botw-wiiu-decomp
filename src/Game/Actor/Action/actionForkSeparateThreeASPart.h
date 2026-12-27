// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkSeparateThreeASPart : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    struct BoneSlot {
        be<s16> mIdxA{};
        be<s16> mIdxB{};
        u8 mRes[0x1c]{};
    };
    BOTW_CHECK_SIZE(BoneSlot, 0x20);

    sead::SafeString mRootNode_s{};
    sead::SafeString mSlot1StartNode_s{};
    sead::SafeString mSlot2StartNode_s{};
    BoneSlot mRootSlot{};
    BoneSlot mExtraSlots[2]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkSeparateThreeASPart, mRootNode_s, 0x10);
        BOTW_CHECK_OFFSET(ForkSeparateThreeASPart, mSlot1StartNode_s, 0x18);
        BOTW_CHECK_OFFSET(ForkSeparateThreeASPart, mSlot2StartNode_s, 0x20);
        BOTW_CHECK_OFFSET(ForkSeparateThreeASPart, mRootSlot, 0x28);
        BOTW_CHECK_OFFSET(ForkSeparateThreeASPart, mExtraSlots, 0x48);
    }
};
BOTW_CHECK_SIZE(ForkSeparateThreeASPart, 0x88);

} // namespace uking::action
