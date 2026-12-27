// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NPCMoveToRailPoint : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mRailPointIndex_d{};
    gptr<be<bool>> mIsTurnToRailPointDir_d{};
    gptr<be<bool>> mIsAlignmentAnchor_d{};
    sead::SafeString mRailUniqueName_d{};
    sead::SafeString mASName_d{};
    sead::Vector3f mRailPointPos{};
    sead::Vector3f mRailPointDir{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCMoveToRailPoint, mRailPointIndex_d, 0x20);
        BOTW_CHECK_OFFSET(NPCMoveToRailPoint, mIsTurnToRailPointDir_d, 0x24);
        BOTW_CHECK_OFFSET(NPCMoveToRailPoint, mIsAlignmentAnchor_d, 0x28);
        BOTW_CHECK_OFFSET(NPCMoveToRailPoint, mRailUniqueName_d, 0x2c);
        BOTW_CHECK_OFFSET(NPCMoveToRailPoint, mASName_d, 0x34);
        BOTW_CHECK_OFFSET(NPCMoveToRailPoint, mRailPointPos, 0x3c);
        BOTW_CHECK_OFFSET(NPCMoveToRailPoint, mRailPointDir, 0x48);
    }
};
BOTW_CHECK_SIZE(NPCMoveToRailPoint, 0x54);

} // namespace uking::ai
