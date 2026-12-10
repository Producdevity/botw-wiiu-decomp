// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenDungeonTitle.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void OpenDungeonTitle::loadParams_() {
    getStaticParam(&mMstxt_s, "Mstxt");
    getDynamicParam(&mSubMstxt_d, "SubMstxt");
}

bool OpenDungeonTitle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489fd4u, 0x10489fd8u, 0x1008b998u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008b988u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008b978u>>(type);
}

void OpenDungeonTitle::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    auto* gval_3 = detail::readGlobalPtr(0x1047b054u);
    if (gval_3 == nullptr) {
        detail::setFailed(this);
        return;
    }
    u32 res_4 = botw::abi::call<u32>(0x035fda60u, gval_3);
    if (res_4 == 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x023493d0, &OpenDungeonTitle::calc_);
BOTW_EXPORT(0x02349150, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02349470, &OpenDungeonTitle::loadParams_);
BOTW_EXPORT(0x02349c30, &OpenDungeonTitle::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
