// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerStainWait.h"
#include "Game/Actor/actorHelpers.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct StainActorLink {
    gptr<void> mPool{};
    be<s32> mId{};
    be<u8> mFlag8{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(StainActorLink, 0x0c);

struct StainActorRef {
    be<u8> mFlag0{};
    BOTW_PAD(0x01, 0x03);
    gptr<void> mPtr4{};
    be<u8> mFlag8{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(StainActorRef, 0x0c);

} // namespace

void PlayerStainWait::leave_() {
    detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0x2ac, mSub44, 0u, 1u);

    botw::GuestLocal<StainActorRef> ref{};
    const u8* base = detail::vcallAt<const u8*>(detail::ptrOf(mActor), 0xe8, 0x31c) + 8;
    for (u32 i = 0; i < 3u; ++i) {
        const auto* link = reinterpret_cast<const StainActorLink*>(base + i * 12u);
        if (static_cast<s32>(link->mId) != -1) {
            void* lock = botw::abi::call<void*>(0x0378d87cu, detail::ptrOf(link->mPool));
            void* obj =
                botw::abi::call<void*>(0x0378d8dcu, detail::ptrOf(link->mPool),
                                       static_cast<s32>(link->mId), static_cast<u8>(link->mFlag8));
            if (obj != nullptr) {
                if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                    detail::writeGlobal<u32>(0x10485cd8u, 1u);
                    detail::writeGlobal<u32>(0x10485cdcu, 0x101d93e8u);
                }
                if (detail::vcallAt<u32>(obj, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u)
                    obj = nullptr;
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), obj);
            }
            if (lock != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock);
        } else {
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
        }

        botw::GuestLocal<be<u32>> msg(0x080000bau);
        const void* target_id = botw::abi::call<const void*>(0x030e0414u, ref.ptr());
        botw::abi::call<void>(0x037d6ab8u, mSub18, target_id, msg.ptr(), 0u, 1u);
    }

    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
}

bool PlayerStainWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490040u, 0x104910dcu, 0x101d9408u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d93f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d93d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d93c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d93b8u>>(type);
}

void PlayerStainWait::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr u32 kPlayerActionEnter = 0x02c64378u;
    constexpr u32 kGetCurrentASName = 0x0370e458u;
    constexpr u32 kPlayAS = 0x02d4ad40u;
    constexpr u32 kDemoWait = 0x101d941cu;
    constexpr u32 kCopyMtx = 0x03c6fe5cu;
    constexpr s32 kPlayerFlags = 0x8dc;
    constexpr u32 kPlayerFlag_Demo = 1;
    botw::abi::call<void>(kPlayerActionEnter, this, params);
    auto* player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, kPlayerFlags,
                            detail::readField<u32>(player, kPlayerFlags) | kPlayerFlag_Demo);
    const auto* as_list = detail::ptrOf(actor::actorView(mActor)->mASList);
    botw::GuestLocal<sead::SafeString> demo_wait(sead::SafeString::fromGuestAddr(kDemoWait));
    const auto* as_name =
        botw::abi::call<const sead::SafeString*>(kGetCurrentASName, as_list, 0, 0);
    if (!as_name->isEqual(*demo_wait))
        botw::abi::call<void>(kPlayAS, detail::ptrOf(mActor), demo_wait->cstr(), 1, -1.0f);
    botw::abi::call<void>(kCopyMtx, actor::actorView(mActor)->mMtx, mSub44);
    mState = -1;
}

BOTW_EXPORT(0x02cdb8a4, &PlayerStainWait::leave_);
BOTW_EXPORT(0x02cdbd0c, &PlayerStainWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cdb508, &PlayerStainWait::enter_);

} // namespace uking::action
