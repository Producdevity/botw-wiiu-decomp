#include "Game/Actor/AI/aiSleepBedRoot.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct MsgMgrView {
    BOTW_PAD(0x0, 0x20);
    gptr<void> receiver20;
};
BOTW_CHECK_OFFSET(MsgMgrView, receiver20, 0x20);

} // namespace

SleepBedRoot* SleepBedRoot::construct(SleepBedRoot* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<SleepBedRoot*>(detail::allocObject(0x1b8u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x1015bc08u);
    detail::writeField<u32>(self, 0x40, 0x1015b9b4u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x20));
    detail::writeField<u32>(self, 0x2c, 0xffffffffu);
    detail::writeField<u32>(self, 0x30, 0xffffffffu);
    detail::writeField<u32>(self, 0x34, 0u);
    detail::writeField<u32>(self, 0x38, 0u);
    detail::writeField<u8>(self, 0x3c, 0u);
    detail::writeField<u8>(self, 0x48, 0u);
    detail::writeField<u32>(self, 0x44, 0x0180000bu);
    detail::writeField<u32>(self, 0x40, 0x101ad020u);
    detail::writeField<u32>(self, 0x40, 0x1015b9d4u);
    botw::abi::call<void>(0x031e004cu, detail::addOffset(self, 0x4c));
    return self;
}

void SleepBedRoot::calc_() {
    auto* actor = rawPtr(mActor);
    void* child = virtualCall<void*>(this, 0x0cu, 25);
    if (static_cast<u8>(mFlag3c) != 0u) {
        botw::GuestLocal<LocalStorage<0x11c>> req{};
        botw::abi::call<void>(0x031cf5fcu, req.ptr(), rodataStr<0x1015bbecu>(""),
                              rodataStr<0x1015bbecu>(""), rodataStr<0x1015bbe8u>(""));
        botw::abi::call<void>(0x031e083cu, &mSub4c, actor, req.ptr());
        botw::GuestLocal<be<u32>> msg_id{};
        *msg_id.ptr() = 0x00800002u;
        auto* mgr =
            reinterpret_cast<MsgMgrView*>(rawPtr(botw::global_at<gptr<void>, 0x1046d3acu>()));
        botw::abi::call<void>(0x03799f3cu, actor, rawPtr(mgr->receiver20), msg_id.ptr(), &mSub4c,
                              1u);
        botw::abi::call<void>(0x028e740cu, this);
        botw::abi::call<void>(0x031cf8d0u, req.ptr(), 2u);
    }

    if (virtualCall<u32>(child, 0x0cu, 4) == 0u && virtualCall<u32>(child, 0x0cu, 3) == 0u) {
        virtualCall<void>(child, 0x0cu, 5);
    }
}

void SleepBedRoot::leave_() { botw::abi::call<void>(0x028e740cu, this); }

bool SleepBedRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dbc0u, 0x1048dbc4u, 0x1015b9a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015b994u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015b984u>>(type);
}

BOTW_EXPORT(0x028e7220, &SleepBedRoot::construct);
BOTW_EXPORT(0x028e7458, &SleepBedRoot::calc_);
BOTW_EXPORT(0x028e7574, &SleepBedRoot::leave_);
BOTW_EXPORT(0x028e7d6c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028e7da8, &aiPostLeave);
BOTW_EXPORT(0x028e7e04, &SleepBedRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
