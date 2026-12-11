// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCSaleAppReception.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct RawSafeString {
    gptr<const char> mStringTop{};
    be<u32> mVptr{};
};
BOTW_CHECK_SIZE(RawSafeString, 0x08);

} // namespace

void NPCSaleAppReception::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (void* mgr = detail::readGlobalPtr(0x1046d5b0u); mgr != nullptr) {
        botw::GuestLocal<RawSafeString> str;
        str->mStringTop = detail::globalPtr<const char>(0x10085558u);
        str->mVptr = 0x10263910u;
        botw::abi::call<void>(0x032002d4u, mgr, 0u, str.ptr());
    }
    mState = 0u;
}

bool NPCSaleAppReception::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489dd8u, 0x10489ddcu, 0x10085548u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10085538u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10085528u>>(type);
}

bool NPCSaleAppReception::init_(sead::Heap* heap) {
    detail::writePtr(this, 0x10, heap);
    return true;
}

BOTW_EXPORT(0x0231e898, &NPCSaleAppReception::init_);
BOTW_EXPORT(0x0231e8a4, &NPCSaleAppReception::enter_);
BOTW_EXPORT(0x0231e844, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0231ee40, &NPCSaleAppReception::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
