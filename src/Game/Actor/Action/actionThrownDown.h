// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ThrownDown : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x9c);
    gptr<sead::Vector3f> mSetupSpeed_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ThrownDown, mSetupSpeed_d, 0xac); }
};
BOTW_CHECK_SIZE(ThrownDown, 0xb0);

} // namespace uking::action
