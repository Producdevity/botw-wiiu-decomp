// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NavMeshConnectAction : public ksys::act::ai::Action {
  public:
    static NavMeshConnectAction* construct(NavMeshConnectAction* self, const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mMtx10[0x30]{};
    be<f32> mField40{};
    be<u8> mFlag44{};
    be<u8> mFlag45{};
    BOTW_PAD(0x46, 0x02);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NavMeshConnectAction, mMtx10, 0x10);
        BOTW_CHECK_OFFSET(NavMeshConnectAction, mField40, 0x40);
        BOTW_CHECK_OFFSET(NavMeshConnectAction, mFlag44, 0x44);
        BOTW_CHECK_OFFSET(NavMeshConnectAction, mFlag45, 0x45);
    }
};
BOTW_CHECK_SIZE(NavMeshConnectAction, 0x48);

} // namespace uking::action
