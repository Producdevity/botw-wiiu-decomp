// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChangeScheduleAnchor.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

template <typename T> inline T* rawPtr(T* ptr) noexcept { return ptr; }
#if BOTW_GUEST_LAYOUT
template <typename T> inline T* rawPtr(const gptr<T>& ptr) noexcept { return static_cast<T*>(ptr); }
#endif

s32 measureStringLength(const char* str, u8 nul) {
    s32 len = 0;
    while (static_cast<u8>(str[len]) != nul) {
        ++len;
        if (len > 0x80000)
            return 0;
    }
    return len;
}

} // namespace

bool ChangeScheduleAnchor::oneShot_() {
    void* actor = rawPtr(mActor);
    if (detail::readGlobal<u32>(0x104868f4u) == 0u) {
        detail::writeGlobal<u32>(0x104868f4u, 1u);
        detail::writeGlobal<u32>(0x104868f8u, 0x1002abc0u);
    }
    if (actor == nullptr ||
        detail::vcallAt<s32>(actor, 0xe8, 0x0c, botw::global_ptr_at<u8, 0x104868f8u>()) == 0 ||
        actor == nullptr) {
        return true;
    }

    botw::GuestLocal<sead::FixedSafeString<32>> anchor_key(sead::SafeString::NoInitTag{});
    anchor_key->mStringTop = anchor_key->mBuffer;
    anchor_key->mBufferSize = 32;
    detail::writeField<u32>(anchor_key.ptr(), 0x04, 0x10263950u);
    botw::abi::call<void>(0x030b0fbcu, anchor_key.ptr());

    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    char* key_buf = const_cast<char*>(rawPtr(anchor_key->mStringTop));
    detail::writeField<u8>(key_buf, 0, nul);
    detail::writeField<u32>(anchor_key.ptr(), 0x04, 0x1002ab68u);

    mScheduleName_d.callAssureTermination();
    const char* sched_str = rawPtr(mScheduleName_d.mStringTop);
    if (key_buf != sched_str) {
        mScheduleName_d.callAssureTermination();
        sched_str = rawPtr(mScheduleName_d.mStringTop);
        s32 len = measureStringLength(sched_str, nul);
        const s32 cap = static_cast<s32>(anchor_key->mBufferSize);
        if (len >= cap)
            len = cap - 1;
        botw::abi::call<void>(0x0200bfccu, key_buf, sched_str, static_cast<u32>(len), 0u);
        detail::writeField<u8>(key_buf, len, nul);
    }

    mAnchorUniqueName_d.callAssureTermination();
    botw::abi::call<void>(0x030b0f34u, anchor_key.ptr(), botw::global_ptr_at<u8, 0x1002abd0u>(),
                          rawPtr(mAnchorUniqueName_d.mStringTop));

    anchor_key->callAssureTermination();
    char* actor_dst = detail::readPtr<char>(actor, 0x760);
    const char* formatted = rawPtr(anchor_key->mStringTop);
    if (actor_dst != formatted) {
        anchor_key->callAssureTermination();
        formatted = rawPtr(anchor_key->mStringTop);
        s32 len = measureStringLength(formatted, nul);
        const s32 cap = detail::readField<s32>(actor, 0x768);
        if (len >= cap)
            len = cap - 1;
        botw::abi::call<void>(0x0200bfccu, actor_dst, formatted, static_cast<u32>(len), 0u);
        detail::writeField<u8>(actor_dst, len, nul);
    }
    return true;
}

void ChangeScheduleAnchor::loadParams_() {
    getDynamicParam(&mScheduleName_d, "ScheduleName");
    getDynamicParam(&mAnchorUniqueName_d, "AnchorUniqueName");
}

bool ChangeScheduleAnchor::init_(sead::Heap* heap) { return true; }

bool ChangeScheduleAnchor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487c04u, 0x10487c08u, 0x1002ab28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002ab18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002ab08u>>(type);
}

BOTW_EXPORT(0x0213c3e0, &ChangeScheduleAnchor::loadParams_);

BOTW_EXPORT(0x0213c158, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0213c1ac, &ChangeScheduleAnchor::oneShot_);
BOTW_EXPORT(0x0213c3d8, &ChangeScheduleAnchor::init_);
BOTW_EXPORT(0x0213cae8, &ChangeScheduleAnchor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
