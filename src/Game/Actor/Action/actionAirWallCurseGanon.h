// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AirWallCurseGanon : public ksys::act::ai::Action {
  public:
    static void destroy(AirWallCurseGanon* self, u32 delete_flags);
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
};
BOTW_CHECK_SIZE(AirWallCurseGanon, 0x10);

} // namespace uking::action
