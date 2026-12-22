#include "Game/Actor/AI/aiGambleTreasureBoxRoot.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct FlagMgrView {
    BOTW_PAD(0x0, 0x710);
    gptr<gptr<void>> sub710;
    be<u8> flag714;
    u8 pad715[3];
};
BOTW_CHECK_OFFSET(FlagMgrView, sub710, 0x710);
BOTW_CHECK_OFFSET(FlagMgrView, flag714, 0x714);

} // namespace

GambleTreasureBoxRoot* GambleTreasureBoxRoot::construct(GambleTreasureBoxRoot* self,
                                                        const InitArg* arg) {
    if (!self) {
        self = static_cast<GambleTreasureBoxRoot*>(detail::allocObject(0x54u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeField<u32>(self, 0x20, 0u);
    detail::writeField<u32>(self, 0x24, 0u);
    detail::writeField<u32>(self, 0x0c, 0x100fb1f8u);

    detail::writeField<u32>(self, 0x48, 0x100faef8u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x28));
    detail::writeField<u32>(self, 0x3c, 0u);
    detail::writeField<u32>(self, 0x40, 0u);
    detail::writeField<u32>(self, 0x38, 0xffffffffu);
    detail::writeField<u32>(self, 0x34, 0xffffffffu);
    detail::writeField<u8>(self, 0x44, 0u);
    detail::writeField<u8>(self, 0x50, 0u);
    detail::writeField<u32>(self, 0x4c, 0x01800005u);
    detail::writeField<u32>(self, 0x48, 0x101ad020u);
    detail::writeField<u32>(self, 0x48, 0x101ad478u);
    return self;
}

void GambleTreasureBoxRoot::calc_() {
    auto* actor = rawPtr(mActor);
    botw::GuestLocal<sead::SafeString> wait_key(rodataStr<0x100fb160u>("Wait"));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, wait_key.ptr()) == 0u) {
        void* child = virtualCall<void*>(this, 0x0cu, 25);
        if (virtualCall<u32>(child, 0x0cu, 4) != 0u) {
            botw::abi::call<void>(0x0262b1c8u, this);
        }
        return;
    }

    if (static_cast<u8>(mIsWaiting) == 0u)
        return;

    auto* mgr = reinterpret_cast<FlagMgrView*>(rawPtr(botw::global_at<gptr<void>, 0x1046d5b0u>()));
    if (!mgr)
        return;

    botw::GuestLocal<be<u8>> flag{};
    *flag.ptr() = 0u;
    botw::GuestLocal<sead::SafeString> flag_name(rodataStr<0x100fb174u>("GambleFlag"));
    botw::abi::call<void>(0x0320fa14u, rawPtr(*rawPtr(mgr->sub710)), flag.ptr(), flag_name.ptr(),
                          static_cast<u32>(mgr->flag714), 1u);
    if (static_cast<u8>(*flag.ptr()) != 0u) {
        const u32 item = botw::abi::call<u32>(0x02b786a8u, static_cast<u32>(mItemParam));
        botw::abi::call<void>(0x02b782f4u, actor, static_cast<u32>(mItemParam), item, 1u, 0u);
        if (item != 0u) {
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x100fb140u>("Drop"));
            botw::abi::call<void>(0x0339bd38u, rawPtr(mActor), key.ptr());
        }
        return;
    }

    if (void* event_mgr = rawPtr(botw::global_at<gptr<void>, 0x1046d3acu>())) {
        mIsWaiting = 0u;
        botw::abi::call<void>(0x0378da14u, mSub28);
        virtualCall<void>(mSub28, 0x20u, 2);
        botw::GuestLocal<LocalStorage<0x11c>> req{};
        void* req_ptr =
            botw::abi::call<void*>(0x031cf5fcu, req.ptr(), rodataStr<0x100fb19cu>(""),
                                   rodataStr<0x100fb148u>(""), rodataStr<0x100fb13cu>(""));
        botw::abi::call<void>(0x031c85e8u, event_mgr, req_ptr, rawPtr(mActor), 0u);
        botw::abi::call<void>(0x031cf8d0u, req.ptr(), 2u);
    }
}

bool GambleTreasureBoxRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c094u, 0x1048c098u, 0x100faee8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100faed8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100faec8u>>(type);
}

BOTW_EXPORT(0x0262b000, &GambleTreasureBoxRoot::construct);
BOTW_EXPORT(0x0262b2cc, &GambleTreasureBoxRoot::calc_);
BOTW_EXPORT(0x0262bd38, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0262bd74, &aiPostLeave);
BOTW_EXPORT(0x0262bdc4, &GambleTreasureBoxRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
