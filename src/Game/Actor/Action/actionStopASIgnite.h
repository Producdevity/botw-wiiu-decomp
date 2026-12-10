// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class StopASIgnite : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x14]{};
    gptr<const be<f32>> mIgniteSpeed_s{};
    gptr<const sead::Vector3f> mIgniteOffset_s{};
    gptr<const sead::Vector3f> mIgniteVelocityDir_s{};
    gptr<const sead::Vector3f> mIgniteRotate_s{};
    gptr<const sead::Vector3f> mIgniteRotSpeed_s{};
    gptr<gptr<ksys::act::BaseProcHandle>> mIgniteHandle_d{};
    gptr<void> mGeneratedActorLink_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(StopASIgnite, mIgniteSpeed_s, 0x24);
        BOTW_CHECK_OFFSET(StopASIgnite, mIgniteOffset_s, 0x28);
        BOTW_CHECK_OFFSET(StopASIgnite, mIgniteVelocityDir_s, 0x2c);
        BOTW_CHECK_OFFSET(StopASIgnite, mIgniteRotate_s, 0x30);
        BOTW_CHECK_OFFSET(StopASIgnite, mIgniteRotSpeed_s, 0x34);
        BOTW_CHECK_OFFSET(StopASIgnite, mIgniteHandle_d, 0x38);
        BOTW_CHECK_OFFSET(StopASIgnite, mGeneratedActorLink_a, 0x3c);
    }
};
BOTW_CHECK_SIZE(StopASIgnite, 0x40);

} // namespace uking::action
