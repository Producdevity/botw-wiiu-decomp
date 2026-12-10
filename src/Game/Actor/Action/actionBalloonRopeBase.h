// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BalloonRopeBase : public ksys::act::ai::Action {
  public:
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x84]{};
    gptr<const be<f32>> mConnectReleaseTimer_s{};
    gptr<const be<f32>> mClampWindForceScale_s{};
    gptr<const be<f32>> mReduceVel_s{};
    sead::SafeString mConnectRigidName_d{};
    gptr<sead::Vector3f> mConnectRigidOffset_d{};
    gptr<gptr<ksys::act::BaseProcHandle>> mRopeActorHandle_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BalloonRopeBase, mConnectReleaseTimer_s, 0x94);
        BOTW_CHECK_OFFSET(BalloonRopeBase, mClampWindForceScale_s, 0x98);
        BOTW_CHECK_OFFSET(BalloonRopeBase, mReduceVel_s, 0x9c);
        BOTW_CHECK_OFFSET(BalloonRopeBase, mConnectRigidName_d, 0xa0);
        BOTW_CHECK_OFFSET(BalloonRopeBase, mConnectRigidOffset_d, 0xa8);
        BOTW_CHECK_OFFSET(BalloonRopeBase, mRopeActorHandle_d, 0xac);
    }
};
BOTW_CHECK_SIZE(BalloonRopeBase, 0xb0);

} // namespace uking::action
