// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "Game/Actor/Action/areaActionParams.h"

namespace uking::action {

class AreaOutRecreateActorAction : public ksys::act::ai::Action {
  public:
    static void destroy(AreaOutRecreateActorAction* self, u32 flags);
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mPad10[0xc]{};
    sead::Buffer<AreaActionParam> mAreaParams{};
    u8 mPad24[0x14]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AreaOutRecreateActorAction, mAreaParams, 0x1c);
    }
};
BOTW_CHECK_SIZE(AreaOutRecreateActorAction, 0x38);

} // namespace uking::action
