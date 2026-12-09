// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class StoneStickRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    bool hasUpdateForPreDeleteCb();

  protected:
    gptr<const sead::Vector3f> mFixPoint_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(StoneStickRoot, mFixPoint_s, 0x20); }
};
BOTW_CHECK_SIZE(StoneStickRoot, 0x24);

} // namespace uking::ai
