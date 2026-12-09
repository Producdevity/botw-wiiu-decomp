// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WarpPlayerToActor : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x44]{};
    gptr<be<f32>> mDestinationX_d{};
    gptr<be<f32>> mDestinationY_d{};
    gptr<be<f32>> mDestinationZ_d{};
    gptr<be<f32>> mDirectionY_d{};
    gptr<be<f32>> mRelativeDist_d{};
    gptr<be<bool>> mRotToVec3f_d{};
    gptr<be<bool>> mOnGround_d{};
    gptr<be<bool>> mIsOffsetBaseTargetActor_d{};
    sead::SafeString mActorName_d{};
    sead::SafeString mGameDataVec3fRotDir_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WarpPlayerToActor, mDestinationX_d, 0x54);
        BOTW_CHECK_OFFSET(WarpPlayerToActor, mDestinationY_d, 0x58);
        BOTW_CHECK_OFFSET(WarpPlayerToActor, mDestinationZ_d, 0x5c);
        BOTW_CHECK_OFFSET(WarpPlayerToActor, mDirectionY_d, 0x60);
        BOTW_CHECK_OFFSET(WarpPlayerToActor, mRelativeDist_d, 0x64);
        BOTW_CHECK_OFFSET(WarpPlayerToActor, mRotToVec3f_d, 0x68);
        BOTW_CHECK_OFFSET(WarpPlayerToActor, mOnGround_d, 0x6c);
        BOTW_CHECK_OFFSET(WarpPlayerToActor, mIsOffsetBaseTargetActor_d, 0x70);
        BOTW_CHECK_OFFSET(WarpPlayerToActor, mActorName_d, 0x74);
        BOTW_CHECK_OFFSET(WarpPlayerToActor, mGameDataVec3fRotDir_d, 0x7c);
    }
};
BOTW_CHECK_SIZE(WarpPlayerToActor, 0x84);

} // namespace uking::action
