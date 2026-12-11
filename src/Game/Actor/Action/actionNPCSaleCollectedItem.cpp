// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCSaleCollectedItem.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct SaleShopParamView {
    BOTW_PAD(0x00, 0xb0);
    gptr<void> mShopData{};
};
BOTW_CHECK_OFFSET(SaleShopParamView, mShopData, 0xb0);

struct SaleActorView {
    BOTW_PAD(0x00, 0x04);
    u8 mName[0x08]{};
    BOTW_PAD(0x0c, 0x390);
    gptr<SaleShopParamView> mAiParam{};
};
BOTW_CHECK_OFFSET(SaleActorView, mName, 0x04);
BOTW_CHECK_OFFSET(SaleActorView, mAiParam, 0x39c);

struct SaleNpcView {
    BOTW_PAD(0x00, 0xafc);
    u8 mShop[0x04]{};
};
BOTW_CHECK_OFFSET(SaleNpcView, mShop, 0xafc);

} // namespace

void NPCSaleCollectedItem::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02e1aa0cu, 0u, 0u);
    if (botw::abi::call<u32>(0x03075dacu) != 0) {
        botw::abi::call<void>(0x03075c08u);
        return;
    }
    mIsSold = false;
    mState = 0;
    auto* npc =
        dynamicCastActor<SaleNpcView, 0x104868f4u, 0x104868f8u, 0x10085750u>(detail::ptrOf(mActor));
    if (!npc) {
        return;
    }
    auto* actor = reinterpret_cast<SaleActorView*>(detail::ptrOf(mActor));
    if (botw::abi::call<u32>(0x02e4ae9cu, npc->mShop,
                             detail::ptrOf(detail::ptrOf(actor->mAiParam)->mShopData), actor->mName,
                             &mTableName_d, 1u) != 0) {
        mIsSold = true;
    }
    botw::abi::call<void>(0x03075d68u, npc->mShop);
}

void NPCSaleCollectedItem::loadParams_() { getDynamicParam(&mTableName_d, "TableName"); }

bool NPCSaleCollectedItem::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489de0u, 0x10489de4u, 0x10085720u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10085710u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10085700u>>(type);
}

BOTW_EXPORT(0x0231ef9c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0231eff8, &NPCSaleCollectedItem::enter_);
BOTW_EXPORT(0x0231f318, &NPCSaleCollectedItem::loadParams_);
BOTW_EXPORT(0x0231f900, &NPCSaleCollectedItem::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
