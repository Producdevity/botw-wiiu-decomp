// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkHopInAir.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkHopInAir::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488b88u, 0x10488b8cu, 0x100547b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x100547a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10054790u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10054780u>>(type);
}

bool ForkHopInAir::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0221d9ecu, this, heap);
}

void ForkHopInAir::leave_() { botw::abi::tail_call<void>(0x0221da18u, this); }

void ForkHopInAir::loadParams_() {
    botw::abi::call<void>(0x0221da1cu, this); // base::loadParams_
    getStaticParam(&mHopHeight_s, "HopHeight");
}

void ForkHopInAir::calc_() { botw::abi::tail_call<void>(0x0221da14u, this); }

void ForkHopInAir::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0221d9f4u, this);
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0344a3e8u, res_1, 1u);
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mHopHeight_s), 0x0);
    botw::abi::call<void>(0x0344e840u, res_1, fval_2);
}

bool ForkHopInAir::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    void* ptr_2 = detail::readPtr(this, 0x10);
    u32 val_3 = detail::readField<u32>(ptr_2, 0x0);
    if (val_3 != 0) {
        return ((0u & 0xffu)) != 0;
    } else {
        u32 res_4 = botw::abi::call<u32>(0x0220de2cu, this);
        if (res_4 != 0) {
            return ((1u & 0xffu)) != 0;
        }
        return ((0u & 0xffu)) != 0;
    }
}

bool ForkHopInAir::isFailed() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 2u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    void* ptr_2 = detail::readPtr(this, 0x10);
    u32 val_3 = detail::readField<u32>(ptr_2, 0x0);
    if (static_cast<s32>(val_3) != 1) {
        return ((0u & 0xffu)) != 0;
    } else {
        u32 res_4 = botw::abi::call<u32>(0x0220de2cu, this);
        if (res_4 != 0) {
            return ((1u & 0xffu)) != 0;
        }
        return ((0u & 0xffu)) != 0;
    }
}

bool ForkHopInAir::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 4u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    void* ptr_2 = detail::readPtr(this, 0x10);
    u32 val_3 = detail::readField<u32>(ptr_2, 0x0);
    if (static_cast<s32>(val_3) != 2) {
        return ((0u & 0xffu)) != 0;
    } else {
        u32 res_4 = botw::abi::call<u32>(0x0220de2cu, this);
        if (res_4 != 0) {
            return ((1u & 0xffu)) != 0;
        }
        return ((0u & 0xffu)) != 0;
    }
}

BOTW_EXPORT(0x0220dd6c, &ForkHopInAir::enter_);
BOTW_EXPORT(0x0220de8c, &ForkHopInAir::isFinished);
BOTW_EXPORT(0x0220dee4, &ForkHopInAir::isFailed);
BOTW_EXPORT(0x0220df3c, &ForkHopInAir::isChangeable);
BOTW_EXPORT(0x0220ddd0, &ForkHopInAir::calc_);
BOTW_EXPORT(0x0220e064, &ForkHopInAir::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0220dd14, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0221d998u>);
BOTW_EXPORT(0x0220dd68, &ForkHopInAir::init_);
BOTW_EXPORT(0x0220ddd4, &ForkHopInAir::leave_);
BOTW_EXPORT(0x0220ddd8, &ForkHopInAir::loadParams_);

BOTW_EXPORT(0x0220dca8, &constructActionWithPad<ForkHopInAir, 0x100547d4u, 0x0221d928u, 0x8u>);

} // namespace uking::action
