// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBeeDamaged.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool BeeDamaged::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104879c4u, 0x104879c0u, 0x10024f80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10024f70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10024f60u>>(type);
}

bool BeeDamaged::init_(sead::Heap* heap) { return true; }

void BeeDamaged::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mSubActorSpeed_s, "SubActorSpeed");
    getStaticParam(&mAddYSpeed_s, "AddYSpeed");
}

void BeeDamaged::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x104879bcu);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x02b611d8u, detail::ptrOf(mActor));
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104879c8u));
        if (res_2 == 0) {
            botw::abi::call<void>(0x02b611d8u, detail::ptrOf(mActor));
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x02b611d8u, detail::ptrOf(mActor));
            return;
        }
        detail::writeField<u32>(detail::ptrOf(mActor), 0xf90, static_cast<u32>(0u));
        botw::abi::call<void>(0x02b611d8u, detail::ptrOf(mActor));
        return;
    } else {
        detail::writeGlobal<u32>(0x104879bcu, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104879c8u, static_cast<u32>(0x10024ff0u));
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x02b611d8u, detail::ptrOf(mActor));
            return;
        }
        u32 res_3 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104879c8u));
        if (res_3 == 0) {
            botw::abi::call<void>(0x02b611d8u, detail::ptrOf(mActor));
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x02b611d8u, detail::ptrOf(mActor));
            return;
        }
        detail::writeField<u32>(detail::ptrOf(mActor), 0xf90, static_cast<u32>(0u));
        botw::abi::call<void>(0x02b611d8u, detail::ptrOf(mActor));
        return;
    }
}

BOTW_EXPORT(0x02114af4, &BeeDamaged::leave_);
BOTW_EXPORT(0x02114eec, &BeeDamaged::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021142fc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02114350, &BeeDamaged::init_);
BOTW_EXPORT(0x02114b90, &BeeDamaged::loadParams_);

} // namespace uking::action
