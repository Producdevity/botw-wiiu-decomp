#include "Game/Actor/AI/aiDgnObj_DLC_DungeonRotateTag.h"
#include "Game/Actor/AI/aiGuest.h"
#include "botw/globals.h"

namespace uking::ai {

namespace {

struct RotateTagMgrView {
    BOTW_PAD(0x0, 0x14);
    be<u32> mActiveIdx;
    BOTW_PAD(0x18, 0xa68);
    be<u32> mSlotFlags[2];
};
BOTW_CHECK_OFFSET(RotateTagMgrView, mActiveIdx, 0x14);
BOTW_CHECK_OFFSET(RotateTagMgrView, mSlotFlags, 0xa80);

} // namespace

void DgnObj_DLC_DungeonRotateTag::calc_() {
    auto* mgr =
        reinterpret_cast<RotateTagMgrView*>(rawPtr(botw::global_at<gptr<void>, 0x10463748u>()));
    if (mgr == nullptr)
        return;

    auto* actor = rawPtr(mActor);
    if (actor == nullptr)
        return;

    const s32 inRange = botw::abi::call<s32>(0x02a19644u, mgr, actor);
    if (botw::abi::call<s32>(0x0339a0e0u, actor) != 0) {
        const s32 signaled = botw::abi::call<s32>(0x0339a0d0u, actor);
        if (inRange != 0) {
            if (signaled == 0)
                vcallSelf<void, 0x11cu>(this);
        } else {
            if (signaled != 0)
                vcallSelf<void, 0x114u>(this);
        }
    }

    if (inRange != 0) {
        botw::GuestLocal<sead::SafeString> kOff(sead::SafeString::fromGuestAddr(0x100e02e0u));
        if (botw::abi::call<s32>(0x037b82e8u, this, kOff.ptr()) != 0) {
            const u32 idx = static_cast<u32>(mgr->mActiveIdx) ^ 1u;
#if BOTW_GUEST_LAYOUT
            const u32 addr = botw::host_to_guest(mgr) + (idx << 2) + 0xa80u;
            const u32 flags = static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
#else
            const u32 flags = static_cast<u32>(mgr->mSlotFlags[idx & 1u]);
#endif
            if ((flags & 0x4u) == 0u)
                aiChangeChildRaw(this, rodataStr<0x100e02e8u>("On"), nullptr);
        }
    } else {
        botw::GuestLocal<sead::SafeString> kOn(sead::SafeString::fromGuestAddr(0x100e02e8u));
        if (botw::abi::call<s32>(0x037b82e8u, this, kOn.ptr()) != 0)
            aiChangeChildRaw(this, rodataStr<0x100e02e0u>("Off"), nullptr);
    }
}

bool DgnObj_DLC_DungeonRotateTag::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b9e0u, 0x1048b9e4u, 0x100e02c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e02b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e02a8u>>(type);
}

BOTW_EXPORT(0x02561a28, (&constructAiZero<DgnObj_DLC_DungeonRotateTag, kAiCtor, 0x100e0328u>));
BOTW_EXPORT(0x02561a9c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02561b6c, &DgnObj_DLC_DungeonRotateTag::calc_);
BOTW_EXPORT(0x02561e74, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02561eb0, &aiPostLeave);
BOTW_EXPORT(0x02561ebc, &DgnObj_DLC_DungeonRotateTag::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
