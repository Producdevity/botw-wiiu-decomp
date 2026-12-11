// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRequestEvent.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct EventReqBuf {
    BOTW_PAD(0x00, 0x30);
    be<u8> mB30{};
    be<u8> mB31{};
    be<u8> mB32{};
    be<u8> mB33{};
    be<u32> mU34{};
    be<u32> mU38{};
    be<u32> mU3c{};
};
BOTW_CHECK_SIZE(EventReqBuf, 0x40);

struct EventEntryBuf {
    u8 mStorage[0x120]{};
};

} // namespace

void RequestEvent::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* eventMgr =
        detail::ptrOf(*reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x1046d3acu)));
    if (!eventMgr) {
        detail::setFailed(this);
        return;
    }
    botw::GuestLocal<EventReqBuf> req;
    botw::GuestLocal<EventEntryBuf> entryBuf;
    req->mU38 = 0;
    req->mB30 = 0;
    req->mB31 = 0;
    req->mU3c = 0;
    req->mU34 = 0;
    req->mB33 = 0;
    req->mB32 = 0;
    botw::abi::call<void>(0x031ce948u, entryBuf.ptr());
    botw::abi::call<void>(0x02384900u, this, req.ptr(), entryBuf.ptr());
    botw::abi::call<void>(0x031ca008u, eventMgr, req.ptr());
    if (*reinterpret_cast<const u8*>(detail::ptrOf(mIsWaitRun_s)) == 0) {
        detail::setFinished(this);
    }
    botw::abi::call<void>(0x031cf8d0u, entryBuf.ptr(), 2u);
}

bool RequestEvent::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a2e0u, 0x1048a2e4u, 0x10094c84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10094c0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10094bfcu>>(type);
}

bool RequestEvent::init_(sead::Heap* heap) { return true; }

void RequestEvent::leave_() {}

void RequestEvent::loadParams_() {
    getStaticParam(&mIsSelfEvent_s, "IsSelfEvent");
    getStaticParam(&mIsAddEntrySelfName_s, "IsAddEntrySelfName");
    getStaticParam(&mIsLoadEvent_s, "IsLoadEvent");
    getStaticParam(&mIsPauseOtherActors_s, "IsPauseOtherActors");
    getStaticParam(&mIsWaitRun_s, "IsWaitRun");
    getStaticParam(&mEventName_s, "EventName");
    getStaticParam(&mEntryPointName_s, "EntryPointName");
}

void RequestEvent::calc_() {}

BOTW_EXPORT(0x0238550c, &RequestEvent::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02384684, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023855c8, &RequestEvent::init_);
BOTW_EXPORT(0x02384a2c, &RequestEvent::leave_);
BOTW_EXPORT(0x02384a30, &RequestEvent::loadParams_);

BOTW_EXPORT(0x02384960, &RequestEvent::enter_);
BOTW_EXPORT(0x02384a28, &RequestEvent::calc_);

} // namespace uking::action
