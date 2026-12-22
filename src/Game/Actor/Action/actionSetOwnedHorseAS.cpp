// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetOwnedHorseAS.h"

#include "Game/Actor/Action/actionCommon.h"
#include "botw/globals.h"

namespace uking::action {

namespace {

template <typename T> inline T* rawPtr(T* ptr) noexcept { return ptr; }
#if BOTW_GUEST_LAYOUT
template <typename T> inline T* rawPtr(const botw::gptr<T>& ptr) noexcept {
    return static_cast<T*>(ptr);
}
#endif

struct BaseProcLinkView {
    gptr<void> mProc{};
    be<s32> mId{};
    u8 mFlag{};
    BOTW_PAD(0x09, 3);
};
BOTW_CHECK_SIZE(BaseProcLinkView, 0x0c);

struct HorseMgrView {
    BOTW_PAD(0x00, 0x10);
    BaseProcLinkView mOwnedHorseLink{};
};
BOTW_CHECK_OFFSET(HorseMgrView, mOwnedHorseLink, 0x10);

struct ActorLinkLocal {
    u8 mByte0{};
    BOTW_PAD(0x01, 3);
    gptr<void> mActor{};
    u8 mByte8{};
    BOTW_PAD(0x09, 3);
};
BOTW_CHECK_SIZE(ActorLinkLocal, 0x0c);

} // namespace

bool SetOwnedHorseAS::oneShot_() {
    auto* horse_mgr = rawPtr(botw::global_at<gptr<HorseMgrView>, 0x1046d780u>());
    if (!horse_mgr)
        return false;

    botw::GuestLocal<ActorLinkLocal> horse_link;
    horse_link->mByte0 = 0u;
    horse_link->mActor = nullptr;
    horse_link->mByte8 = 0u;

    if (static_cast<s32>(horse_mgr->mOwnedHorseLink.mId) == -1) {
        botw::abi::call<s32>(0x031f9dc0u, horse_link.ptr(), nullptr);
        botw::abi::call<void>(0x031f9d70u, horse_link.ptr(), 2u);
        return false;
    }

    s32 acquired = 0;
    void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(horse_mgr->mOwnedHorseLink.mProc));
    void* proc = botw::abi::call<void*>(0x0378d8dcu, rawPtr(horse_mgr->mOwnedHorseLink.mProc),
                                        static_cast<s32>(horse_mgr->mOwnedHorseLink.mId),
                                        static_cast<u32>(horse_mgr->mOwnedHorseLink.mFlag));
    if (proc != nullptr) {
        if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
            detail::writeGlobal<u32>(0x10485cd8u, 1u);
            detail::writeGlobal<u32>(0x10485cdcu, 0x1009bf04u);
        }
        if (detail::vcallAt<s32>(proc, 0xe8, 0x0c, botw::global_ptr_at<u8, 0x10485cdcu>()) == 0)
            proc = nullptr;
        acquired = botw::abi::call<s32>(0x031f9dc0u, horse_link.ptr(), proc);
    }
    if (lock != nullptr)
        botw::abi::call<void>(0x030bb69cu, lock);

    if (acquired == 0) {
        botw::abi::call<void>(0x031f9d70u, horse_link.ptr(), 2u);
        return false;
    }

    botw::GuestLocal<be<u32>> msg_type(0x0380001bu);
    mASName_d.callAssureTermination();
    const char* as_name = mASName_d.cstr();
    void* receiver = botw::abi::call<void*>(0x030e0414u, horse_link.ptr());
    botw::abi::call<void>(0x030e9a28u, this, receiver, msg_type.ptr(), as_name);
    botw::abi::call<void>(0x031f9d70u, horse_link.ptr(), 2u);
    return true;
}

void SetOwnedHorseAS::loadParams_() { getDynamicParam(&mASName_d, "ASName"); }

bool SetOwnedHorseAS::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a534u, 0x1048a538u, 0x1009bef4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009bee4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009bed4u>>(type);
}

BOTW_EXPORT(0x023a8104, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a8158, &SetOwnedHorseAS::oneShot_);
BOTW_EXPORT(0x023a8350, &SetOwnedHorseAS::loadParams_);
BOTW_EXPORT(0x023a8754, &SetOwnedHorseAS::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
