// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WolfLinkAmiiboWarp : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool handleAck_(const ksys::MessageAck& ack);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(WolfLinkAmiiboWarp, mTargetPos_d, 0x10); }
};
BOTW_CHECK_SIZE(WolfLinkAmiiboWarp, 0x14);

} // namespace uking::action
