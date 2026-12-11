// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseSwimToTargetActor.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct SwimMatrix34f {
    be<f32> m[3][4]{};
};
BOTW_CHECK_SIZE(SwimMatrix34f, 0x30);

struct SwimLinkView {
    gptr<void> mMgr{};
    be<s32> mId{};
    be<u8> mByte08{};
    u8 pad09[3]{};
};
BOTW_CHECK_OFFSET(SwimLinkView, mId, 0x04);
BOTW_CHECK_OFFSET(SwimLinkView, mByte08, 0x08);

struct SwimProcLock {
    be<u8> flag00{};
    u8 pad01[3]{};
    be<u32> field04{};
    be<u8> flag08{};
    u8 pad09[3]{};
};
BOTW_CHECK_SIZE(SwimProcLock, 0x0c);

} // namespace

bool HorseSwimToTargetActor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104895a8u, 0x104895acu, 0x1006fa64u>,
        sead::RuntimeTypeInfo::TypeNode<0x104895a0u, 0x104895a4u, 0x1006fa54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006fa44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006fa34u>>(type);
}

bool HorseSwimToTargetActor::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x032d17f4u, this, heap);
}

void HorseSwimToTargetActor::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x032d17fcu, this, params);
    auto* ctrl = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    if (ctrl == nullptr) {
        detail::setFailed(this);
        return;
    }

    botw::GuestLocal<SwimProcLock> lock;
    lock->field04 = 0u;
    lock->flag00 = 0;
    lock->flag08 = 0;

    auto* link = reinterpret_cast<SwimLinkView*>(detail::ptrOf(mTargetActor_d));
    void* locked_proc = nullptr;
    if (static_cast<s32>(link->mId) != -1) {
        auto* mtx_lock = botw::abi::call<void*>(0x0378d87cu, detail::ptrOf(link->mMgr));
        auto* proc = botw::abi::call<void*>(0x0378d8dcu, detail::ptrOf(link->mMgr),
                                            static_cast<s32>(link->mId),
                                            static_cast<u32>(static_cast<u8>(link->mByte08)));
        if (proc != nullptr) {
            auto* rtti_guard = detail::globalPtr<be<u32>>(0x10485cd8u);
            auto* rtti_slot = detail::globalPtr<be<u32>>(0x10485cdcu);
            if (static_cast<u32>(*rtti_guard) == 0u) {
                *rtti_guard = 1u;
                *rtti_slot = 0x1006fa74u;
            }
            if (detail::vcallAt<u32>(proc, 0xe8, 0x0c, rtti_slot) == 0u) {
                proc = nullptr;
            }
            locked_proc = botw::abi::call<void*>(0x031f9dc0u, lock.ptr(), proc);
        }
        if (mtx_lock != nullptr) {
            botw::abi::call<void>(0x030bb69cu, mtx_lock);
        }
    } else {
        botw::abi::call<void>(0x031f9dc0u, lock.ptr(), nullptr);
        detail::setFailed(this);
        botw::abi::call<void>(0x031f9d70u, lock.ptr(), 2);
        return;
    }

    if (locked_proc == nullptr) {
        detail::setFailed(this);
        botw::abi::call<void>(0x031f9d70u, lock.ptr(), 2);
        return;
    }

    auto* target_mtx = botw::abi::call<SwimMatrix34f*>(0x030e3a9cu, lock.ptr());
    botw::GuestLocal<sead::Vector3f> pos;
    pos->x = target_mtx->m[0][3];
    pos->y = target_mtx->m[1][3];
    pos->z = target_mtx->m[2][3];
    botw::abi::call<void>(0x034676b4u, ctrl, pos.ptr());
    botw::abi::call<void>(0x031f9d70u, lock.ptr(), 2);
}

void HorseSwimToTargetActor::calc_() { botw::abi::tail_call<void>(0x032d1abcu, this); }
void HorseSwimToTargetActor::leave_() { botw::abi::tail_call<void>(0x032d2480u, this); }

void HorseSwimToTargetActor::loadParams_() {
    botw::abi::call<void>(0x032d2510u, this);
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x0229e0d0, &HorseSwimToTargetActor::loadParams_);
BOTW_EXPORT(0x0229df08, &HorseSwimToTargetActor::init_);
BOTW_EXPORT(0x0229df0c, &HorseSwimToTargetActor::enter_);
BOTW_EXPORT(0x0229e0c8, &HorseSwimToTargetActor::calc_);
BOTW_EXPORT(0x0229e0cc, &HorseSwimToTargetActor::leave_);
BOTW_EXPORT(0x0229deb4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x032d17a0u>);
BOTW_EXPORT(0x0229e504, &HorseSwimToTargetActor::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0229de48,
            &constructActionWithPad<HorseSwimToTargetActor, 0x1006fa98u, 0x032d173cu, 0x0u>);

} // namespace uking::action
