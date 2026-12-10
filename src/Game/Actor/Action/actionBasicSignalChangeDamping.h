// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BasicSignalChangeDamping : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mLinearDamping_s{};
    gptr<const be<f32>> mAngularDamping_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BasicSignalChangeDamping, mLinearDamping_s, 0x10);
        BOTW_CHECK_OFFSET(BasicSignalChangeDamping, mAngularDamping_s, 0x14);
    }
};
BOTW_CHECK_SIZE(BasicSignalChangeDamping, 0x18);

} // namespace uking::action
