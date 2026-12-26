// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "Game/Actor/Action/areaActionParams.h"

namespace uking::action {

class AreaHorseSpeedLimitAction : public ksys::act::ai::Action {
  public:
    static void destroy(AreaHorseSpeedLimitAction* self, u32 flags);
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mPad10[0xc]{};
    sead::Buffer<AreaActionParam> mAreaParams{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(AreaHorseSpeedLimitAction, mAreaParams, 0x1c); }
};
BOTW_CHECK_SIZE(AreaHorseSpeedLimitAction, 0x24);

} // namespace uking::action
