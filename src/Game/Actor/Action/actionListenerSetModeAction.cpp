#include "Game/Actor/Action/actionListenerSetModeAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct SafeStringRaw {
    gptr<const u8> mTop{};
    gptr<void> mVtable{};
};
BOTW_CHECK_OFFSET(SafeStringRaw, mTop, 0x00);
BOTW_CHECK_OFFSET(SafeStringRaw, mVtable, 0x04);

struct ListenerSubView {
    BOTW_PAD(0x00, 0x64);
    be<s32> mMode64;
};
BOTW_CHECK_OFFSET(ListenerSubView, mMode64, 0x64);

struct ListenerMgrView {
    BOTW_PAD(0x00, 0x2c);
    gptr<ListenerSubView> mSub2c;
};
BOTW_CHECK_OFFSET(ListenerMgrView, mSub2c, 0x2c);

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

bool ListenerSetModeAction::oneShot_() {
    auto setMode = [](s32 mode) {
        auto* mgr = detail::readGlobalPtr<ListenerMgrView>(0x1047c390u);
        detail::ptrOf(mgr->mSub2c)->mMode64 = mode;
    };

    if (safeStringEqualsLiteral(&mMode_d, 0x102d2294u)) {
        setMode(5);
        return true;
    }
    if (safeStringEqualsLiteral(&mMode_d, 0x102d228cu)) {
        setMode(6);
        return true;
    }
    if (safeStringEqualsLiteral(&mMode_d, 0x102d229cu)) {
        setMode(0);
        return true;
    }
    return false;
}

bool ListenerSetModeAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe14u, 0x10494058u, 0x102d227cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d226cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d225cu>>(type);
}

void ListenerSetModeAction::loadParams_() { getDynamicParam(&mMode_d, "Mode"); }

BOTW_EXPORT(0x03504320, &ListenerSetModeAction::loadParams_);
BOTW_EXPORT(0x03504080, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x035040d4, &ListenerSetModeAction::oneShot_);
BOTW_EXPORT(0x03504764, &ListenerSetModeAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
