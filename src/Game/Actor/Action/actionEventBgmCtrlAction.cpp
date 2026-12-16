#include "Game/Actor/Action/actionEventBgmCtrlAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct SafeStringRaw {
    gptr<const u8> mTop{};
    gptr<void> mVtable{};
};
BOTW_CHECK_OFFSET(SafeStringRaw, mTop, 0x00);
BOTW_CHECK_OFFSET(SafeStringRaw, mVtable, 0x04);

bool safeStringEqualsLiteral(sead::SafeString* lhsStr, u32 literalAddr) {
    botw::GuestLocal<SafeStringRaw> rhs;
    rhs->mTop = detail::globalPtr<const u8>(literalAddr);
    rhs->mVtable = detail::globalPtr(0x10263910u);

    detail::vcallAt<void>(lhsStr, 0x04, 0x1c);
    detail::vcallAt<void>(lhsStr, 0x04, 0x1c);
    const u8* lhsTop = detail::ptrOf(*reinterpret_cast<gptr<const u8>*>(lhsStr));
    detail::vcallAt<void>(rhs.ptr(), 0x04, 0x1c);
    const u8* rhsTop = detail::ptrOf(rhs->mTop);

    if (lhsTop == rhsTop) {
        return true;
    }
    const u8* a = detail::ptrOf(*reinterpret_cast<gptr<const u8>*>(lhsStr));
    const u8* b = detail::ptrOf(rhs->mTop);
    const u8 nullChar = detail::readGlobal<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        if (a[i] != b[i]) {
            return false;
        }
        if (a[i] == nullChar) {
            return true;
        }
    }
    return false;
}

} // namespace

bool EventBgmCtrlAction::oneShot_() {
    if (safeStringEqualsLiteral(&mCtrlType_d, 0x102d169cu)) {
        if (auto* mgr = botw::abi::call<void*>(0x03519e28u)) {
            botw::abi::call<void>(0x03529668u, mgr);
            return true;
        }
        return false;
    }
    if (safeStringEqualsLiteral(&mCtrlType_d, 0x102d16b8u)) {
        if (auto* mgr = botw::abi::call<void*>(0x03519fc0u)) {
            botw::abi::call<void>(0x0352890cu, mgr, 1u);
            return true;
        }
        return false;
    }
    if (safeStringEqualsLiteral(&mCtrlType_d, 0x102d1680u)) {
        if (auto* mgr = botw::abi::call<void*>(0x03519fc0u)) {
            botw::abi::call<void>(0x0352890cu, mgr, 0u);
            return true;
        }
        return false;
    }
    return false;
}

bool EventBgmCtrlAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd50u, 0x10493ff8u, 0x102d1670u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d1660u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d1650u>>(type);
}

void EventBgmCtrlAction::loadParams_() { getDynamicParam(&mCtrlType_d, "CtrlType"); }

BOTW_EXPORT(0x035005dc, &EventBgmCtrlAction::loadParams_);
BOTW_EXPORT(0x03500328, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0350037c, &EventBgmCtrlAction::oneShot_);
BOTW_EXPORT(0x035009e0, &EventBgmCtrlAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
