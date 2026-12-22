// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossLswordPreWarp.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct BaseProcHandleStorage {
    u8 mValid{};
    u8 mPad01[3]{};
    be<u32> mProc{};
    u8 mFlags{};
    u8 mPad09[3]{};
};
BOTW_CHECK_SIZE(BaseProcHandleStorage, 0x0c);

} // namespace

void SiteBossLswordPreWarp::loadParams_() {
    botw::abi::call<void>(0x022da958u, this); // uking::action::LastBossPreNormalWarp::loadParams_
    getStaticParam(&mSleepPartsName_s, "SleepPartsName");
}

bool SiteBossLswordPreWarp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a72cu, 0x1048a730u, 0x100a23e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104898fcu, 0x10489900u, 0x100a23d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a23c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a23b8u>>(type);
}

bool SiteBossLswordPreWarp::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022da314u, this, heap);
}
void SiteBossLswordPreWarp::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x022da31cu, this, params);
}
void SiteBossLswordPreWarp::calc_() {
    botw::abi::call<void>(0x022da4c0u, this);
    void* actor = detail::ptrOf(mActor);
    if (botw::abi::call<s32>(0x02953498u, actor, 0x3b, 0, 0, 0) == 0)
        return;

    actor = detail::ptrOf(mActor);
    if (detail::readGlobal<u32>(0x104867bcu) == 0u) {
        detail::writeGlobal<u32>(0x104867bcu, 1u);
        detail::writeGlobal<u32>(0x104867b8u, 0x100a2428u);
    }
    if (actor == nullptr)
        return;
    if (detail::vcallAt<s32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104867b8u)) == 0)
        return;

    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    const char* parts_name = detail::ptrOf(mSleepPartsName_s.mStringTop);
    if (static_cast<u8>(parts_name[0]) == nul)
        return;

    void* link =
        botw::abi::call<void*>(0x031271f0u, detail::fieldPtr(actor, 0xbf0), &mSleepPartsName_s);
    if (botw::abi::call<s32>(0x0378da88u, link) == 0)
        return;

    botw::GuestLocal<BaseProcHandleStorage> handle;
    handle->mValid = 0u;
    handle->mProc = 0u;
    handle->mFlags = 0u;

    const void* link_info = botw::abi::call<const void*>(
        0x031271f0u, detail::fieldPtr(actor, 0xbf0), &mSleepPartsName_s);
    const s32 proc_idx = detail::readField<s32>(link_info, 4);
    if (proc_idx == -1) {
        botw::abi::call<void>(0x031f9dc0u, handle.ptr(), nullptr);
    } else {
        void* proc_mgr = botw::abi::call<void*>(0x0378d87cu, detail::readPtr(link_info, 0));
        void* target = botw::abi::call<void*>(0x0378d8dcu, detail::readPtr(link_info, 0), proc_idx,
                                              detail::readField<u8>(link_info, 8));
        if (target != nullptr) {
            if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                detail::writeGlobal<u32>(0x10485cd8u, 1u);
                detail::writeGlobal<u32>(0x10485cdcu, 0x100a23f8u);
            }
            if (detail::vcallAt<s32>(target, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0)
                target = nullptr;
            botw::abi::call<void>(0x031f9dc0u, handle.ptr(), target);
        }
        if (proc_mgr != nullptr)
            botw::abi::call<void>(0x030bb69cu, proc_mgr);
    }

    if (botw::abi::call<s32>(0x030e0facu, handle.ptr()) != 0)
        botw::abi::call<void>(0x030e0bd0u, handle.ptr(), 0);
    botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
}
void SiteBossLswordPreWarp::leave_() { botw::abi::tail_call<void>(0x022da954u, this); }

BOTW_EXPORT(0x023ca7c0, &SiteBossLswordPreWarp::init_);
BOTW_EXPORT(0x023ca7c4, &SiteBossLswordPreWarp::enter_);
BOTW_EXPORT(0x023ca7c8, &SiteBossLswordPreWarp::calc_);
BOTW_EXPORT(0x023ca9a8, &SiteBossLswordPreWarp::leave_);
BOTW_EXPORT(0x023ca9ac, &SiteBossLswordPreWarp::loadParams_);

BOTW_EXPORT(0x023ca76c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022da2c0u>);
BOTW_EXPORT(0x023caccc, &SiteBossLswordPreWarp::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
