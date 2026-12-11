// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCDyeShopReception.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct DyeShopParamView {
    BOTW_PAD(0x00, 0xb0);
    gptr<void> mShopData{};
};
BOTW_CHECK_OFFSET(DyeShopParamView, mShopData, 0xb0);

struct DyeShopActorView {
    BOTW_PAD(0x00, 0x04);
    u8 mName[0x08]{};
    BOTW_PAD(0x0c, 0x390);
    gptr<DyeShopParamView> mAiParam{};
};
BOTW_CHECK_OFFSET(DyeShopActorView, mName, 0x04);
BOTW_CHECK_OFFSET(DyeShopActorView, mAiParam, 0x39c);

struct DyeShopNpcView {
    BOTW_PAD(0x00, 0xafc);
    u8 mShop[0x04]{};
};
BOTW_CHECK_OFFSET(DyeShopNpcView, mShop, 0xafc);

struct DyeShopSafeString {
    gptr<const char> mStringTop{};
    be<u32> mVptr{};
};
BOTW_CHECK_SIZE(DyeShopSafeString, 0x08);

} // namespace

void NPCDyeShopReception::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02e1aa0cu, 0u, 0u);
    botw::abi::call<void>(0x02e178e4u, -1, 0u);
    if (botw::abi::call<u32>(0x03075f0cu) != 0) {
        return;
    }
    auto* npc = dynamicCastActor<DyeShopNpcView, 0x104868f4u, 0x104868f8u, 0x100829dcu>(
        detail::ptrOf(mActor));
    if (!npc) {
        return;
    }
    mIsStarted = false;
    auto* actor = reinterpret_cast<DyeShopActorView*>(detail::ptrOf(mActor));
    botw::GuestLocal<DyeShopSafeString> tableName;
    tableName->mStringTop = reinterpret_cast<const char*>(detail::globalPtr(0x100829ecu));
    tableName->mVptr = 0x10263910u;
    if (botw::abi::call<u32>(0x02e4ae9cu, npc->mShop,
                             detail::ptrOf(detail::ptrOf(actor->mAiParam)->mShopData), actor->mName,
                             tableName.ptr(), 0u) != 0) {
        mIsStarted = true;
    }
    mState = 0;
    botw::abi::call<void>(0x03075ee8u, npc->mShop);
}

bool NPCDyeShopReception::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489cd8u, 0x10489cdcu, 0x100829acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008299cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008298cu>>(type);
}

BOTW_EXPORT(0x0231132c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02311380, &NPCDyeShopReception::enter_);
BOTW_EXPORT(0x023118b4, &NPCDyeShopReception::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
