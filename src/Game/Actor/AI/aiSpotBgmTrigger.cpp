#include "Game/Actor/AI/aiSpotBgmTrigger.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct InlineParamPackStorage {
    u8 params[32 * 52]{};
    be<s32> count{};
};
BOTW_CHECK_SIZE(InlineParamPackStorage, 0x684);

} // namespace

void SpotBgmTrigger::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<InlineParamPackStorage> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x0350fc88u);
    pack->count = 0;

    botw::GuestLocal<sead::SafeString> delay_key(rodataStr<0x102d43e4u>("SoundDelay"));
    botw::abi::call<void>(0x030ec67cu, pack.ptr(), 0u, delay_key.ptr(), -1);

    botw::GuestLocal<sead::SafeString> sound_key(rodataStr<0x102d43c8u>("Sound"));
    virtualCall<void>(&mSound_m, 0x04u, 2u);
    botw::abi::call<void>(0x030ec604u, pack.ptr(), mSound_m.cstr(), sound_key.ptr(), 0u, -1);

    botw::GuestLocal<sead::SafeString> inst_key(rodataStr<0x102d43d8u>("SLinkInst"));
    botw::GuestLocal<sead::SafeString> inst_val(rodataStr<0x102d43c0u>("SpotBgm"));
    virtualCall<void>(inst_val.ptr(), 0x04u, 2u);
    botw::abi::call<void>(0x030ec604u, pack.ptr(), inst_val->cstr(), inst_key.ptr(), 0u, -1);

    aiChangeChildRaw(this, rodataStr<0x102d43d0u>("再生"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x0350fd24u, 0u, 0u);
}

bool SpotBgmTrigger::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490250u, 0x104940e8u, 0x102d43b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x102d43a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d4390u>>(type);
}

BOTW_EXPORT(0x0350fa80, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0350fadc, &SpotBgmTrigger::enter_);
BOTW_EXPORT(0x0350fde0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0350fe1c, &aiPostLeave);
BOTW_EXPORT(0x0350fe28, &SpotBgmTrigger::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
