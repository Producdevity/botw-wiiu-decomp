#include "Game/Actor/AI/aiHorseWanderAI.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct InlineParamPackStorage {
    u8 params[32 * 52]{};
    be<s32> count{};
};
BOTW_CHECK_SIZE(InlineParamPackStorage, 0x684);

} // namespace

void HorseWanderAI::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<InlineParamPackStorage> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x032dc79cu);
    pack->count = 0;

    const char* child_name = botw::abi::call<const char*>(0x032dc460u, rawPtr(mActor), pack.ptr());
    botw::GuestLocal<sead::SafeString> key(child_name);
    virtualCall<void>(key.ptr(), 0x04u, 2u);
    aiChangeChildRaw(this, key->cstr(),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x032dc838u, 0u, 0u);
}

bool HorseWanderAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901d4u, 0x10492d8cu, 0x102aa960u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x102aa950u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102aa940u>>(type);
}

BOTW_EXPORT(0x032dc3a8, (&constructAiZero<HorseWanderAI, kAiCtor, 0x102aa9f4u>));
BOTW_EXPORT(0x032dc40c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x032dc608, &HorseWanderAI::enter_);
BOTW_EXPORT(0x032dc8fc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x032dc938, &aiPostLeave);
BOTW_EXPORT(0x032dc944, &HorseWanderAI::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
