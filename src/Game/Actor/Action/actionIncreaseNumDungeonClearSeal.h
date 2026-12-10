// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class IncreaseNumDungeonClearSeal : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mActorName_s{};
    gptr<be<s32>> mValue_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(IncreaseNumDungeonClearSeal, mActorName_s, 0x10);
        BOTW_CHECK_OFFSET(IncreaseNumDungeonClearSeal, mValue_d, 0x18);
    }
};
BOTW_CHECK_SIZE(IncreaseNumDungeonClearSeal, 0x1c);

} // namespace uking::action
