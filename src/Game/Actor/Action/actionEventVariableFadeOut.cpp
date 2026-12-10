// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventVariableFadeOut.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventVariableFadeOut::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104885d0u, 0x104885d4u, 0x10044a18u>,
        sead::RuntimeTypeInfo::TypeNode<0x104885c0u, 0x104885c4u, 0x10044a08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100449f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100449e8u>>(type);
}

bool EventVariableFadeOut::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021c6c40u, this, heap);
}
void EventVariableFadeOut::loadParams_() { botw::abi::tail_call<void>(0x021c6f70u, this); }

void EventVariableFadeOut::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x021c6cf0u, this);
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_2 != 0) {
        return;
    }
    u32 res_3 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_3 != 0) {
        return;
    }
    u32 res_4 = botw::abi::call<u32>(0x021c6c48u, this);
    if (res_4 == 0) {
        return;
    }
    botw::abi::call<void>(0x035f2a94u, res_4, 3u);
    detail::writeField<u32>(detail::globalPtr(res_4), 0x1ec, static_cast<u32>(1u));
}

void EventVariableFadeOut::leave_() {
    void* ptr_1 = detail::readPtr(this, 0x10);
    u32 val_2 = detail::readField<u32>(ptr_1, 0x0);
    if (static_cast<s32>(val_2) < 0) {
        void* obj_3 = botw::abi::call<void*>(0x021c6c48u, this, val_2);
        detail::vcallAt<void>(obj_3, 0xc, 0x264);
        detail::vcallAt<void>(obj_3, 0xc, 0x2c, 3u);
        return;
    }
    auto* gval_4 = detail::readGlobalPtr(0x1046d3acu);
    botw::abi::call<void>(0x031cb974u, gval_4, val_2);
    void* obj_5 = botw::abi::call<void*>(0x021c6c48u, this);
    detail::vcallAt<void>(obj_5, 0xc, 0x264);
    detail::vcallAt<void>(obj_5, 0xc, 0x2c, 3u);
}

BOTW_EXPORT(0x021c905c, &EventVariableFadeOut::enter_);
BOTW_EXPORT(0x021c9170, &EventVariableFadeOut::leave_);
BOTW_EXPORT(0x021c9058, &EventVariableFadeOut::init_);
BOTW_EXPORT(0x021c91e8, &EventVariableFadeOut::loadParams_);
BOTW_EXPORT(0x021c9004, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021c6becu>);
BOTW_EXPORT(0x021c99a4, &EventVariableFadeOut::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021c8fa0,
            &constructActionWithPad<EventVariableFadeOut, 0x10044c20u, 0x021c6b5cu, 0x10u>);

} // namespace uking::action
