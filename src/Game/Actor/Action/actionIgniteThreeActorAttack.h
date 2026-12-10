// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class IgniteThreeActorAttack : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool isFinished() const;
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x14);
    gptr<gptr<ksys::act::BaseProcHandle>> mIgniteHandle_d{};
    gptr<gptr<ksys::act::BaseProcHandle>> mIgniteHandle2_d{};
    gptr<gptr<ksys::act::BaseProcHandle>> mIgniteHandle3_d{};
    sead::SafeString mBaseNode_s{};
    gptr<const be<f32>> mIgniteSpeed_s{};
    gptr<const sead::Vector3f> mIgniteOffset_s{};
    gptr<const sead::Vector3f> mIgniteRotate_s{};
    gptr<const sead::Vector3f> mIgniteRotSpeed_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(IgniteThreeActorAttack, mIgniteHandle_d, 0x24);
        BOTW_CHECK_OFFSET(IgniteThreeActorAttack, mIgniteHandle2_d, 0x28);
        BOTW_CHECK_OFFSET(IgniteThreeActorAttack, mIgniteHandle3_d, 0x2c);
        BOTW_CHECK_OFFSET(IgniteThreeActorAttack, mBaseNode_s, 0x30);
        BOTW_CHECK_OFFSET(IgniteThreeActorAttack, mIgniteSpeed_s, 0x38);
        BOTW_CHECK_OFFSET(IgniteThreeActorAttack, mIgniteOffset_s, 0x3c);
        BOTW_CHECK_OFFSET(IgniteThreeActorAttack, mIgniteRotate_s, 0x40);
        BOTW_CHECK_OFFSET(IgniteThreeActorAttack, mIgniteRotSpeed_s, 0x44);
    }
};
BOTW_CHECK_SIZE(IgniteThreeActorAttack, 0x48);

} // namespace uking::action
