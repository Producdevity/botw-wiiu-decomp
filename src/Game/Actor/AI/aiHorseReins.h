// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::act {

class HorseReins : public ksys::act::ai::Ai {
  public:
    static HorseReins* construct(HorseReins* self, const InitArg& arg);
    static void destroy(ksys::act::ai::ActionBase* self, u32 flags);

    void enter_(ksys::act::ai::InlineParamPack* params);
    void handlePendingChildChange_();
    ksys::act::ai::ActionBase* getChild(s32 idx) const;
    void postLeave();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};
BOTW_CHECK_SIZE(HorseReins, 0x20);

} // namespace uking::act
