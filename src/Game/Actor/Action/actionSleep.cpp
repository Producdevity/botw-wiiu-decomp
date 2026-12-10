// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSleep.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool Sleep::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489168u, 0x1048916cu, 0x100a672cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100a671cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100a670cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a66fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a66ecu>>(type);
}

void Sleep::loadParams_() { botw::abi::tail_call<void>(0x023fea2cu, this); }

void Sleep::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x023fe95cu, this);
    detail::vcallAt<void>(this, 0xc, 0x104);
    auto* gval_1 = detail::readGlobalPtr(0x104867bcu);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104867b8u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0xa0c);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xa0c, static_cast<u32>((val_3 | 0x100u)));
        return;
    } else {
        detail::writeGlobal<u32>(0x104867bcu, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104867b8u, static_cast<u32>(0x100a6794u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104867b8u));
        if (res_4 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0xa0c);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xa0c, static_cast<u32>((val_5 | 0x100u)));
        return;
    }
}

void Sleep::leave_() {
    botw::abi::call<void>(0x023fec98u, this);
    auto* gval_1 = detail::readGlobalPtr(0x104867bcu);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104867b8u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0xa0c);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xa0c,
                                static_cast<u32>((val_3 & 0xfffffeffu)));
        return;
    } else {
        detail::writeGlobal<u32>(0x104867bcu, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104867b8u, static_cast<u32>(0x100a6794u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104867b8u));
        if (res_4 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0xa0c);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xa0c,
                                static_cast<u32>((val_5 & 0xfffffeffu)));
        return;
    }
}

BOTW_EXPORT(0x023e7ba4, &Sleep::enter_);
BOTW_EXPORT(0x023e7d18, &Sleep::leave_);
BOTW_EXPORT(0x023e7dac, &Sleep::loadParams_);
BOTW_EXPORT(0x023e7b48, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023e8110, &Sleep::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x023e7ae4, &constructActionWithPad<Sleep, 0x100a67c4u, 0x023fe8ecu, 0x8u>);

} // namespace uking::action
