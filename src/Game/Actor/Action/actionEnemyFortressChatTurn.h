// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EnemyFortressChatTurn : public ksys::act::ai::Action {
  public:
    static EnemyFortressChatTurn* construct(EnemyFortressChatTurn* self, const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x98);
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(EnemyFortressChatTurn, mTargetActor_d, 0xa8); }
};
BOTW_CHECK_SIZE(EnemyFortressChatTurn, 0xac);

} // namespace uking::action
