#include "Game/Actor/Action/actionSceneBgmCtrlAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

#if BOTW_GUEST_LAYOUT
namespace {

bool matchCtrlType(const sead::SafeString& ctrl_type, u32 str_addr) {
    botw::GuestLocal<sead::SafeString> target(sead::SafeString::fromGuestAddr(str_addr));
    ctrl_type.callAssureTermination();
    ctrl_type.callAssureTermination();
    const char* const lhs = ctrl_type.cstr();
    target->callAssureTermination();
    const char* const rhs = target->cstr();
    if (lhs == rhs)
        return true;

    const u8 terminator = detail::readGlobal<u8>(0x10263a00u);
    const char* const cmp_lhs = ctrl_type.cstr();
    const char* const cmp_rhs = target->cstr();
    for (s32 i = 0; i <= sead::SafeString::kMaxLength; ++i) {
        const u8 lc = static_cast<u8>(cmp_lhs[i]);
        const u8 rc = static_cast<u8>(cmp_rhs[i]);
        if (lc != rc)
            return false;
        if (lc == terminator)
            return true;
    }
    return false;
}

bool callWithZeroArg(u32 fn_addr, void* target) {
    botw::GuestLocal<be<u32>> arg(0u);
    void* const ctx = botw::abi::call<void*>(0x035194bcu);
    botw::abi::call<void>(0x03513210u, ctx, arg.ptr());
    botw::abi::call<void>(fn_addr, target);
    return true;
}

bool callWithModeArg(u32 mode, u32 fn_addr) {
    botw::GuestLocal<be<u32>> mode_arg(mode);
    void* const ctrl = botw::abi::call<void*>(0x0351a11cu, mode_arg.ptr());
    if (ctrl == nullptr)
        return false;
    botw::abi::call<void>(fn_addr, ctrl);
    return true;
}

} // namespace
#endif

bool SceneBgmCtrlAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900e8u, 0x10494068u, 0x102d26a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d2694u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d2684u>>(type);
}

