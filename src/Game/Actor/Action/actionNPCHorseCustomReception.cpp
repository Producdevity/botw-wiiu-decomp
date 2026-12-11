// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCHorseCustomReception.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct HorseCustomParamView {
    BOTW_PAD(0x00, 0xb0);
    gptr<void> mShopData{};
};
BOTW_CHECK_OFFSET(HorseCustomParamView, mShopData, 0xb0);

struct HorseCustomActorView {
    BOTW_PAD(0x00, 0x04);
    u8 mName[0x08]{};
    BOTW_PAD(0x0c, 0x390);
    gptr<HorseCustomParamView> mAiParam{};
};
BOTW_CHECK_OFFSET(HorseCustomActorView, mName, 0x04);
BOTW_CHECK_OFFSET(HorseCustomActorView, mAiParam, 0x39c);

struct HorseCustomNpcView {
    BOTW_PAD(0x00, 0xafc);
    u8 mShop[0x04]{};
};
BOTW_CHECK_OFFSET(HorseCustomNpcView, mShop, 0xafc);

struct HorseCustomSafeString {
    gptr<const char> mStringTop{};
    be<u32> mVptr{};
};
BOTW_CHECK_SIZE(HorseCustomSafeString, 0x08);

} // namespace

void NPCHorseCustomReception::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02e1aa0cu, 0u, 0u);
    if (botw::abi::call<u32>(0x03076c80u) != 0) {
        botw::abi::call<void>(0x03075c08u);
        return;
    }
    mState = 0;
    if (static_cast<s32>(*detail::ptrOf(mCustomItemType_d)) == 0) {
        auto* npc = dynamicCastActor<HorseCustomNpcView, 0x104868f4u, 0x104868f8u, 0x10083638u>(
            detail::ptrOf(mActor));
        if (!npc) {
            return;
        }
        auto* actor = reinterpret_cast<HorseCustomActorView*>(detail::ptrOf(mActor));
        botw::GuestLocal<HorseCustomSafeString> normalStr;
        normalStr->mStringTop = reinterpret_cast<const char*>(detail::globalPtr(0x10083658u));
        normalStr->mVptr = 0x10263910u;
        const u32 ok = botw::abi::call<u32>(
            0x02e4ae9cu, npc->mShop, detail::ptrOf(detail::ptrOf(actor->mAiParam)->mShopData),
            actor->mName, normalStr.ptr(), 0u);
        mIsStarted = static_cast<u8>(ok);
        if (ok != 0) {
            botw::abi::call<void>(0x03076c1cu, npc->mShop);
        }
    } else {
        mIsStarted = 1;
        const s32 type = *detail::ptrOf(mCustomItemType_d);
        if (type == 1) {
            botw::abi::call<void>(0x03076c40u);
        } else if (type == 2) {
            botw::abi::call<void>(0x03076c60u);
        }
    }
}

bool NPCHorseCustomReception::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489d08u, 0x10489d0cu, 0x10083608u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100835f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100835e8u>>(type);
}

bool NPCHorseCustomReception::init_(sead::Heap* heap) { return true; }

void NPCHorseCustomReception::loadParams_() {
    getDynamicParam(&mCustomItemType_d, "CustomItemType");
}

BOTW_EXPORT(0x02316394, &NPCHorseCustomReception::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02315a24, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02315a78, &NPCHorseCustomReception::init_);
BOTW_EXPORT(0x02315a80, &NPCHorseCustomReception::loadParams_);
BOTW_EXPORT(0x02315be8, &NPCHorseCustomReception::enter_);

} // namespace uking::action
