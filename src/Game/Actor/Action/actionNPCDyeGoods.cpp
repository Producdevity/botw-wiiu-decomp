// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCDyeGoods.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCDyeGoods::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489cc8u, 0x10489cccu, 0x10082724u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10082714u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10082704u>>(type);
}

bool NPCDyeGoods::oneShot_() {
    auto* gval_1 = detail::readGlobalPtr(0x10469978u);
    if (gval_1 == nullptr) {
        auto* gval_2 = detail::readGlobalPtr(0x104636b0u);
        if (gval_2 == nullptr) {
            return true;
        }
        botw::abi::call<void>(0x02a0f7d0u, gval_2, 0u, 0u);
        return true;
    } else {
        botw::abi::call<void>(0x02ebf540u, gval_1);
        auto* gval_3 = detail::readGlobalPtr(0x104636b0u);
        if (gval_3 == nullptr) {
            return true;
        }
        botw::abi::call<void>(0x02a0f7d0u, gval_3, 0u, 0u);
        return true;
    }
}

BOTW_EXPORT(0x02310a84, &NPCDyeGoods::oneShot_);
BOTW_EXPORT(0x023109cc, &constructAction<NPCDyeGoods, 0x10082748u>);
BOTW_EXPORT(0x02310a30, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02310d98, &NPCDyeGoods::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
