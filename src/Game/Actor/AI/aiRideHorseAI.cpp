#include "Game/Actor/AI/aiRideHorseAI.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct RideHorseParamPackBuf {
    u8 mEntries[32 * 52]{};
    be<u32> mCount{};
};
BOTW_CHECK_SIZE(RideHorseParamPackBuf, 0x684);

bool safeStringsEqual(const sead::SafeString* lhs, const sead::SafeString* rhs) {
    virtualCall<void>(lhs, 0x04u, 2u);
    virtualCall<void>(lhs, 0x04u, 2u);
    const char* a = lhs->cstr();
    virtualCall<void>(rhs, 0x04u, 2u);
    const char* b = rhs->cstr();
    if (a == b)
        return true;
    const u8 nul = botw::global_at<u8, 0x10263a00u>();
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return false;
        if (ca == nul)
            return true;
    }
    return false;
}

void changeChildWithBoolParam(RideHorseAI* self, const char* child_name) {
    botw::GuestLocal<RideHorseParamPackBuf> pack;
    botw::abi::call<void>(0x0420cbd8u, pack->mEntries, 0x20u, 0x34u, 0x032dd340u);
    pack->mCount = 0u;
    botw::GuestLocal<sead::SafeString> param_key(rodataStr<0x102aab68u>(""));
    botw::abi::call<void>(0x030ec860u, pack.ptr(), 0u, param_key.ptr(), -1);
    aiChangeChildRaw(self, child_name,
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    botw::abi::call<void>(0x0420cd64u, pack->mEntries, 0x20u, 0x34u, 0x032dd3dcu, 0u, 0u);
}

} // namespace

void RideHorseAI::calc_() {
    const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>(mCalcCount)) + 1u);
    mCalcCount = count;
    if (count < 2)
        return;

    void* horse = botw::abi::call<void*>(0x0330c2b0u, rawPtr(mActor));
    if (!horse)
        return;

    const auto* state = virtualCall<const be<u32>*>(horse, 0xe8u, 132u);
    if (!state) {
        setFailed();
        return;
    }

    const auto* ride_info = virtualCall<const be<u32>*>(horse, 0xe8u, 130u);
    auto* child = vcallGetCurrentChild();
    botw::GuestLocal<sead::SafeString> child_name(child->getName());

    if (aiIsChildFinished(child)) {
        const bool is_special = ride_info != nullptr &&
                                ((static_cast<u32>(ride_info[0x40]) >> 10) & 1u) != 0u &&
                                ((static_cast<u32>(ride_info[0]) >> 11) & 1u) != 0u;
        if (is_special)
            changeChildWithBoolParam(this, rodataStr<0x102aab7cu>(""));
        else
            changeChildWithBoolParam(this, rodataStr<0x102aab60u>(""));
        return;
    }

    if (aiIsChildFailed(child)) {
        setFailed();
        return;
    }

    if (!aiIsChildChangeable(child))
        return;

    if ((static_cast<u32>(state[0]) & 0xffu) == 0u) {
        setFailed();
        return;
    }

    bool match_a = false;
    if (ride_info != nullptr && ((static_cast<u32>(ride_info[0x40]) >> 10) & 1u) != 0u) {
        botw::GuestLocal<sead::SafeString> expected_a(rodataStr<0x102aab60u>(""));
        match_a = safeStringsEqual(child_name.ptr(), expected_a.ptr());
    }
    if (match_a) {
        changeChildWithBoolParam(this, rodataStr<0x102aab7cu>(""));
        return;
    }

    bool match_b = false;
    if (ride_info != nullptr && ((static_cast<u32>(ride_info[0x40]) >> 10) & 1u) == 0u) {
        botw::GuestLocal<sead::SafeString> expected_b(rodataStr<0x102aab7cu>(""));
        match_b = safeStringsEqual(child_name.ptr(), expected_b.ptr());
    }
    if (match_b)
        changeChildWithBoolParam(this, rodataStr<0x102aab60u>(""));
}

bool RideHorseAI::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490240u, 0x10492d90u, 0x102aab24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x102aab14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102aab04u>>(type);
}

BOTW_EXPORT(0x032dca00, (&constructAiZero<RideHorseAI, kAiCtor, 0x102aaba8u>));
BOTW_EXPORT(0x032dca70, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x032dcc74, &RideHorseAI::calc_);
BOTW_EXPORT(0x032dd628, &aiHandlePendingChildChange);
BOTW_EXPORT(0x032dd664, &aiPostLeave);
BOTW_EXPORT(0x032dd670, &RideHorseAI::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