bool SceneBgmCtrlAction::oneShot_() {
#if BOTW_GUEST_LAYOUT
    if (matchCtrlType(mCtrlType_d, 0x102d26b4u)) {
        void* const ctrl = botw::abi::call<void*>(0x0351a430u);
        if (ctrl == nullptr)
            return false;
        botw::abi::call<void>(0x03551180u, ctrl);
        return true;
    }
    if (matchCtrlType(mCtrlType_d, 0x102d2864u)) {
        void* const ctrl = botw::abi::call<void*>(0x0351a430u);
        if (ctrl == nullptr)
            return false;
        botw::abi::call<void>(0x03551270u, ctrl);
        return true;
    }
    if (matchCtrlType(mCtrlType_d, 0x102d2878u)) {
        if (void* const ctrl_a = botw::abi::call<void*>(0x0351a430u))
            detail::writeField<u8>(ctrl_a, 0x18c, detail::readField<u8>(ctrl_a, 0x18c) | 1u);
        if (void* const ctrl_b = botw::abi::call<void*>(0x0351a5b0u))
            detail::writeField<u8>(ctrl_b, 0x168, detail::readField<u8>(ctrl_b, 0x168) | 1u);
        return true;
    }
    if (matchCtrlType(mCtrlType_d, 0x102d26c4u)) {
        void* const ctrl = botw::abi::call<void*>(0x03519b38u);
        if (ctrl == nullptr)
            return false;
        botw::abi::call<void>(0x035396b0u, ctrl);
        return true;
    }
    if (matchCtrlType(mCtrlType_d, 0x102d26dcu)) {
        if (void* const ctrl = botw::abi::call<void*>(0x03519b38u))
            botw::abi::call<void>(0x03539620u, ctrl, 0u);
        return true;
    }
    if (matchCtrlType(mCtrlType_d, 0x102d2754u)) {
        void* const ctrl = botw::abi::call<void*>(0x035195f0u);
        if (ctrl == nullptr)
            return false;
        detail::writeField<u8>(ctrl, 0xa0, detail::readField<u8>(ctrl, 0xa0) | 2u);
        return true;
    }
    if (matchCtrlType(mCtrlType_d, 0x102d2890u)) {
        void* const ctrl_a = botw::abi::call<void*>(0x035197b8u);
        if (ctrl_a != nullptr)
            callWithZeroArg(0x03515188u, ctrl_a);
        void* const ctrl_b = botw::abi::call<void*>(0x03519850u);
        if (ctrl_b != nullptr)
            callWithZeroArg(0x035183dcu, ctrl_b);
        void* const ctrl_c = botw::abi::call<void*>(0x035198e8u);
        if (ctrl_c != nullptr)
            callWithZeroArg(0x0351471cu, ctrl_c);
        return ctrl_a != nullptr || ctrl_b != nullptr || ctrl_c != nullptr;
    }
    if (matchCtrlType(mCtrlType_d, 0x102d27b4u)) {
        void* const ctrl = botw::abi::call<void*>(0x03519c78u);
        if (ctrl == nullptr)
            return false;
        botw::abi::call<void>(0x035106b8u, ctrl, 0u);
        return true;
    }
    if (matchCtrlType(mCtrlType_d, 0x102d28b0u)) {
        void* const ctrl = botw::abi::call<void*>(0x03519c78u);
        if (ctrl == nullptr)
            return false;
        botw::abi::call<void>(0x035106b8u, ctrl, 1u);
        return true;
    }
    if (matchCtrlType(mCtrlType_d, 0x102d26f4u))
        return callWithModeArg(1u, 0x0351c8ecu);
    if (matchCtrlType(mCtrlType_d, 0x102d28c8u))
        return callWithModeArg(1u, 0x0351c9a4u);
    if (matchCtrlType(mCtrlType_d, 0x102d28ecu))
        return callWithModeArg(3u, 0x0351c8ecu);
    if (matchCtrlType(mCtrlType_d, 0x102d27ccu))
        return callWithModeArg(3u, 0x0351c9a4u);
    if (matchCtrlType(mCtrlType_d, 0x102d2714u))
        return callWithModeArg(2u, 0x0351c8ecu);
    if (matchCtrlType(mCtrlType_d, 0x102d2910u))
        return callWithModeArg(2u, 0x0351c9a4u);
    if (matchCtrlType(mCtrlType_d, 0x102d2734u))
        return callWithModeArg(0u, 0x0351c8ecu);
    if (matchCtrlType(mCtrlType_d, 0x102d2934u))
        return callWithModeArg(0u, 0x0351c9a4u);
    if (matchCtrlType(mCtrlType_d, 0x102d2770u)) {
        void* const ctrl = botw::abi::call<void*>(0x0351a08cu);
        if (ctrl == nullptr)
            return false;
        botw::GuestLocal<be<u32>> state_arg(0u);
        void* const ctx = botw::abi::call<void*>(0x035194bcu);
        botw::abi::call<void>(0x03513210u, ctx, state_arg.ptr());
        botw::GuestLocal<be<u32>> target_arg(0u);
        botw::abi::call<void>(0x035340a8u, ctrl, target_arg.ptr());
        return true;
    }
    if (matchCtrlType(mCtrlType_d, 0x102d2958u)) {
        void* const ctrl = botw::abi::call<void*>(0x0351a3a0u);
        if (ctrl == nullptr)
            return false;
        return callWithZeroArg(0x03534cf0u, ctrl);
    }
    if (matchCtrlType(mCtrlType_d, 0x102d27f0u)) {
        void* const ctrl = botw::abi::call<void*>(0x0351a3a0u);
        if (ctrl == nullptr)
            return false;
        botw::abi::call<void>(0x03534d68u, ctrl);
        return true;
    }
    if (matchCtrlType(mCtrlType_d, 0x102d2784u)) {
        void* const ctrl = botw::abi::call<void*>(0x0351a68cu);
        if (ctrl == nullptr)
            return false;
        botw::abi::call<void>(0x03531d60u, ctrl);
        return true;
    }
    if (matchCtrlType(mCtrlType_d, 0x102d280cu)) {
        void* const ctrl = botw::abi::call<void*>(0x0351a68cu);
        if (ctrl == nullptr)
            return false;
        botw::abi::call<void>(0x03531de8u, ctrl);
        return true;
    }
    if (matchCtrlType(mCtrlType_d, 0x102d2798u)) {
        void* const ctrl = botw::abi::call<void*>(0x0351a68cu);
        if (ctrl == nullptr)
            return false;
        botw::GuestLocal<be<u32>> arg(4u);
        botw::abi::call<void>(0x03532078u, ctrl, arg.ptr());
        return true;
    }
    if (matchCtrlType(mCtrlType_d, 0x102d282cu)) {
        void* const ctrl = botw::abi::call<void*>(0x0351a68cu);
        if (ctrl == nullptr)
            return false;
        botw::GuestLocal<be<u32>> arg(1u);
        botw::abi::call<void>(0x035313a4u, ctrl, arg.ptr());
        return true;
    }
    if (matchCtrlType(mCtrlType_d, 0x102d2848u)) {
        void* const ctrl = botw::abi::call<void*>(0x0351a68cu);
        if (ctrl == nullptr)
            return false;
        botw::GuestLocal<be<u32>> arg(2u);
        botw::abi::call<void>(0x035313a4u, ctrl, arg.ptr());
        return true;
    }
    return false;
#else
    return false;
#endif
}

void SceneBgmCtrlAction::loadParams_() { getDynamicParam(&mCtrlType_d, "CtrlType"); }

BOTW_EXPORT(0x035056c0, &SceneBgmCtrlAction::oneShot_);
BOTW_EXPORT(0x035068e4, &SceneBgmCtrlAction::loadParams_);
BOTW_EXPORT(0x0350566c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x03506ce8, &SceneBgmCtrlAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
