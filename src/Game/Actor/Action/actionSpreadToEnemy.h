// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SpreadToEnemy : public ksys::act::ai::Action {
  public:
    static SpreadToEnemy* construct(SpreadToEnemy* self, const InitArg* arg);
    bool isFinished() const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x14);
    gptr<const be<f32>> mSpreadDist_s{};
    BOTW_PAD(0x28, 0x44);

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SpreadToEnemy, mSpreadDist_s, 0x24); }
};
BOTW_CHECK_SIZE(SpreadToEnemy, 0x6c);

} // namespace uking::action
