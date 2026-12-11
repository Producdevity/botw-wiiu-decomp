// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCMamonoShopRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using MamonoNpcTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104868f4u, 0x104868f8u, 0x1012f4b4u>;

struct ActorSub7cView {
    BOTW_PAD(0x0, 0x4c);
    be<u32> flags4c;
};
BOTW_CHECK_OFFSET(ActorSub7cView, flags4c, 0x4c);

struct ActorSub3a0View {
    BOTW_PAD(0x0, 0x7c);
    gptr<ActorSub7cView> sub7c;
};
BOTW_CHECK_OFFSET(ActorSub3a0View, sub7c, 0x7c);

struct ActorSub404View {
    BOTW_PAD(0x0, 0x50);
    sead::SafeString actionName50;
};
BOTW_CHECK_OFFSET(ActorSub404View, actionName50, 0x50);

struct MamonoActorView {
    BOTW_PAD(0x0, 0x54);
    be<u8> state54;
    BOTW_PAD(0x55, 0x30f);
    be<u32> flags364;
    BOTW_PAD(0x368, 0x38);
    gptr<ActorSub3a0View> sub3a0;
    BOTW_PAD(0x3a4, 0x60);
    gptr<ActorSub404View> sub404;
    BOTW_PAD(0x408, 0x72c);
    be<u32> flagsB34;
};
BOTW_CHECK_OFFSET(MamonoActorView, state54, 0x54);
BOTW_CHECK_OFFSET(MamonoActorView, flags364, 0x364);
BOTW_CHECK_OFFSET(MamonoActorView, sub3a0, 0x3a0);
BOTW_CHECK_OFFSET(MamonoActorView, sub404, 0x404);
BOTW_CHECK_OFFSET(MamonoActorView, flagsB34, 0xb34);

struct SoundMgrSubView {
    BOTW_PAD(0x0, 0xe0c);
    be<u32> flagsE0c;
};
BOTW_CHECK_OFFSET(SoundMgrSubView, flagsE0c, 0xe0c);

struct SoundMgrView {
    BOTW_PAD(0x0, 0x858);
    gptr<SoundMgrSubView> sub858;
};
BOTW_CHECK_OFFSET(SoundMgrView, sub858, 0x858);

bool safeStringEquals(sead::SafeString* lhs, const char* rhs_str) {
    botw::GuestLocal<sead::SafeString> rhs(rhs_str);
    virtualCall<void>(lhs, 0x4u, 2);
    virtualCall<void>(lhs, 0x4u, 2);
    virtualCall<void>(rhs.ptr(), 0x4u, 2);
    const char* a = lhs->cstr();
    const char* b = rhs->cstr();
    if (a == b)
        return true;
    for (u32 i = 0; i <= 0x80000u; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return false;
        if (ca == 0u)
            return true;
    }
    return false;
}

} // namespace

void NPCMamonoShopRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027b8bccu, this, params);

    auto* actor = reinterpret_cast<MamonoActorView*>(rawPtr(mActor));
    if (auto* sub3a0 = rawPtr(actor->sub3a0)) {
        if (auto* sub7c = rawPtr(sub3a0->sub7c))
            sub7c->flags4c = static_cast<u32>(sub7c->flags4c) | 0x00020000u;
    }

    actor = reinterpret_cast<MamonoActorView*>(rawPtr(mActor));
    if (static_cast<u8>(actor->state54) == 1u)
        return;

    bool should_hide = false;
    if (auto* sub404 = rawPtr(actor->sub404);
        sub404 != nullptr &&
        safeStringEquals(&sub404->actionName50, rodataStr<0x1012f4f0u>("Action1"))) {
        should_hide = true;
    } else {
        should_hide = botw::abi::call<u32>(0x027a6068u, this) != 0u;
    }

    if (should_hide) {
        mIsShopHidden = 1u;
        auto* cur = reinterpret_cast<MamonoActorView*>(rawPtr(mActor));
        cur->flags364 = static_cast<u32>(cur->flags364) | 0x20u;
        botw::abi::call<void>(0x0339c020u, rawPtr(mActor), 0u);

        if (void* sub = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor))) {
            static constexpr u32 kIds[] = {3u, 4u, 13u, 0u, 1u, 14u};
            for (u32 id : kIds) {
                botw::GuestLocal<be<u32>> val(id);
                botw::abi::call<void>(0x0344ba94u, sub, val.ptr());
            }
        }

        void* actor2 = rawPtr(mActor);
        auto* name = botw::abi::call<sead::SafeString*>(0x02c19610u);
        virtualCall<void>(name, 0x4u, 2);
        if (void* body = botw::abi::call<void*>(0x037a7f44u, actor2, name->cstr(),
                                                rodataStr<0x1012f4f8u>("Body"))) {
            botw::abi::call<void>(0x03485f68u, body);
        }

        if (auto* npc = reinterpret_cast<MamonoActorView*>(
                dynamicCast<MamonoNpcTypeNode>(rawPtr(mActor), 0xe8u))) {
            npc->flagsB34 = static_cast<u32>(npc->flagsB34) | 0x20000000u;
        }
    } else {
        mIsShopHidden = 0u;
        botw::abi::call<void>(0x0339a080u, rawPtr(mActor));
        botw::GuestLocal<sead::SafeString> flag_name(rodataStr<0x1012f500u>("MamonoShop_Start"));
        botw::abi::call<void>(0x02e1cb18u, 1u, flag_name.ptr(), 0u);
    }
}

void NPCMamonoShopRoot::loadParams_() {
    botw::abi::call<void>(0x027bdaacu, this); // uking::ai::NPCRoot::loadParams_
    getMapUnitParam(&mMamonoShopPlacement_m, "MamonoShopPlacement");
}

bool NPCMamonoShopRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027b83f0u, this, heap);
}

void NPCMamonoShopRoot::leave_() { botw::abi::call<void>(0x027bd778u, this); }

void NPCMamonoShopRoot::onPreDelete() {
    if (auto* mgr = rawPtr(botw::global_at<gptr<SoundMgrView>, 0x1046f428u>())) {
        if (auto* sub = rawPtr(mgr->sub858))
            sub->flagsE0c = static_cast<u32>(sub->flagsE0c) | 0x80000000u;
    }
    botw::abi::call<void>(0x0339a0c4u, rawPtr(mActor));
    {
        botw::GuestLocal<sead::SafeString> flag(rodataStr<0x1012f578u>("MamonoShop_Start"));
        botw::abi::call<void>(0x02e1cb18u, 0u, flag.ptr(), 0u);
    }
    {
        botw::GuestLocal<sead::SafeString> flag(rodataStr<0x1012f564u>("MamonoShop_OpenStop"));
        botw::abi::call<void>(0x02e1cb18u, 0u, flag.ptr(), 0u);
    }
    {
        botw::GuestLocal<sead::SafeString> flag(rodataStr<0x1012f58cu>("MamonoShop_Forward"));
        botw::abi::call<void>(0x02e1cb18u, 0u, flag.ptr(), 0u);
    }
}

bool NPCMamonoShopRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce6cu, 0x1048ce68u, 0x1012f4a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b4f8u, 0x1048b4fcu, 0x1012f474u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012f464u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012f454u>>(type);
}

bool NPCMamonoShopRoot::hasPreDeleteCb() { return true; }

BOTW_EXPORT(0x027a6768, &NPCMamonoShopRoot::loadParams_);

BOTW_EXPORT(0x027a6010, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027b8364u>);
BOTW_EXPORT(0x027a6064, &NPCMamonoShopRoot::init_);
BOTW_EXPORT(0x027a6230, &NPCMamonoShopRoot::enter_);
BOTW_EXPORT(0x027a6764, &NPCMamonoShopRoot::leave_);
BOTW_EXPORT(0x027a67bc, &NPCMamonoShopRoot::onPreDelete);
BOTW_EXPORT(0x027a68f0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027a6938, &NPCMamonoShopRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x027a6a34, &NPCMamonoShopRoot::hasPreDeleteCb);

} // namespace uking::ai
