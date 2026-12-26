// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGelEnemyAppear.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GelEnemyAppear::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488ffcu, 0x10489000u, 0x10061674u>,
        sead::RuntimeTypeInfo::TypeNode<0x104875a8u, 0x104875acu, 0x10061664u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x10061654u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10061644u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10061634u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10061624u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10061614u>>(type);
}

void GelEnemyAppear::calc_() { botw::abi::tail_call<void>(0x0234565cu, this); }
void GelEnemyAppear::loadParams_() { botw::abi::tail_call<void>(0x023fea2cu, this); }

void GelEnemyAppear::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x020d411cu, this);
    auto* gval_1 = detail::readGlobalPtr(0x10486b28u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486b24u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        botw::abi::call<void>(0x020338e0u, detail::ptrOf(mActor));
        u8 val_3 = detail::readField<u8>(detail::ptrOf(mActor), 0xfb8);
        detail::writeField<f32>(detail::ptrOf(mActor), 0xf70, 1.0f);
        detail::writeField<u8>(detail::ptrOf(mActor), 0xfb8,
                               static_cast<u8>(((val_3 | 2u) & 0xfdu)));
        return;
    } else {
        detail::writeGlobal<u32>(0x10486b28u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10486b24u, static_cast<u32>(0x100616c4u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486b24u));
        if (res_4 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        botw::abi::call<void>(0x020338e0u, detail::ptrOf(mActor));
        u8 val_5 = detail::readField<u8>(detail::ptrOf(mActor), 0xfb8);
        detail::writeField<f32>(detail::ptrOf(mActor), 0xf70, 1.0f);
        detail::writeField<u8>(detail::ptrOf(mActor), 0xfb8,
                               static_cast<u8>(((val_5 | 2u) & 0xfdu)));
        return;
    }
}

void GelEnemyAppear::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x10486b28u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x023fec98u, this, detail::globalPtr(0x10486b24u));
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486b24u));
        if (res_2 == 0) {
            botw::abi::call<void>(0x023fec98u, this);
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x023fec98u, this);
            return;
        }
        botw::abi::call<void>(0x02033940u, detail::ptrOf(mActor));
        botw::abi::call<void>(0x023fec98u, this);
        return;
    } else {
        detail::writeGlobal<u32>(0x10486b28u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10486b24u, static_cast<u32>(0x100616c4u));
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x023fec98u, this, detail::globalPtr(0x10486b24u));
            return;
        }
        u32 res_3 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486b24u));
        if (res_3 == 0) {
            botw::abi::call<void>(0x023fec98u, this);
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x023fec98u, this);
            return;
        }
        botw::abi::call<void>(0x02033940u, detail::ptrOf(mActor));
        botw::abi::call<void>(0x023fec98u, this);
        return;
    }
}

bool GelEnemyAppear::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_2 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

BOTW_EXPORT(0x0224ed80, &GelEnemyAppear::enter_);
BOTW_EXPORT(0x0224ee30, &GelEnemyAppear::leave_);
BOTW_EXPORT(0x0224f188, &GelEnemyAppear::isFinished);
BOTW_EXPORT(0x0224ee2c, &GelEnemyAppear::calc_);
BOTW_EXPORT(0x0224eec8, &GelEnemyAppear::loadParams_);
BOTW_EXPORT(0x0224ed24, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0224f1d8, &GelEnemyAppear::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0224ecc0, &constructActionWithPad<GelEnemyAppear, 0x100616e8u, 0x020d40b8u, 0x8u>);

} // namespace uking::action
