// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEatAndHeal.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct EatTargetLinkView {
    gptr<void> mLink{};
    be<s32> mId{};
    be<u8> mFlag{};
    BOTW_PAD(0x09, 3);
};
BOTW_CHECK_OFFSET(EatTargetLinkView, mLink, 0x00);
BOTW_CHECK_OFFSET(EatTargetLinkView, mId, 0x04);
BOTW_CHECK_OFFSET(EatTargetLinkView, mFlag, 0x08);

struct EatHandleView {
    be<u8> mFlag0{};
    BOTW_PAD(0x01, 3);
    be<u32> mVal4{};
    be<u8> mFlag8{};
    BOTW_PAD(0x09, 3);
};
BOTW_CHECK_SIZE(EatHandleView, 0x0c);

} // namespace

void EatAndHeal::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x020c2b5cu, this, params);
    auto* link = reinterpret_cast<EatTargetLinkView*>(detail::ptrOf(mTargetLink));
    botw::GuestLocal<EatHandleView> handle;
    handle->mVal4 = 0;
    handle->mFlag0 = 0;
    handle->mFlag8 = 0;
    if (static_cast<s32>(link->mId) == -1) {
        botw::abi::call<void>(0x031f9dc0u, handle.ptr(), nullptr);
        botw::abi::call<void>(0x030ea2e0u, this);
    } else {
        auto* lock = botw::abi::call<void*>(0x0378d87cu, detail::ptrOf(link->mLink));
        auto* proc =
            botw::abi::call<void*>(0x0378d8dcu, detail::ptrOf(link->mLink),
                                   static_cast<u32>(link->mId), static_cast<u8>(link->mFlag));
        u32 ok = 0;
        if (proc) {
            void* actor = dynamicCastActor<void, 0x10485cd8u, 0x10485cdcu, 0x10037238u>(
                reinterpret_cast<ksys::act::Actor*>(proc));
            ok = botw::abi::call<u32>(0x031f9dc0u, handle.ptr(), actor);
        }
        if (lock) {
            botw::abi::call<void>(0x030bb69cu, lock);
        }
        if (ok == 0) {
            botw::abi::call<void>(0x030ea2e0u, this);
        }
    }
    if (botw::abi::call<u32>(0x0339488cu, link, 0xf535e420u) == 0) {
        botw::abi::call<void>(0x030ea2e0u, this);
    }
    botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
}

bool EatAndHeal::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488108u, 0x1048810cu, 0x10037228u>,
        sead::RuntimeTypeInfo::TypeNode<0x104873dcu, 0x104873e0u, 0x10037218u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10037208u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100371f8u>>(type);
}

bool EatAndHeal::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x020c2b54u, this, heap);
}
void EatAndHeal::calc_() { botw::abi::tail_call<void>(0x020c2c84u, this); }
void EatAndHeal::leave_() { botw::abi::tail_call<void>(0x020c30d0u, this); }
void EatAndHeal::loadParams_() { botw::abi::tail_call<void>(0x020c30d4u, this); }

BOTW_EXPORT(0x0217c5c8, &EatAndHeal::init_);
BOTW_EXPORT(0x0217c5cc, &EatAndHeal::enter_);
BOTW_EXPORT(0x0217c720, &EatAndHeal::calc_);
BOTW_EXPORT(0x0217c724, &EatAndHeal::leave_);
BOTW_EXPORT(0x0217c728, &EatAndHeal::loadParams_);
BOTW_EXPORT(0x0217c574, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020c2b00u>);
BOTW_EXPORT(0x0217cd10, &EatAndHeal::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0217c510, &constructActionWithPad<EatAndHeal, 0x100372a0u, 0x020c2a28u, 0x18u>);

} // namespace uking::action
