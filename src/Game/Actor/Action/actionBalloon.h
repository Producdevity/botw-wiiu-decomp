// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class Balloon : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x84]{};
    gptr<const be<f32>> mLength_s{};
    sead::SafeString mRopeActorName_s{};
    gptr<const sead::Vector3f> mRopeHungActOffset_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Balloon, mLength_s, 0x94);
        BOTW_CHECK_OFFSET(Balloon, mRopeActorName_s, 0x98);
        BOTW_CHECK_OFFSET(Balloon, mRopeHungActOffset_m, 0xa0);
    }
};
BOTW_CHECK_SIZE(Balloon, 0xa4);

} // namespace uking::action
