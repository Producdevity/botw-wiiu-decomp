// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnimalASPlayWithLegTurn : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x24);
    gptr<const be<f32>> mRotSpeed_s{};
    gptr<const be<f32>> mRotAccRatio_s{};
    gptr<const be<f32>> mRotRatio_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnimalASPlayWithLegTurn, mRotSpeed_s, 0x34);
        BOTW_CHECK_OFFSET(AnimalASPlayWithLegTurn, mRotAccRatio_s, 0x38);
        BOTW_CHECK_OFFSET(AnimalASPlayWithLegTurn, mRotRatio_s, 0x3c);
        BOTW_CHECK_OFFSET(AnimalASPlayWithLegTurn, mTargetPos_d, 0x40);
    }
};
BOTW_CHECK_SIZE(AnimalASPlayWithLegTurn, 0x44);

} // namespace uking::action
