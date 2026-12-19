// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DragonFollow : public ksys::act::ai::Action {
  public:
    static DragonFollow* construct(DragonFollow* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void leave_();
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x7c4);
    sead::SafeString mDungeonName_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(DragonFollow, mDungeonName_s, 0x7d4); }
};
BOTW_CHECK_SIZE(DragonFollow, 0x7dc);

} // namespace uking::action
