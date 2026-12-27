// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsElectricWeakPointWait.h"

#include <array>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct WeakPointSearchDelegate {
    be<u32> mVtable{};
    gptr<void> mObj{};
    be<u16> mDelta{};
    be<s16> mIndex{};
    be<u32> mFunc{};
};
BOTW_CHECK_SIZE(WeakPointSearchDelegate, 0x10);

struct WeakPointActorRef {
    be<u8> mFlag0{};
    BOTW_PAD(0x01, 0x03);
    gptr<void> mPtr4{};
    be<u8> mFlag8{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(WeakPointActorRef, 0x0c);

void searchAndLinkBoss(void* link, void* mgr, void* actor, u32 filter_name_addr) {
    botw::GuestLocal<be<u32>> found_proc(0u);
    botw::GuestLocal<detail::LocalStorage<0x40u>> query{};
    botw::abi::call<void>(0x033927c8u, query.ptr(), detail::globalPtr(filter_name_addr), actor,
                          found_proc.ptr(), detail::globalPtr(0x10549dd0u));

    botw::GuestLocal<WeakPointSearchDelegate> cb{};
    cb->mVtable = 0x10092d20u;
    cb->mObj = query.ptr();
    cb->mDelta = 0u;
    cb->mIndex = -1;
    cb->mFunc = 0x03392aa4u;

    botw::GuestLocal<be<u32>> search_kind(8u);
    botw::abi::call<void>(0x0378fb68u, mgr, detail::globalPtr(0x104bcc44u), cb.ptr(),
                          search_kind.ptr());

    if (const u32 found = static_cast<u32>(*found_proc); found != 0u)
        botw::abi::call<void>(0x0378dce8u, link, found, 0u);
}

} // namespace

bool RemainsElectricWeakPointWait::init_(sead::Heap* heap) {
    (void)heap;
    const char* name_ptr = botw::abi::call<const char*>(0x0379a190u, detail::ptrOf(mActor));
    if (name_ptr == nullptr)
        return true;

    const botw::GuestLocal<sead::SafeString> actor_name(name_ptr);
    const auto* suffixes = detail::globalPtr<const sead::SafeString>(0x104bcae8u);
    if (suffixes == nullptr)
        return true;

    for (u32 i = 0; i < 4u; ++i) {
        if (actor_name->endsWith(suffixes[i])) {
            mPartIdx = static_cast<s32>(i);
            return true;
        }
    }
    return true;
}

void RemainsElectricWeakPointWait::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = detail::ptrOf(mActor);
    void* sub_obj = detail::vcallAt<void*>(actor, 0xe8, 0x3fc);
    if (sub_obj != nullptr) {
        if (detail::readGlobal<u32>(0x10486254u) == 0u) {
            detail::writeGlobal<u32>(0x10486254u, 1u);
            detail::writeGlobal<u32>(0x10486510u, 0x10092cb8u);
        }
        if (detail::vcallAt<u32>(sub_obj, 0x1c, 0x0c, detail::globalPtr(0x10486510u)) != 0u) {
            detail::vcallAt<void>(sub_obj, 0x1c, 0x5c, 0u, mListener);
        }
    }

    void* mgr = detail::readGlobalPtr(0x1047c244u);
    if (mgr != nullptr && botw::abi::call<u32>(0x0378da88u, mBossLink) == 0u)
        searchAndLinkBoss(mBossLink, mgr, detail::ptrOf(mActor), 0x10092d64u);

