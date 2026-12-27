// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionDemoPlayerZoraRide.h"

#include <array>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

using ActorRtti = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101c7f58u>;

struct ZoraActorView {
    BOTW_PAD(0x00, 0x04);
    sead::SafeString mName{};
    BOTW_PAD(0x0c, 0xdc);
    be<u32> mVtable{};
    BOTW_PAD(0xec, 0x2a8);
    gptr<void> mXLink{};
    BOTW_PAD(0x398, 0x4a4);
    be<u32> mFlags83C{};
    BOTW_PAD(0x840, 0x04);
    be<u32> mFlags844{};
    BOTW_PAD(0x848, 0x98);
    be<u32> mFlags8E0{};
    BOTW_PAD(0x8e4, 0x38);
    sead::SafeString mSubName{};
};
BOTW_CHECK_OFFSET(ZoraActorView, mName, 0x04);
BOTW_CHECK_OFFSET(ZoraActorView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(ZoraActorView, mXLink, 0x394);
BOTW_CHECK_OFFSET(ZoraActorView, mFlags83C, 0x83c);
BOTW_CHECK_OFFSET(ZoraActorView, mFlags844, 0x844);
BOTW_CHECK_OFFSET(ZoraActorView, mFlags8E0, 0x8e0);
BOTW_CHECK_OFFSET(ZoraActorView, mSubName, 0x91c);

void initGuestSafeString(sead::SafeString& out, u32 guest_str_addr) {
#if BOTW_GUEST_LAYOUT
    out.mStringTop = gptr<const char>::from_raw(guest_str_addr);
    out.mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
#else
    (void)guest_str_addr;
    out.mStringTop = "";
#endif
}

bool isXlinkEventName(void* xlink, u32 ch, u32 slot, u32 guest_str_addr) {
    const auto* name = botw::abi::call<const sead::SafeString*>(0x0370e458u, xlink, ch, slot);
    botw::GuestLocal<sead::SafeString> target;
    initGuestSafeString(*target, guest_str_addr);
    return name->isEqual(*target);
}

void initXlinkKey(sead::SafeString& key) {
#if BOTW_GUEST_LAYOUT
    std::memcpy(&key, botw::guest_to_host<const void>(0x101c7f20u), sizeof(sead::SafeString));
#else
    key.mStringTop = "";
#endif
}

} // namespace

bool DemoPlayerZoraRide::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fcf8u, 0x10490eb0u, 0x101c7f78u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101c7f68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101c7f48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c7f38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c7f28u>>(type);
}

