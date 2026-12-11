// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RegistedActorBroadCastMessage : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool handleMessage_(const ksys::Message& message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    struct BroadcastActorLink {
        gptr<void> mPool{};
        be<s32> mId{};
        be<u8> mFlag8{};
        BOTW_PAD(0x09, 0x07);
    };
    BOTW_CHECK_SIZE(BroadcastActorLink, 0x10);

    BOTW_PAD(0x10, 0x20);
    BroadcastActorLink mLinks[32]{};
    BOTW_PAD(0x230, 0x74);

    static void checkOffsets_() { BOTW_CHECK_OFFSET(RegistedActorBroadCastMessage, mLinks, 0x30); }
};
BOTW_CHECK_SIZE(RegistedActorBroadCastMessage, 0x2a4);

} // namespace uking::action