    const s32 part_idx = static_cast<s32>(mPartIdx);
    if (part_idx >= 0) {
        if (void* game_data = detail::readGlobalPtr(0x1046d5b0u)) {
            void* prefix = detail::globalPtr(0x104bcabcu);
            detail::vcallAt<void>(prefix, 0x04, 0x1c);
            const u32 prefix_str = detail::readField<u32>(prefix, 0x0);

            const auto* suffixes = detail::globalPtr<const sead::SafeString>(0x104bcae8u);
            const u32 u_idx = static_cast<u32>(part_idx);
            const void* suffix = (u_idx < 4u) ? (suffixes + u_idx) : suffixes;
            detail::vcallAt<void>(suffix, 0x04, 0x1c);
            const u32 suffix_str = detail::readField<u32>(suffix, 0x0);

            botw::GuestLocal<sead::FixedSafeString<32>> flag_name(
                sead::FixedSafeString<32>::NoInitTag{});
            botw::abi::call<void>(0x02377134u, flag_name.ptr(), detail::globalPtr(0x10092d5cu),
                                  prefix_str, suffix_str);

            botw::GuestLocal<be<u32>> flag_val(0u);
            botw::abi::call<void>(
                0x0320fadcu, detail::readPtr(detail::readPtr(game_data, 0x710), 0), flag_val.ptr(),
                flag_name.ptr(), static_cast<u32>(detail::readField<u8>(game_data, 0x714)), 1u);

            const u32 out_val = static_cast<u32>(*flag_val);
            if (void* dst = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x2bc))
                detail::writeField<u32>(dst, 0x0, out_val);
        }
    }

    botw::abi::call<void>(0x02c1b560u, detail::ptrOf(mActor), 1u);
}

void RemainsElectricWeakPointWait::calc_() {
    if (botw::abi::call<u32>(0x0378da88u, mBossLink) == 0u) {
        void* mgr = detail::readGlobalPtr(0x1047c244u);
        if (mgr != nullptr && botw::abi::call<u32>(0x0378da88u, mBossLink) == 0u)
            searchAndLinkBoss(mBossLink, mgr, detail::ptrOf(mActor), 0x10092d88u);
    }

    botw::abi::call<void>(0x02376788u, this);

    void* sub_obj = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x3fc);
    if (sub_obj == nullptr)
        return;
    if (detail::vcallAt<s32>(sub_obj, 0x1c, 0x24) <= 0)
        return;

    const s32* count_ptr = detail::vcallAt<const s32*>(detail::ptrOf(mActor), 0xe8, 0x2bc);
    if (static_cast<s32>(detail::readField<s32>(count_ptr, 0x0)) > 0) {
        botw::abi::call<void>(0x0359baa8u, detail::ptrOf(mActor), detail::globalPtr(0x10092da8u),
                              0u);
        return;
    }

    botw::abi::call<void>(0x0359baa8u, detail::ptrOf(mActor), detail::globalPtr(0x10092d98u), 0u);
    botw::abi::call<void>(0x0383e968u, detail::ptrOf(mActor), detail::globalPtr(0x10092d8cu), 2u,
                          0u);

    if (botw::abi::call<u32>(0x0378da88u, mBossLink) == 0u)
        return;

    botw::GuestLocal<WeakPointActorRef> ref{};
    const s32 link_id = detail::readField<s32>(mBossLink, 0x4);
    if (link_id == -1) {
        botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
    } else {
        void* pool = detail::readPtr(mBossLink, 0x0);
        void* lock = botw::abi::call<void*>(0x0378d87cu, pool);
        const u8 flag = detail::readField<u8>(mBossLink, 0x8);
        void* proc = botw::abi::call<void*>(0x0378d8dcu, pool, link_id, static_cast<u32>(flag));
        if (proc != nullptr) {
            if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                detail::writeGlobal<u32>(0x10485cd8u, 1u);
                detail::writeGlobal<u32>(0x10485cdcu, 0x10092c50u);
            }
            if (detail::vcallAt<u32>(proc, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u)
                proc = nullptr;
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), proc);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    }

    botw::GuestLocal<be<u32>> msg_id(0x08000088u);
    void* dst = botw::abi::call<void*>(0x030e0414u, ref.ptr());
    botw::abi::call<void>(0x037d6ab8u, mTransceiver, dst, msg_id.ptr(), 0u, 1u);
    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
}

bool RemainsElectricWeakPointWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a238u, 0x1048a23cu, 0x10092c88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10092b70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10092b60u>>(type);
}

BOTW_EXPORT(0x023763c0, &RemainsElectricWeakPointWait::init_);
BOTW_EXPORT(0x02376540, &RemainsElectricWeakPointWait::enter_);
BOTW_EXPORT(0x023769d4, &RemainsElectricWeakPointWait::calc_);
BOTW_EXPORT(0x0237774c, &RemainsElectricWeakPointWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
