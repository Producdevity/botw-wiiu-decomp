// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSimpleUniqueTalk.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void SimpleUniqueTalk::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02dc8934u, detail::readGlobalPtr(0x1046407cu), detail::ptrOf(mActor));
    if (void* ui = detail::readGlobalPtr(0x1047b054u); ui != nullptr) {
        if (botw::abi::call<u32>(0x035fd7c8u, ui) != 0)
            botw::abi::call<void>(0x035fede0u, ui, 0u);
    }
}

void SimpleUniqueTalk::loadParams_() { getDynamicParam(&mMstxtName_d, "MstxtName"); }

bool SimpleUniqueTalk::init_(sead::Heap* heap) { return true; }

void SimpleUniqueTalk::leave_() {}

bool SimpleUniqueTalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a6a4u, 0x1048a6a8u, 0x1009fc00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009fbf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009fbe0u>>(type);
}

BOTW_EXPORT(0x023bb15c, &SimpleUniqueTalk::loadParams_);

BOTW_EXPORT(0x023bab18, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023bab6c, &SimpleUniqueTalk::init_);
BOTW_EXPORT(0x023bab74, &SimpleUniqueTalk::enter_);
BOTW_EXPORT(0x023bb158, &SimpleUniqueTalk::leave_);
BOTW_EXPORT(0x023bc1d8, &SimpleUniqueTalk::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
