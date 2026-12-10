// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RemainsFireTailAttack : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<bool>> mIsIgnoreSame_s{};
    sead::SafeString mASKeyName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainsFireTailAttack, mIsIgnoreSame_s, 0x10);
        BOTW_CHECK_OFFSET(RemainsFireTailAttack, mASKeyName_s, 0x14);
    }
};
BOTW_CHECK_SIZE(RemainsFireTailAttack, 0x1c);

} // namespace uking::action
