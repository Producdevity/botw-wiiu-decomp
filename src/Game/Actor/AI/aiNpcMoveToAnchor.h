// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NpcMoveToAnchor : public ksys::act::ai::Ai {
  public:
    static NpcMoveToAnchor* construct(NpcMoveToAnchor* self, const InitArg* arg);
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<bool>> mIsTurnToAnchorDir_d{};
    gptr<be<bool>> mIsAlignmentAnchor_d{};
    sead::SafeString mAnchorName_d{};
    sead::SafeString mAnchorUniqueName_d{};
    sead::SafeString mASKeyName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NpcMoveToAnchor, mIsTurnToAnchorDir_d, 0x20);
        BOTW_CHECK_OFFSET(NpcMoveToAnchor, mIsAlignmentAnchor_d, 0x24);
        BOTW_CHECK_OFFSET(NpcMoveToAnchor, mAnchorName_d, 0x28);
        BOTW_CHECK_OFFSET(NpcMoveToAnchor, mAnchorUniqueName_d, 0x30);
        BOTW_CHECK_OFFSET(NpcMoveToAnchor, mASKeyName_d, 0x38);
    }
};
BOTW_CHECK_SIZE(NpcMoveToAnchor, 0x40);

} // namespace uking::ai
