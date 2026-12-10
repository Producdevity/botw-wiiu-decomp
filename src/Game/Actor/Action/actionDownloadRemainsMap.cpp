// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDownloadRemainsMap.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void DownloadRemainsMap::loadParams_() { getDynamicParam(&mIsPlayerClose_d, "IsPlayerClose"); }

bool DownloadRemainsMap::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487f64u, 0x10487f68u, 0x10033370u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10033360u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10033350u>>(type);
}

void DownloadRemainsMap::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsPlayerClose_d), 0x0);
    botw::abi::tail_call<void>(0x0307de30u, val_1);
}

void DownloadRemainsMap::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x0307de7cu, this);
    if (res_1 == 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x0216543c, &DownloadRemainsMap::enter_);
BOTW_EXPORT(0x02165448, &DownloadRemainsMap::calc_);
BOTW_EXPORT(0x02165374, &constructAction<DownloadRemainsMap, 0x100333a4u>);
BOTW_EXPORT(0x021653e0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02165488, &DownloadRemainsMap::loadParams_);
BOTW_EXPORT(0x02165a78, &DownloadRemainsMap::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
