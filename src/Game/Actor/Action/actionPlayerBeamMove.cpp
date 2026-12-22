// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPlayerBeamMove.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerBeamMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a0b4u, 0x1048a0b8u, 0x1008e7ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a0acu, 0x1048a0b0u, 0x1008e7dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c38u, 0x10487c3cu, 0x1008e7ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008e7bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008e7acu>>(type);
}

void PlayerBeamMove::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02468d80u, this, params);
    const u64 handle = botw::abi::call<u64>(0x0359baa8u, detail::ptrOf(mActor),
                                            detail::globalPtr(0x1008e844u), 0u);
    mBeamHandleHi = static_cast<u32>(handle >> 32);
    mBeamHandleLo = static_cast<u32>(handle);
}

void PlayerBeamMove::leave_() {
    botw::abi::call<void>(0x024691c4u, this);
    void* handle = detail::readPtr(this, 0x74);
    if (handle != nullptr &&
        detail::readField<u32>(handle, 0x0c) == static_cast<u32>(mBeamHandleLo)) {
        void* mgr = detail::readPtr(handle, 0x10);
        void* arg_obj = detail::readPtr(detail::readPtr(handle, 0x14), 0);
        botw::abi::call<void>(0x03b9f470u, mgr, detail::globalPtr(0x1008e82cu), arg_obj);
        void* cur_handle = detail::readPtr(this, 0x74);
        void* cur_arg_obj = detail::readPtr(detail::readPtr(cur_handle, 0x14), 0);
        botw::abi::call<void>(0x03ba12a8u, mgr, cur_handle, detail::globalPtr(0x1008e82cu),
                              cur_arg_obj);
        botw::abi::call<void>(0x03b95ad8u, detail::readPtr(this, 0x74), -1);
    }
}

void PlayerBeamMove::loadParams_() { botw::abi::tail_call<void>(0x02469258u, this); }

BOTW_EXPORT(0x0235cecc, &PlayerBeamMove::enter_);
BOTW_EXPORT(0x0235cf24, &PlayerBeamMove::leave_);
BOTW_EXPORT(0x0235cfc4, &PlayerBeamMove::loadParams_);
BOTW_EXPORT(0x0235ce78, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02468d28u>);
BOTW_EXPORT(0x0235d8b8, &PlayerBeamMove::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0235ce08, &constructActionWithPad<PlayerBeamMove, 0x1008e880u, 0x02468c84u, 0x64u>);

} // namespace uking::action
