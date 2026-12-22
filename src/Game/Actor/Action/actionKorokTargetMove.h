// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class KorokTargetMove : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<f32>> mSpeed_d{};
    gptr<be<bool>> mIsBezier_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<const be<bool>> mIsTargetWarp_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(KorokTargetMove, mSpeed_d, 0x10);
        BOTW_CHECK_OFFSET(KorokTargetMove, mIsBezier_d, 0x14);
        BOTW_CHECK_OFFSET(KorokTargetMove, mTargetPos_d, 0x18);
        BOTW_CHECK_OFFSET(KorokTargetMove, mIsTargetWarp_m, 0x1c);
    }
};
BOTW_CHECK_SIZE(KorokTargetMove, 0x20);

} // namespace uking::action
