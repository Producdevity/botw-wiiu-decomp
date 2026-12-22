// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AttackPartBind : public ksys::act::ai::Action {
  public:
    static void destroy(AttackPartBind* self, u32 flags);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x5c);
    gptr<const be<s32>> mASSlot_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(AttackPartBind, mASSlot_s, 0x6c); }
};
BOTW_CHECK_SIZE(AttackPartBind, 0x70);

} // namespace uking::action
