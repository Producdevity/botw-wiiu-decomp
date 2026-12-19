// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class Tumble : public ksys::act::ai::Action {
  public:
    static Tumble* construct(Tumble* self, const InitArg* arg);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    be<f32> mLinearSpeed{};
    BOTW_PAD(0x14, 0x08);
    sead::Vector3f mAngularVel{};
    BOTW_PAD(0x28, 0x24);
    be<f32> mTimer4c{};
    BOTW_PAD(0x50, 0x08);
    u8 mSub58[0x6c]{};
    gptr<const be<f32>> mStopThreshold_s{};
    BOTW_PAD(0xc8, 0x04);
    be<u32> mState{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Tumble, mLinearSpeed, 0x10);
        BOTW_CHECK_OFFSET(Tumble, mAngularVel, 0x1c);
        BOTW_CHECK_OFFSET(Tumble, mTimer4c, 0x4c);
        BOTW_CHECK_OFFSET(Tumble, mSub58, 0x58);
        BOTW_CHECK_OFFSET(Tumble, mStopThreshold_s, 0xc4);
        BOTW_CHECK_OFFSET(Tumble, mState, 0xcc);
    }
};
BOTW_CHECK_SIZE(Tumble, 0xd0);

} // namespace uking::action
