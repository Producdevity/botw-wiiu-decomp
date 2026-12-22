// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOkAutoPlacementEnemyDeadlyQuest.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool OkAutoPlacementEnemyDeadlyQuest::oneShot_() {
    if (void* mgr = detail::readGlobalPtr(0x10463578u)) {
        if (botw::abi::call<s32>(0x02b71a48u) != 0 ||
            static_cast<s8>(detail::readField<u8>(mgr, 0x12f04c)) > 0) {
            botw::abi::call<void>(0x02a00c60u, mgr, 0u, 0u);
        }
    }
    return true;
}

bool OkAutoPlacementEnemyDeadlyQuest::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104870c8u, 0x104870ccu, 0x10010754u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10010744u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10010734u>>(type);
}

BOTW_EXPORT(0x02088710, &constructAction<OkAutoPlacementEnemyDeadlyQuest, 0x1001076cu>);
BOTW_EXPORT(0x02088774, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020887c8, &OkAutoPlacementEnemyDeadlyQuest::oneShot_);
BOTW_EXPORT(0x0208893c, &OkAutoPlacementEnemyDeadlyQuest::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
