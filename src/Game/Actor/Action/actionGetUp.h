// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GetUp : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool isFinished() const;
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0xe0);
    gptr<const be<f32>> mRotRatio_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(GetUp, mRotRatio_s, 0xf0); }
};
BOTW_CHECK_SIZE(GetUp, 0xf4);

} // namespace uking::action
