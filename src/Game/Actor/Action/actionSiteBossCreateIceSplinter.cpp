// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossCreateIceSplinter.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct SplinterProcLink {
    gptr<void> mgr{};
    be<s32> id{};
    u8 flag{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(SplinterProcLink, 0x0c);

struct SplinterActorAccess {
    u8 mAcquired{};
    BOTW_PAD(0x01, 0x03);
    gptr<void> mProc{};
    u8 mAccessed{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(SplinterActorAccess, 0x0c);

bool tryIgniteSplinter(void* splinter_mgr, u32 idx, be<u32>& created_flags) {
    const u32 bit = 1u << (idx & 0x3fu);
    if ((static_cast<u32>(created_flags) & bit) != 0u)
        return false;

    const u32 link_off = 0x12cu + (idx < 20u ? idx * 0x0cu : 0u);
    const auto* link = detail::fieldPtr<SplinterProcLink>(splinter_mgr, static_cast<s32>(link_off));
    if (link == nullptr)
        return false;

    botw::GuestLocal<SplinterActorAccess> access;
    access->mAcquired = 0;
    access->mProc = nullptr;
    access->mAccessed = 0;

    if (static_cast<s32>(link->id) == -1) {
        botw::abi::call<void>(0x031f9dc0u, access.ptr(), nullptr);
    } else {
        void* mgr = detail::ptrOf(link->mgr);
        void* lock = botw::abi::call<void*>(0x0378d87cu, mgr);
        void* proc = botw::abi::call<void*>(0x0378d8dcu, mgr, static_cast<s32>(link->id),
                                            static_cast<u32>(link->flag));
        if (proc != nullptr) {
            if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                detail::writeGlobal<u32>(0x10485cdcu, 0x100a0ed8u);
                detail::writeGlobal<u32>(0x10485cd8u, 1u);
            }
            void* checked =
                detail::vcallAt<u32>(proc, 0xe8, 0x0c, botw::global_ptr_at<u8, 0x10485cdcu>()) != 0u
                    ? proc
                    : nullptr;
            botw::abi::call<void>(0x031f9dc0u, access.ptr(), checked);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    }

    const bool exists = botw::abi::call<u32>(0x030e0facu, access.ptr()) != 0u;
    if (!exists) {
        botw::abi::call<void>(0x02a207e4u, splinter_mgr, idx);
        created_flags = static_cast<u32>(created_flags) | bit;
        botw::abi::call<void>(0x031f9d70u, access.ptr(), 2u);
        return true;
    }

    botw::abi::call<void>(0x031f9d70u, access.ptr(), 2u);
    return false;
}

void finishIfBaseDone(SiteBossCreateIceSplinter* self) {
    if (botw::abi::call<u32>(0x03794838u, self, 0u, 0u) != 0u)
        self->setFinished();
}

} // namespace

void SiteBossCreateIceSplinter::loadParams_() {
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mIgnitionNum_d, "IgnitionNum");
}

bool SiteBossCreateIceSplinter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a6e4u, 0x1048a6e8u, 0x100a0ec8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a0eb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a0ea8u>>(type);
}

void SiteBossCreateIceSplinter::enter_(ksys::act::ai::InlineParamPack* params) {
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c, params);
    u32 val_1 = detail::readField<u32>(this, 0x10);
    botw::abi::call<void>(0x037946f0u, this, val_1, 1u, 0u, 0u, -1.0f);
    detail::writeField<u8>(this, 0x1c, static_cast<u8>(0u));
    detail::writeField<u32>(this, 0x2c, static_cast<u32>(0u));
}

void SiteBossCreateIceSplinter::calc_() {
    void* actor = detail::ptrOf(mActor);
    if (botw::abi::call<u32>(0x02953498u, actor, 0x45u, 0u, 0u, 0u) != 0u) {
        actor = detail::ptrOf(mActor);
        mStarted = 1;
    } else {
        if (mStarted == 0u) {
            finishIfBaseDone(this);
            return;
        }
        actor = detail::ptrOf(mActor);
    }

    if (detail::readGlobal<u32>(0x10487aa4u) == 0u) {
        detail::writeGlobal<u32>(0x10487aa4u, 1u);
        detail::writeGlobal<u32>(0x10487aa0u, 0x100a0f18u);
    }
    if (actor == nullptr ||
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, botw::global_ptr_at<u8, 0x10487aa0u>()) == 0u ||
        actor == nullptr) {
        finishIfBaseDone(this);
        return;
    }

    void* splinter_mgr = detail::fieldPtr(actor, 0xf04);
    if (splinter_mgr == nullptr) {
        finishIfBaseDone(this);
        return;
    }

    const s32 mode = static_cast<s32>(*detail::ptrOf(mIgnitionNum_d));
    if (mode == 1) {
        if ((static_cast<u32>(mCreatedFlags) & 1u) != 0u)
            return;
        if (tryIgniteSplinter(splinter_mgr, 0u, mCreatedFlags))
            return;
    } else if (mode == 3) {
        for (u32 idx = 1u; idx < 4u; ++idx) {
            if (tryIgniteSplinter(splinter_mgr, idx, mCreatedFlags))
                return;
        }
    } else if (mode == 5) {
        for (u32 idx = 4u; idx < 9u; ++idx) {
            if (tryIgniteSplinter(splinter_mgr, idx, mCreatedFlags))
                return;
        }
    }

    finishIfBaseDone(this);
}

BOTW_EXPORT(0x023c1b64, &SiteBossCreateIceSplinter::enter_);
BOTW_EXPORT(0x023c1bcc, &SiteBossCreateIceSplinter::calc_);
BOTW_EXPORT(0x023c1a68, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023c20f4, &SiteBossCreateIceSplinter::loadParams_);
BOTW_EXPORT(0x023c2708, &SiteBossCreateIceSplinter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
