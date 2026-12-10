// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class MultiVacuumRotScaleTimeByDist : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x108);
    be<s32> mRotTime{};
    BOTW_PAD(0x11c, 0x08);
    gptr<const sead::Vector3f> mTargetPos{};
    BOTW_PAD(0x128, 0x28);
    gptr<const be<f32>> mMaxTimeDist_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MultiVacuumRotScaleTimeByDist, mRotTime, 0x118);
        BOTW_CHECK_OFFSET(MultiVacuumRotScaleTimeByDist, mTargetPos, 0x124);
        BOTW_CHECK_OFFSET(MultiVacuumRotScaleTimeByDist, mMaxTimeDist_s, 0x150);
    }
};
BOTW_CHECK_SIZE(MultiVacuumRotScaleTimeByDist, 0x154);

} // namespace uking::action
