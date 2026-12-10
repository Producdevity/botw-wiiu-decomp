// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarn.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool Warn::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ae7cu, 0x1048ae80u, 0x100b87f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048795cu, 0x10487960u, 0x100b87e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100b87d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b87c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b87b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b87a8u>>(type);
}

void Warn::calc_() { botw::abi::tail_call<void>(0x023fe62cu, this); }
void Warn::loadParams_() { botw::abi::tail_call<void>(0x023fe630u, this); }

void Warn::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x023fe5b0u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x38c);
    if (val_1 == 0) {
        return;
    }
    u8 val_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x26c);
    detail::writeField<u8>(detail::globalPtr(val_1), 0x26c, static_cast<u8>((val_2 | 2u)));
}

void Warn::leave_() {
    botw::abi::call<void>(0x023fe894u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x38c);
    if (val_1 == 0) {
        return;
    }
    u8 val_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x26c);
    detail::writeField<u8>(detail::globalPtr(val_1), 0x26c, static_cast<u8>((val_2 & 0xfffffffdu)));
}

BOTW_EXPORT(0x0244c028, &Warn::enter_);
BOTW_EXPORT(0x0244c074, &Warn::leave_);
BOTW_EXPORT(0x0244c070, &Warn::calc_);
BOTW_EXPORT(0x0244c0bc, &Warn::loadParams_);
BOTW_EXPORT(0x0244c1a0, &Warn::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0244bf60, &constructActionWithPad<Warn, 0x100b8810u, 0x023fe510u, 0x14u>);

} // namespace uking::action
