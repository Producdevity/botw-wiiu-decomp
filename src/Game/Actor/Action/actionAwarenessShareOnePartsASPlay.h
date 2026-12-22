// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AwarenessShareOnePartsASPlay : public ksys::act::ai::Action {
  public:
    static AwarenessShareOnePartsASPlay* construct(AwarenessShareOnePartsASPlay* self,
                                                   const InitArg* arg);

    bool isFinished() const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x14);
    sead::SafeString mPartsKey_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AwarenessShareOnePartsASPlay, mPartsKey_s, 0x24);
    }
};
BOTW_CHECK_SIZE(AwarenessShareOnePartsASPlay, 0x2c);

} // namespace uking::action
