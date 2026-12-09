// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class TurnAndLookToObjBase : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x48]{};
    gptr<be<s32>> mObjectId_d{};
    gptr<be<s32>> mFaceId_d{};
    gptr<be<f32>> mTurnDirection_d{};
    gptr<be<bool>> mIsValid_d{};
    sead::SafeString mActorName_d{};
    sead::SafeString mUniqueName_d{};
    gptr<sead::Vector3f> mPosOffset_d{};
    gptr<sead::Vector3f> mTurnPosition_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TurnAndLookToObjBase, mObjectId_d, 0x58);
        BOTW_CHECK_OFFSET(TurnAndLookToObjBase, mFaceId_d, 0x5c);
        BOTW_CHECK_OFFSET(TurnAndLookToObjBase, mTurnDirection_d, 0x60);
        BOTW_CHECK_OFFSET(TurnAndLookToObjBase, mIsValid_d, 0x64);
        BOTW_CHECK_OFFSET(TurnAndLookToObjBase, mActorName_d, 0x68);
        BOTW_CHECK_OFFSET(TurnAndLookToObjBase, mUniqueName_d, 0x70);
        BOTW_CHECK_OFFSET(TurnAndLookToObjBase, mPosOffset_d, 0x78);
        BOTW_CHECK_OFFSET(TurnAndLookToObjBase, mTurnPosition_d, 0x7c);
    }
};
BOTW_CHECK_SIZE(TurnAndLookToObjBase, 0x80);

} // namespace uking::action
