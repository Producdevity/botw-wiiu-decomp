// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGolemPartRoot.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

using PartTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104864c8u, 0x104864ccu, 0x10102b10u>;

struct ParamEntryView {
    BOTW_PAD(0x0, 0x40);
    sead::SafeString name;
};
BOTW_CHECK_OFFSET(ParamEntryView, name, 0x40);

struct ParamListView {
    BOTW_PAD(0x0, 0x240);
    be<u32> count;
    gptr<gptr<ParamEntryView>> entries;
};
BOTW_CHECK_OFFSET(ParamListView, count, 0x240);
BOTW_CHECK_OFFSET(ParamListView, entries, 0x244);

struct ActorSub39cView {
    BOTW_PAD(0x0, 0x78);
    gptr<ParamListView> list78;
};
BOTW_CHECK_OFFSET(ActorSub39cView, list78, 0x78);

struct GolemPartActorView {
    BOTW_PAD(0x0, 0x1f8);
    be<u32> mtx1f8;
    BOTW_PAD(0x1fc, 0x1a0);
    gptr<ActorSub39cView> sub39c;
    BOTW_PAD(0x3a0, 0x114);
    be<u32> sub4b4;
    BOTW_PAD(0x4b8, 0x344);
    be<u32> sub7fc;
};
BOTW_CHECK_OFFSET(GolemPartActorView, mtx1f8, 0x1f8);
BOTW_CHECK_OFFSET(GolemPartActorView, sub39c, 0x39c);
BOTW_CHECK_OFFSET(GolemPartActorView, sub4b4, 0x4b4);
BOTW_CHECK_OFFSET(GolemPartActorView, sub7fc, 0x7fc);

struct GlobalCtxView {
    BOTW_PAD(0x0, 0x10);
    gptr<void> field10;
};
BOTW_CHECK_OFFSET(GlobalCtxView, field10, 0x10);

struct SpawnParamPack {
    be<u32> header0{};
    u8 body[0xc4]{};
    be<u32> tailC8{};
};
BOTW_CHECK_SIZE(SpawnParamPack, 0xcc);

} // namespace

GolemPartRoot* GolemPartRoot::construct(GolemPartRoot* self, const InitArg* arg) {
    if (!self) {
        self = botw::abi::call<GolemPartRoot*>(kOperatorNew, 0x80u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02874a64u, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x10102bbcu);
    detail::writeField<u32>(self, 0x58, 0u);
    detail::writeField<u32>(self, 0x5c, 0x10263a00u);
    detail::writeField<u32>(self, 0x60, 0x10263910u);
    detail::writeField<u32>(self, 0x64, 0x10263a00u);
    detail::writeField<u32>(self, 0x68, 0x10263910u);
    detail::writeField<u32>(self, 0x6c, 0u);
    detail::writeField<u32>(self, 0x70, 0u);
    botw::abi::call<void>(0x0378dca0u, &self->mSub74);
    return self;
}

bool GolemPartRoot::init_(sead::Heap* heap) {
    if (botw::abi::call<u32>(0x02874c60u, this, heap) == 0u)
        return false;

    auto* actor = reinterpret_cast<GolemPartActorView*>(rawPtr(mActor));
    auto* list = rawPtr(rawPtr(actor->sub39c)->list78);
    auto* slot = rawPtr(list->entries);
    if (static_cast<u32>(list->count) > 70u)
        slot += 70;
    auto* entry = rawPtr(*slot);
    const sead::SafeString* name =
        (entry != nullptr) ? &entry->name : botw::global_ptr_at<sead::SafeString, 0x10549fecu>();
    if (name->cstr()[0] == '\0')
        return true;

    botw::GuestLocal<SpawnParamPack> pack{};
    pack.ptr()->header0 = 0u;
    pack.ptr()->tailC8 = 0x10102af0u;
    botw::abi::call<void>(0x031f9818u, pack.ptr()->body);

    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10102b24u>("Mtx"));
        botw::abi::call<void>(0x031f9870u, pack.ptr()->body,
                              &reinterpret_cast<GolemPartActorView*>(rawPtr(mActor))->mtx1f8,
                              key.ptr(), 48u, 7u);
    }
    {
        botw::GuestLocal<be<f32>> val(10.0f);
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10102b28u>("Radius"));
        botw::abi::call<void>(0x031f9870u, pack.ptr()->body, val.ptr(), key.ptr(), 4u, 2u);
    }
    {
        botw::GuestLocal<be<u8>> flag(1u);
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10102b34u>("FlagA"));
        botw::abi::call<void>(0x031f9870u, pack.ptr()->body, flag.ptr(), key.ptr(), 1u, 3u);
    }
    botw::abi::call<void>(0x037b55a4u, pack.ptr(), static_cast<f32>(*rawPtr(mChemFieldScale_s)));
    {
        botw::GuestLocal<be<u8>> flag(0u);
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10102b44u>("FlagB"));
        botw::abi::call<void>(0x031f9870u, pack.ptr()->body, flag.ptr(), key.ptr(), 1u, 3u);
    }

    virtualCall<void>(name, 0x4u, 2);
    auto* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c2b8u>());
    auto* ctx =
        reinterpret_cast<GlobalCtxView*>(rawPtr(botw::global_at<gptr<void>, 0x10463f6cu>()));
    void* spawned = botw::abi::call<void*>(0x037b5cb8u, mgr, name->cstr(), rawPtr(ctx->field10),
                                           pack.ptr(), 1u, 0u);
    if (spawned == nullptr)
        return botw::abi::call<u32>(0x0294ba8cu) != 0u;

    if (auto* golem_part =
            reinterpret_cast<GolemPartActorView*>(dynamicCast<PartTypeNode>(spawned, 0xe8u))) {
        if (auto* self_part = reinterpret_cast<GolemPartActorView*>(
                dynamicCast<PartTypeNode>(rawPtr(mActor), 0xe8u))) {
            if (botw::abi::call<u32>(0x0378da88u, &self_part->sub4b4) != 0u) {
                botw::abi::call<void>(0x02005108u, golem_part, &self_part->sub4b4);
                botw::abi::call<void>(0x02005050u, golem_part, &self_part->sub4b4);
            }
        }
        botw::abi::call<void>(0x0378dce8u, &golem_part->sub7fc, rawPtr(mActor), 0u);
    }
    botw::abi::call<void>(0x0378dce8u, &mSub74, spawned, 0u);
    return true;
}

void GolemPartRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02874c88u, this, params);
    void* list = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x448u));
    bool any_burn = false;
    bool any_thaw = false;

    if (list != nullptr) {
        const s32 count = static_cast<s32>(fieldAt<be<s32>>(list, 0x48u)) +
                          static_cast<s32>(fieldAt<be<s32>>(list, 0x60u));
        for (s32 i = 0; i < count; ++i) {
            void* part = botw::abi::call<void*>(0x032a12a0u, list, i);
            if (part == nullptr)
                continue;
            const u8 state = fieldAt<u8>(part, 0x88u);
            if (static_cast<bool>(*rawPtr(mGolemPartInitialBurn_a))) {
                if (state != 2u)
                    botw::abi::call<void>(0x031979fcu, part, 0u, 2u, 0u, 1u, 0u);
                any_burn = true;
                if ((static_cast<u32>(
                         fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(part, 0x14u)), 0x19cu)) &
                     0x8000u) == 0u) {
                    continue;
                }
            } else {
                if (state == 2u)
                    botw::abi::call<void>(0x031968e4u, part);
                if ((static_cast<u32>(
                         fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(part, 0x14u)), 0x19cu)) &
                     0x8000u) == 0u) {
                    continue;
                }
            }
            u8& flags = fieldAt<u8>(part, 0x87u);
            if (static_cast<bool>(*rawPtr(mGolemPartInitialIceMagic_a))) {
                flags &= static_cast<u8>(~2u);
                any_thaw = true;
            } else {
                flags |= 2u;
            }
        }
    }

    if (any_burn || any_thaw) {
        if (mActiveAS_s.cstr()[0] != '\0') {
            mActiveAS_s.callAssureTermination();
            botw::abi::call<void>(0x037b8798u, this, mActiveAS_s.cstr(), 0u, 0u, 0u);
        }
        botw::abi::call<void>(0x0383ec68u, rawPtr(mActor), 26u, 1u, 0u);
    } else {
        if (mNormalAS_s.cstr()[0] != '\0') {
            mNormalAS_s.callAssureTermination();
            botw::abi::call<void>(0x037b8798u, this, mNormalAS_s.cstr(), 0u, 0u, 0u);
        }
        botw::abi::call<void>(0x0383ec68u, rawPtr(mActor), 26u, 0u, 0u);
    }
}

void GolemPartRoot::loadParams_() {
    botw::abi::call<void>(0x028750e4u, this); // base::loadParams_
    getStaticParam(&mChemFieldScale_s, "ChemFieldScale");
    getStaticParam(&mNormalAS_s, "NormalAS");
    getStaticParam(&mActiveAS_s, "ActiveAS");
    getAITreeVariable(&mGolemPartInitialIceMagic_a, "GolemPartInitialIceMagic");
    getAITreeVariable(&mGolemPartInitialBurn_a, "GolemPartInitialBurn");
}

void GolemPartRoot::leave_() { botw::abi::call<void>(0x02875090u, this); }

bool GolemPartRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c280u, 0x1048c284u, 0x10102ae0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c278u, 0x1048c27cu, 0x10102ac0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10102ab0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10102aa0u>>(type);
}

BOTW_EXPORT(0x0265d0dc, &GolemPartRoot::construct);
BOTW_EXPORT(0x0265d33c, &GolemPartRoot::init_);
BOTW_EXPORT(0x0265d608, &GolemPartRoot::enter_);
BOTW_EXPORT(0x0265d7e8, &GolemPartRoot::loadParams_);

BOTW_EXPORT(0x0265d7e4, &GolemPartRoot::leave_);
BOTW_EXPORT(0x0265dc48, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0265dc90, &GolemPartRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