void DemoPlayerZoraRide::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    mInitialized = 0u;
    void* const actor_mgr = botw::global_at<gptr<void>, 0x1047c244u>();
    if (!botw::global_at<gptr<void>, 0x1046d5b0u>()) {
        setFailed();
        mFlags.set(Flag_Changeable);
        return;
    }

    const u32 iter_ctx = botw::abi::call<u32>(0x0378f1dcu, actor_mgr);
    botw::GuestLocal<be<u32>> filter_val(13u);
    auto* actor = static_cast<ZoraActorView*>(
        botw::abi::call<void*>(0x0378f55cu, actor_mgr, iter_ctx, nullptr, filter_val.ptr()));

    while (actor != nullptr) {
        if (detail::vcallAt<u32>(actor, 0xe8, 0xc, ActorRtti::get()) != 0u) {
            botw::GuestLocal<sead::SafeString> target_name;
            initGuestSafeString(*target_name, 0x101c7f88u);
            if (actor->mName.isEqual(*target_name)) {
                botw::GuestLocal<std::array<be<u32>, 3>> proc_handle{};
                botw::abi::call<void>(0x0378dca0u, proc_handle.ptr());
                botw::abi::call<void>(0x0378dce8u, proc_handle.ptr(), actor, 0u);

                botw::GuestLocal<std::array<u8, 12>> link{};
                const s32 handle_idx = static_cast<s32>(static_cast<u32>((*proc_handle)[1]));
                if (handle_idx == -1) {
                    botw::abi::call<void>(0x031f9dc0u, link.ptr(), nullptr);
                } else {
                    const u32 handle_id = static_cast<u32>((*proc_handle)[0]);
                    void* const lock = botw::abi::call<void*>(0x0378d87cu, handle_id);
                    const u8 handle_flag = reinterpret_cast<const u8*>(proc_handle.ptr())[8];
                    void* resolved =
                        botw::abi::call<void*>(0x0378d8dcu, handle_id, static_cast<u32>(handle_idx),
                                               static_cast<u32>(handle_flag));
                    if (resolved != nullptr) {
                        if (detail::vcallAt<u32>(resolved, 0xe8, 0xc, ActorRtti::get()) == 0u)
                            resolved = nullptr;
                        botw::abi::call<void>(0x031f9dc0u, link.ptr(), resolved);
                    }
                    if (lock != nullptr)
                        botw::abi::call<void>(0x030bb69cu, lock);
                }

                botw::abi::call<void>(0x030e58b0u, link.ptr(), detail::ptrOf(mActor), 0u);
                botw::abi::call<void>(0x0378dce8u, mHandle, actor, 0u);
                detail::vcallAt<void>(mHandle, 0x14, 0x54, mHandle);
                botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
                botw::abi::call<void>(0x0378da14u, proc_handle.ptr());
                botw::abi::call<void>(0x0378f778u, actor_mgr);
                return;
            }
        }
        *filter_val = 13u;
        actor = static_cast<ZoraActorView*>(
            botw::abi::call<void*>(0x0378f55cu, actor_mgr, iter_ctx, actor, filter_val.ptr()));
    }

    botw::abi::call<void>(0x0378f778u, actor_mgr);
}

