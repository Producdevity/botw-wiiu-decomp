// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGolemDieFromRagdoll.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

GolemDieFromRagdoll* GolemDieFromRagdoll::construct(GolemDieFromRagdoll* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<GolemDieFromRagdoll*>(detail::allocObject(0x9cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x1006597cu);
    for (s32 off = 0x10; off <= 0x24; off += 4) {
        detail::writeField<u32>(self, off, 0u);
    }
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x28), 4u, 0x10u, 0x02262a74u);
    for (s32 off = 0x68; off <= 0x80; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
    const u32 zero_bits = detail::readGlobal<u32>(0x10065880u);
    detail::writeField<u32>(self, 0x88, zero_bits);
    detail::writeField<u32>(self, 0x8c, zero_bits);
    detail::writeField<u32>(self, 0x90, zero_bits);
    detail::writeField<u32>(self, 0x98, 0u);
    detail::writeField<u32>(self, 0x94, 0xffffffffu);
    return self;
}

bool GolemDieFromRagdoll::init_(sead::Heap* heap) { return true; }

void GolemDieFromRagdoll::calc_() {
    const f32 timer = detail::readField<f32>(this, 0x88);
    const f32 limit = detail::readGlobal<f32>(0x10065894u);
    if (timer > limit) {
        const s32 next_count = detail::readField<s32>(this, 0x98) + 1;
        detail::writeField<s32>(this, 0x98, next_count);
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x88));
        botw::abi::call<void>(0x02261ca0u, this);
    } else {
        detail::setFinished(this);
        botw::abi::call<void>(0x02261ca0u, this);
    }

    if (detail::readField<s32>(this, 0x98) == 2) {
        const f32 zero = detail::readGlobal<f32>(0x10065880u);
        if (static_cast<f32>(*detail::ptrOf(mBlownHeight_s)) > zero ||
            static_cast<f32>(*detail::ptrOf(mBlownSpeed_s)) > zero) {
            botw::abi::call<void>(0x02261db0u, this);
            return;
        }
    }
    botw::abi::call<void>(0x02262048u, this);
}

void GolemDieFromRagdoll::leave_() {}

bool GolemDieFromRagdoll::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104891a4u, 0x104891a0u, 0x10065860u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100657d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100657c8u>>(type);
}

BOTW_EXPORT(0x02261780, &GolemDieFromRagdoll::construct);
BOTW_EXPORT(0x0226196c, &GolemDieFromRagdoll::init_);
BOTW_EXPORT(0x022623a0, &GolemDieFromRagdoll::calc_);
BOTW_EXPORT(0x0226246c, &GolemDieFromRagdoll::leave_);
BOTW_EXPORT(0x02262b28, &GolemDieFromRagdoll::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
