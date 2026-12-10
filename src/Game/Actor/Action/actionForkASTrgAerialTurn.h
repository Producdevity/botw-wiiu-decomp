// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkASTrgAerialTurn : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mPosStayRatio_s{};
    gptr<const be<f32>> mRotStayRatio_s{};
    gptr<const be<f32>> mAngSpd_s{};
    gptr<const be<bool>> mIsOnASEventChangeable_s{};
    gptr<const be<bool>> mIsUpdateRotSpd_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkASTrgAerialTurn, mPosStayRatio_s, 0x10);
        BOTW_CHECK_OFFSET(ForkASTrgAerialTurn, mRotStayRatio_s, 0x14);
        BOTW_CHECK_OFFSET(ForkASTrgAerialTurn, mAngSpd_s, 0x18);
        BOTW_CHECK_OFFSET(ForkASTrgAerialTurn, mIsOnASEventChangeable_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkASTrgAerialTurn, mIsUpdateRotSpd_s, 0x20);
        BOTW_CHECK_OFFSET(ForkASTrgAerialTurn, mTargetPos_d, 0x24);
    }
};
BOTW_CHECK_SIZE(ForkASTrgAerialTurn, 0x28);

} // namespace uking::action
