// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSideWalk.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool SideWalk::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a66cu, 0x1048a670u, 0x1009f148u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a650u, 0x1048a64cu, 0x1009f138u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487160u, 0x1048715cu, 0x1009f128u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1009f118u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009f108u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009f0f8u>>(type);
}

bool SideWalk::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023b6548u, this, heap);
}

void SideWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x023b6550u, this, params);
    const char* name = detail::ptrOf(mASKeyName_s.mStringTop);
    if (name[0] != '\0') {
        detail::vcallAt<void>(&mASKeyName_s, 4, 0x1c);
        const u8 ignore_same = *reinterpret_cast<const u8*>(detail::ptrOf(mIsIgnoreSameAS_s));
        botw::abi::call<void>(0x037946f0u, this, detail::ptrOf(mASKeyName_s.mStringTop),
                              static_cast<u32>(ignore_same), 0u, 0u, -1.0f);
    }
}

void SideWalk::calc_() { botw::abi::tail_call<void>(0x023b6554u, this); }
void SideWalk::leave_() { botw::abi::tail_call<void>(0x023b6558u, this); }

void SideWalk::loadParams_() {
    botw::abi::call<void>(0x023b655cu, this);
    getStaticParam(&mIsIgnoreSameAS_s, "IsIgnoreSameAS");
    getStaticParam(&mASKeyName_s, "ASKeyName");
}

BOTW_EXPORT(0x023b8a20, &SideWalk::loadParams_);
BOTW_EXPORT(0x023b8998, &SideWalk::init_);
BOTW_EXPORT(0x023b899c, &SideWalk::enter_);
BOTW_EXPORT(0x023b8a18, &SideWalk::calc_);
BOTW_EXPORT(0x023b8a1c, &SideWalk::leave_);
BOTW_EXPORT(0x023b8944, &ksys::act::ai::ActionBase::destroyBaseDefault<0x023b64ecu>);
BOTW_EXPORT(0x023b8b48, &SideWalk::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
