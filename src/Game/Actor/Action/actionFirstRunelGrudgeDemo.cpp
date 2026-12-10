// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFirstRunelGrudgeDemo.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool FirstRunelGrudgeDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048862cu, 0x10488630u, 0x100464fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487fd4u, 0x10487fd8u, 0x100464ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487fccu, 0x10487fd0u, 0x100464dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100464ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100464bcu>>(type);
}

bool FirstRunelGrudgeDemo::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0216e7a8u, this, heap);
}
void FirstRunelGrudgeDemo::calc_() { botw::abi::tail_call<void>(0x0216eb9cu, this); }
void FirstRunelGrudgeDemo::leave_() { botw::abi::tail_call<void>(0x0216ebd0u, this); }
void FirstRunelGrudgeDemo::loadParams_() { botw::abi::tail_call<void>(0x0216ec64u, this); }

void FirstRunelGrudgeDemo::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0216eaf8u, this);
    botw::abi::call<void>(0x0383ec68u, detail::ptrOf(mActor), 0x19u, 0u, 0u);
    auto* gval_1 = detail::readGlobalPtr(0x104867c4u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104867c0u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u16 val_3 = detail::readField<u16>(detail::ptrOf(mActor), 0x16cc);
        u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0x1804);
        detail::writeField<u16>(detail::ptrOf(mActor), 0x16cc,
                                static_cast<u16>((val_3 & 0xffffffbfu)));
        detail::writeField<u32>(detail::ptrOf(mActor), 0x1804,
                                static_cast<u32>((val_4 | 0x80000u)));
        return;
    } else {
        detail::writeGlobal<u32>(0x104867c4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104867c0u, static_cast<u32>(0x1004654cu));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_5 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104867c0u));
        if (res_5 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u16 val_6 = detail::readField<u16>(detail::ptrOf(mActor), 0x16cc);
        u32 val_7 = detail::readField<u32>(detail::ptrOf(mActor), 0x1804);
        detail::writeField<u16>(detail::ptrOf(mActor), 0x16cc,
                                static_cast<u16>((val_6 & 0xffffffbfu)));
        detail::writeField<u32>(detail::ptrOf(mActor), 0x1804,
                                static_cast<u32>((val_7 | 0x80000u)));
        return;
    }
}

BOTW_EXPORT(0x021d1a14, &FirstRunelGrudgeDemo::enter_);
BOTW_EXPORT(0x021d1a10, &FirstRunelGrudgeDemo::init_);
BOTW_EXPORT(0x021d1ac8, &FirstRunelGrudgeDemo::calc_);
BOTW_EXPORT(0x021d1acc, &FirstRunelGrudgeDemo::leave_);
BOTW_EXPORT(0x021d1ad0, &FirstRunelGrudgeDemo::loadParams_);
BOTW_EXPORT(0x021d19bc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0216e754u>);
BOTW_EXPORT(0x021d1da4, &FirstRunelGrudgeDemo::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021d1958,
            &constructActionWithPad<FirstRunelGrudgeDemo, 0x10046570u, 0x0216e6e4u, 0x70u>);

} // namespace uking::action
