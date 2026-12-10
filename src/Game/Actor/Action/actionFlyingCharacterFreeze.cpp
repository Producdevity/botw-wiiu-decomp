// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFlyingCharacterFreeze.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool FlyingCharacterFreeze::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104886d4u, 0x104886d8u, 0x10048650u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488680u, 0x1048867cu, 0x10048640u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10048630u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10048620u>>(type);
}

bool FlyingCharacterFreeze::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021d8208u, this, heap);
}
void FlyingCharacterFreeze::calc_() { botw::abi::tail_call<void>(0x021d83a0u, this); }

void FlyingCharacterFreeze::loadParams_() {
    botw::abi::call<void>(0x021d84e4u, this);
    getStaticParam(&mStopTime_s, "StopTime");
}

bool FlyingCharacterFreeze::isFinished() const {
    auto* gval_1 = detail::readGlobalPtr(0x10486330u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return false;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486334u));
        if (res_2 == 0) {
            return false;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return false;
        }
        u32 res_3 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x4bc, 3u);
        if (res_3 != 0) {
            return false;
        }
        return true;
    } else {
        detail::writeGlobal<u32>(0x10486330u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10486334u, static_cast<u32>(0x10048680u));
        if (detail::ptrOf(mActor) == nullptr) {
            return false;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486334u));
        if (res_4 == 0) {
            return false;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return false;
        }
        u32 res_5 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x4bc, 3u);
        if (res_5 != 0) {
            return false;
        }
        return true;
    }
}

BOTW_EXPORT(0x021d96a0, &FlyingCharacterFreeze::isFinished);
BOTW_EXPORT(0x021d964c, &FlyingCharacterFreeze::loadParams_);
BOTW_EXPORT(0x021d94f0, &FlyingCharacterFreeze::init_);
BOTW_EXPORT(0x021d95bc, &FlyingCharacterFreeze::calc_);
BOTW_EXPORT(0x021d9af4, &FlyingCharacterFreeze::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021d9bf0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021d81a8u>);

} // namespace uking::action