void DemoPlayerZoraRide::calc_() {
    if (botw::abi::call<u32>(0x0378af6cu, detail::ptrOf(mActor)) == 0u)
        return;

    const f32 fparam = botw::global_at<be<f32>, 0x101c7f94u>();
    if (mInitialized == 0u) {
        botw::GuestLocal<std::array<u8, 0x30>> mtx{};
        std::memcpy(mtx.ptr(), botw::global_ptr_at<const std::array<u8, 0x30>, 0x10549864u>(),
                    0x30);
        const auto* const pos_src = botw::global_ptr_at<const be<u32>, 0x101c7f98u>();
        std::memcpy(mtx.ptr()->data() + 0x0c, pos_src, 4);
        std::memcpy(mtx.ptr()->data() + 0x1c, pos_src, 4);
        std::memcpy(mtx.ptr()->data() + 0x2c, pos_src, 4);

        botw::abi::call<void>(0x03c6fe5cu, mtx.ptr(), mMatrix);
        mField84 = 0u;
        detail::writeField<u16>(this, 0x36, 0xffffu);
        detail::writeField<u16>(this, 0x34, 0xffffu);
        detail::writeField<u32>(this, 0x30, 0x101c7fb0u);
        botw::abi::call<void>(0x03798804u, detail::ptrOf(mActor), mHandle);
        auto* const actor = reinterpret_cast<ZoraActorView*>(detail::ptrOf(mActor));
        actor->mFlags8E0 = static_cast<u32>(actor->mFlags8E0) | 0x10000u;
        botw::abi::call<void>(0x02d4ad40u, actor, botw::global_ptr_at<const char, 0x101c7fb8u>(),
                              1u, fparam);
        mInitialized = 1u;
    }

    auto* const actor = reinterpret_cast<ZoraActorView*>(detail::ptrOf(mActor));
    actor->mFlags844 = static_cast<u32>(actor->mFlags844) & 0xfffffeffu;

    botw::GuestLocal<sead::SafeString> key;
    initXlinkKey(*key);
    void* const xlink0 = detail::ptrOf(actor->mXLink);
    const u8 has_evt0 =
        static_cast<u8>(botw::abi::call<u32>(0x03712d8cu, xlink0, 0u, 1u, key.ptr()) & 0xffu);
    if (has_evt0 == 1u) {
        if (isXlinkEventName(xlink0, 0u, 1u, 0x101c7fd8u)) {
            botw::abi::call<void>(0x02d4b63cu, detail::ptrOf(mActor), fparam);
        } else if (isXlinkEventName(xlink0, 0u, 1u, 0x101c7fe8u) ||
                   isXlinkEventName(xlink0, 0u, 1u, 0x101c7ff8u)) {
            auto* const cur_actor = reinterpret_cast<ZoraActorView*>(detail::ptrOf(mActor));
            const auto* const zora_str =
                botw::abi::call<const sead::SafeString*>(0x02d331b4u, cur_actor, 0u);
            const bool match = cur_actor->mSubName.isEqual(*zora_str);
            if (match && ((static_cast<u32>(cur_actor->mFlags83C) >> 3) & 1u) == 0u) {
                botw::abi::call<void>(0x02d4b4f8u, detail::ptrOf(mActor),
                                      botw::global_ptr_at<const char, 0x101c7fc4u>(), 0u, fparam);
            } else {
                botw::GuestLocal<be<u32>> yaw_a{};
                botw::GuestLocal<be<u32>> yaw_b{};
                botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), yaw_a.ptr());
                botw::abi::call<void>(0x02e65d74u, yaw_b.ptr());
                botw::GuestLocal<be<u32>> masked(
                    (static_cast<u32>(*yaw_a) - static_cast<u32>(*yaw_b)) &
                    static_cast<u32>(botw::global_at<be<u32>, 0x1031c9f4u>()));
                const u32 ang_s32 = botw::abi::call<u32>(0x037cd5acu, masked.ptr());
                const f32 ang_f32 = static_cast<f32>(static_cast<f64>(static_cast<s32>(ang_s32))) *
                                    static_cast<f32>(botw::global_at<be<f32>, 0x1058039cu>());
                botw::abi::call<void>(
                    0x03713060u,
                    detail::ptrOf(reinterpret_cast<ZoraActorView*>(detail::ptrOf(mActor))->mXLink),
                    6u, 0u, ang_f32);
                botw::abi::call<void>(0x02d4b4f8u, detail::ptrOf(mActor),
                                      botw::global_ptr_at<const char, 0x101c800cu>(), 0u, fparam);
            }
        } else if (isXlinkEventName(xlink0, 0u, 1u, 0x101c7fc4u) ||
                   isXlinkEventName(xlink0, 0u, 1u, 0x101c800cu)) {
            if (botw::abi::call<u32>(
                    0x0370e3bcu,
                    detail::ptrOf(reinterpret_cast<ZoraActorView*>(detail::ptrOf(mActor))->mXLink),
                    0u, 1u) != 0u) {
                botw::abi::call<void>(0x02d4b63cu, detail::ptrOf(mActor), fparam);
            }
        }
    }

    initXlinkKey(*key);
    void* const xlink1 =
        detail::ptrOf(reinterpret_cast<ZoraActorView*>(detail::ptrOf(mActor))->mXLink);
    const u8 has_evt1 =
        static_cast<u8>(botw::abi::call<u32>(0x03712d8cu, xlink1, 1u, 1u, key.ptr()) & 0xffu);
    if (has_evt1 == 1u && isXlinkEventName(xlink1, 1u, 1u, 0x101c7fa8u)) {
        if (botw::abi::call<u32>(
                0x0370e3bcu,
                detail::ptrOf(reinterpret_cast<ZoraActorView*>(detail::ptrOf(mActor))->mXLink), 1u,
                1u) != 0u) {
            botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);
        }
    }
}

void DemoPlayerZoraRide::leave_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x844);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x844, static_cast<u32>((val_1 & 0xfffffeffu)));
    botw::abi::tail_call<void>(0x0379884cu, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x02c5e938, &DemoPlayerZoraRide::enter_);
BOTW_EXPORT(0x02c5ec88, &DemoPlayerZoraRide::calc_);
BOTW_EXPORT(0x02c5f474, &DemoPlayerZoraRide::leave_);
BOTW_EXPORT(0x02c5f770, &DemoPlayerZoraRide::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
