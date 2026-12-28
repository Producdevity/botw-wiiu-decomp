// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCSaleReception.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct SaleReceptionParamView {
    BOTW_PAD(0x00, 0xb0);
    gptr<void> mShopData{};
};
BOTW_CHECK_OFFSET(SaleReceptionParamView, mShopData, 0xb0);

struct SaleReceptionActorView {
    BOTW_PAD(0x00, 0x04);
    u8 mName[0x08]{};
    BOTW_PAD(0x0c, 0x390);
    gptr<SaleReceptionParamView> mAiParam{};
};
BOTW_CHECK_OFFSET(SaleReceptionActorView, mName, 0x04);
BOTW_CHECK_OFFSET(SaleReceptionActorView, mAiParam, 0x39c);

struct SaleReceptionNpcView {
    BOTW_PAD(0x00, 0xafc);
    u8 mShop[0x04]{};
};
BOTW_CHECK_OFFSET(SaleReceptionNpcView, mShop, 0xafc);

} // namespace

void NPCSaleReception::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02e1aa0cu, 0u, 0u);
    if (botw::abi::call<u32>(0x03075d04u) != 0) {
        botw::abi::call<void>(0x03075c08u);
        return;
    }
    auto* npc = dynamicCastActor<SaleReceptionNpcView, 0x104868f4u, 0x104868f8u, 0x10085a50u>(
        detail::ptrOf(mActor));
    if (!npc) {
        return;
    }
    auto* shopInfo = botw::abi::call<void*>(0x02e1aa2cu, 0u);
    if (shopInfo) {
        mIsSold = false;
        auto* actor = reinterpret_cast<SaleReceptionActorView*>(detail::ptrOf(mActor));
        if (botw::abi::call<u32>(0x02e4ae9cu, npc->mShop,
                                 detail::ptrOf(detail::ptrOf(actor->mAiParam)->mShopData),
                                 actor->mName, &mTableName_d, 0u) != 0) {
            mIsSold = true;
        }
    } else {
        mIsSold = true;
    }
    mState = 0;
    botw::abi::call<void>(0x03075c84u, npc->mShop, shopInfo);
}

void NPCSaleReception::loadParams_() { getDynamicParam(&mTableName_d, "TableName"); }

bool NPCSaleReception::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489df0u, 0x10489df4u, 0x10085a20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10085a10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10085a00u>>(type);
}

BOTW_EXPORT(0x02320524, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02320578, &NPCSaleReception::enter_);
BOTW_EXPORT(0x023208bc, &NPCSaleReception::loadParams_);
BOTW_EXPORT(0x02320ea8, &NPCSaleReception::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
