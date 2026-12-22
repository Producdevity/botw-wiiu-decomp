// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WarpToActor : public ksys::act::ai::Action {
  public:
    static WarpToActor* construct(WarpToActor* self, const InitArg* arg);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<f32>> mDestinationX_d{};
    gptr<be<f32>> mDestinationY_d{};
    gptr<be<f32>> mDestinationZ_d{};
    gptr<be<f32>> mDirectionY_d{};
    gptr<be<bool>> mRotToVec3f_d{};
    sead::SafeString mActorName_d{};
    sead::SafeString mGameDataVec3fRotDir_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WarpToActor, mDestinationX_d, 0x10);
        BOTW_CHECK_OFFSET(WarpToActor, mDestinationY_d, 0x14);
        BOTW_CHECK_OFFSET(WarpToActor, mDestinationZ_d, 0x18);
        BOTW_CHECK_OFFSET(WarpToActor, mDirectionY_d, 0x1c);
        BOTW_CHECK_OFFSET(WarpToActor, mRotToVec3f_d, 0x20);
        BOTW_CHECK_OFFSET(WarpToActor, mActorName_d, 0x24);
        BOTW_CHECK_OFFSET(WarpToActor, mGameDataVec3fRotDir_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(WarpToActor, 0x34);

} // namespace uking::action
