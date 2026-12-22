// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WarpToGameDataVec3f : public ksys::act::ai::Action {
  public:
    static WarpToGameDataVec3f* construct(WarpToGameDataVec3f* self, const InitArg* arg);
    bool oneShot_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<f32>> mDestinationX_d{};
    gptr<be<f32>> mDestinationY_d{};
    gptr<be<f32>> mDestinationZ_d{};
    gptr<be<f32>> mDirectionY_d{};
    gptr<be<bool>> mRotToVec3f_d{};
    sead::SafeString mGameDataVec3fWarpToPos_d{};
    sead::SafeString mGameDataVec3fRotDir_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WarpToGameDataVec3f, mDestinationX_d, 0x10);
        BOTW_CHECK_OFFSET(WarpToGameDataVec3f, mDestinationY_d, 0x14);
        BOTW_CHECK_OFFSET(WarpToGameDataVec3f, mDestinationZ_d, 0x18);
        BOTW_CHECK_OFFSET(WarpToGameDataVec3f, mDirectionY_d, 0x1c);
        BOTW_CHECK_OFFSET(WarpToGameDataVec3f, mRotToVec3f_d, 0x20);
        BOTW_CHECK_OFFSET(WarpToGameDataVec3f, mGameDataVec3fWarpToPos_d, 0x24);
        BOTW_CHECK_OFFSET(WarpToGameDataVec3f, mGameDataVec3fRotDir_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(WarpToGameDataVec3f, 0x34);

} // namespace uking::action
