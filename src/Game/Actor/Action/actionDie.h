// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class Die : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool init_(sead::Heap* heap);
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;

  protected:
    u8 mStatePad[0xc4];
};
BOTW_CHECK_SIZE(Die, 0xd4);

} // namespace uking::action
