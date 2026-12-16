// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerStainWait.h"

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

BOTW_EXPORT(0x02cdb8a4, &PlayerStainWait::leave_);
BOTW_EXPORT(0x02cdbd0c, &PlayerStainWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
