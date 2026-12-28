#include "Game/Actor/AI/aiLynelRoot.h"
#include "Game/Actor/actorHelpers.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

void disableAttackSensor(actor::ActorView* actor, u32 name) {
    botw::GuestLocal<sead::SafeString> sensor_name(sead::SafeString::fromGuestAddr(name));
    botw::abi::call<void>(0x0339bd38u, actor, sensor_name.ptr());
}

} // namespace

namespace {

void initEmptySafeString(void* base, s32 offset) {
    detail::writeGuestPtr(base, offset, 0x10263a00u);
    detail::writeGuestPtr(base, offset + 4, 0x10263910u);
}

void copyMatrix34f(void* dst, u32 src_guest_addr) {
    for (u32 i = 0; i < 12u; ++i) {
        detail::writeField<u32>(dst, static_cast<s32>(i * 4u),
                                detail::readGlobal<u32>(src_guest_addr + i * 4u));
    }
}

using SpawnedActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104864c8u, 0x104864ccu, 0x10124158u>;

struct LynelAiCtrlView {
    BOTW_PAD(0x0, 0xd4);
    u8 varsD4[4];
};
BOTW_CHECK_OFFSET(LynelAiCtrlView, varsD4, 0xd4);

struct LynelActorView {
    BOTW_PAD(0x0, 0x364);
    be<u32> flags364;
    BOTW_PAD(0x368, 0x28);
    gptr<LynelAiCtrlView> aiCtrl390;
    BOTW_PAD(0x394, 0x468);
    u8 link7fc[0x10];
};
BOTW_CHECK_OFFSET(LynelActorView, flags364, 0x364);
BOTW_CHECK_OFFSET(LynelActorView, aiCtrl390, 0x390);
BOTW_CHECK_OFFSET(LynelActorView, link7fc, 0x7fc);

struct SpawnCtxView {
    BOTW_PAD(0x0, 0x10);
    gptr<void> param10;
};
BOTW_CHECK_OFFSET(SpawnCtxView, param10, 0x10);

struct LynelSpawnPack {
    be<u32> header{};
    u8 inner[0xc4]{};
    gptr<const char> tailStr{};
};
BOTW_CHECK_OFFSET(LynelSpawnPack, inner, 0x4);
BOTW_CHECK_OFFSET(LynelSpawnPack, tailStr, 0xc8);

struct LocalActorHandle {
    u8 flag0{0};
    u8 pad1[3]{};
    be<u32> ptr4{0};
    u8 flag8{0};
    u8 pad9[3]{};
};
BOTW_CHECK_SIZE(LocalActorHandle, 0x0c);
BOTW_CHECK_OFFSET(LocalActorHandle, ptr4, 0x04);
BOTW_CHECK_OFFSET(LocalActorHandle, flag8, 0x08);

using SlotActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101240b0u>;

void releaseEquippedSlot(void* equip, sead::SafeString* slot_name) {
    auto* entry = botw::abi::call<be<u32>*>(0x031271f0u, equip, slot_name);
    if (botw::abi::call<u32>(0x0378da88u, entry) != 0u) {
        botw::GuestLocal<LocalActorHandle> handle;
        handle->flag0 = 0u;
        handle->ptr4 = 0u;
        handle->flag8 = 0u;
        if (static_cast<s32>(entry[1]) == -1) {
            botw::abi::call<void>(0x031f9dc0u, handle.ptr(), 0u);
        } else {
            const u32 slot_id = static_cast<u32>(entry[0]);
            const u32 slot_idx = static_cast<u32>(entry[1]);
            const u8 slot_flag = *reinterpret_cast<const u8*>(entry + 2);
            void* obj_a = botw::abi::call<void*>(0x0378d87cu, slot_id);
            void* obj_b = botw::abi::call<void*>(0x0378d8dcu, slot_id, slot_idx, slot_flag);
            if (obj_b != nullptr) {
                void* cast_b = dynamicCast<SlotActorTypeNode>(obj_b, 0xe8u);
                botw::abi::call<void>(0x031f9dc0u, handle.ptr(), cast_b);
            }
            if (obj_a != nullptr) {
                botw::abi::call<void>(0x030bb69cu, obj_a);
            }
        }
        botw::abi::call<void>(0x030e0984u, handle.ptr(), 0u);
        botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
    }
    botw::abi::call<void>(0x03126cb0u, equip, slot_name);
}

struct LynelSubView {
    BOTW_PAD(0x0, 0x100);
    be<u32> state100;
};
BOTW_CHECK_OFFSET(LynelSubView, state100, 0x100);

} // namespace

LynelRoot* LynelRoot::construct(LynelRoot* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<LynelRoot*>(detail::allocObject(0x2f4u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025e6eb4u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101242d4u);

    detail::writeField<u32>(self, 0x130, 0u);
    detail::writeField<u32>(self, 0x134, 0u);
    initEmptySafeString(self, 0x138);
    initEmptySafeString(self, 0x140);
    initEmptySafeString(self, 0x148);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x150), 3u, 8u, 0x02752d74u);
    initEmptySafeString(self, 0x168);

    for (s32 off = 0x170; off < 0x180; off += 4)
        detail::writeField<u32>(self, off, 0u);

    detail::writeGuestPtr(self, 0x180, 0x101adad0u);
    for (s32 off = 0x184; off < 0x1a8; off += 4)
        detail::writeField<u32>(self, off, 0u);

    detail::writeGuestPtr(self, 0x1a8, 0x101240e8u);
    detail::writeField<u8>(self, 0x1ac, 0u);
    const u32 val_17c = detail::readGlobal<u32>(0x1012417cu);
    const u32 val_180 = detail::readGlobal<u32>(0x10124180u);
    detail::writeField<u32>(self, 0x1b0, val_17c);
    detail::writeField<u32>(self, 0x1b4, val_180);

    botw::abi::call<void>(0x03124ee4u, detail::addOffset(self, 0x1b8));
    detail::writeGuestPtr(self, 0x1c4, 0x101adb04u);
    botw::abi::call<void>(0x039886b4u, detail::addOffset(self, 0x1c8));
    initEmptySafeString(self, 0x1e8);
    detail::writeField<u32>(self, 0x1f0, val_17c);
    detail::writeField<u32>(self, 0x1f4, 0u);
    copyMatrix34f(detail::addOffset(self, 0x1f8), 0x10549864u);
    copyMatrix34f(detail::addOffset(self, 0x228), 0x10549864u);

    detail::writeField<u32>(self, 0x258, val_17c);
    detail::writeField<u32>(self, 0x25c, detail::readGlobal<u32>(0x10124184u));
    detail::writeField<u32>(self, 0x260, val_17c);
    botw::abi::call<void>(0x0312496cu, detail::addOffset(self, 0x264));
    detail::writeField<u32>(self, 0x2d8, detail::readGlobal<u32>(0x10124188u));

    for (s32 off = 0x2dc; off < 0x2ec; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeGuestPtr(self, 0x2ec, 0x1012443cu);
    return self;
}

void LynelRoot::destroy(LynelRoot* self, u32 flags) {
    if (!self)
        return;
    detail::setVtable(self, 0xc, 0x101242d4u);
    void* equip = virtualCall<void*>(rawPtr(self->mActor), 0xe8u, 100);
    const u8 empty_ch = detail::readGlobal<u8>(0x10263a00u);
    if (equip != nullptr) {
        if (static_cast<u8>(self->mActorName148.cstr()[0]) != empty_ch) {
            for (u32 i = 0; i < 3u; ++i)
                releaseEquippedSlot(equip, &self->mSlotNames150[i]);
        }
        if (static_cast<u8>(self->mExtraActor138.cstr()[0]) != empty_ch) {
            releaseEquippedSlot(equip, &self->mExtraSlot140);
        }
    }
    if (void* sub2dc = detail::addOffset(self, 0x2dc)) {
        void* cb = detail::readPtr(self, 0x2e4);
        detail::setVtable(self, 0x2ec, 0x101240c0u);
        if (cb != nullptr) {
            detail::vcallAt<void>(cb, 0x1c, 0x64, sub2dc);
        }
    }
    if (void* sub1a8 = detail::addOffset(self, 0x1a8)) {
        if (detail::addOffset(sub1a8, 0xbc) != nullptr) {
            botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x27c), 2u);
        }
        botw::abi::call<void>(0x02b3c35cu, detail::addOffset(self, 0x1b8), 2u);
    }
    botw::abi::call<void>(0x02b3b824u, detail::addOffset(self, 0x180), 2u);
    if (detail::addOffset(self, 0x130) != nullptr) {
        botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0x150), 3u, 8u, 0x02752d60u, 0u,
                              0u);
    }
    botw::abi::call<void>(0x025e7324u, self, 0u);
    if ((flags & 1u) != 0u)
        detail::freeObject(self);
}

bool LynelRoot::init_(sead::Heap* heap) {
    if (botw::abi::call<u32>(0x025e7548u, this, heap) == 0u)
        return false;

    void* equip = virtualCall<void*>(rawPtr(mActor), 0xe8u, 100);
    if (equip == nullptr)
        return false;

    if (mActorName148.cstr()[0] != '\0') {
        for (u32 i = 0; i < 3u; ++i) {
            if (botw::abi::call<u32>(0x03126af4u, equip, &mSlotNames150[i], heap) == 0u)
                return false;
        }

        botw::GuestLocal<LynelSpawnPack> pack;
        pack->header = 0u;
        pack->tailStr = rodataStr<0x10124128u>("");
        botw::abi::call<void>(0x031f9818u, pack->inner);
        botw::abi::call<void>(0x037b55fcu, pack.ptr(), rawPtr(mActor));

        for (u32 i = 0; i < 3u; ++i) {
            virtualCall<void>(&mActorName148, 0x4u, 2);
            void* spawn_mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c2b8u>());
            auto* spawn_ctx =
                reinterpret_cast<SpawnCtxView*>(rawPtr(botw::global_at<gptr<void>, 0x10463f6cu>()));
            void* spawned = botw::abi::call<void*>(0x037b5cb8u, spawn_mgr, mActorName148.cstr(),
                                                   rawPtr(spawn_ctx->param10), pack.ptr(), 1u, 0u);
            if (spawned == nullptr) {
                if (botw::abi::call<u32>(0x0294ba8cu) == 0u)
                    return false;
                continue;
            }

            if (auto* cast_spawned = reinterpret_cast<LynelActorView*>(
                    dynamicCast<SpawnedActorTypeNode>(spawned, 0xe8u))) {
                botw::abi::call<void>(0x0378dce8u, cast_spawned->link7fc, rawPtr(mActor), 0u);
                botw::abi::call<void>(0x02005044u, cast_spawned, rawPtr(mActor));
                botw::abi::call<void>(0x020050fcu, cast_spawned, rawPtr(mActor));

                botw::GuestLocal<sead::SafeString> key_reuse(
                    rodataStr<0x1012419cu>("IsReuseActor"));
                if (auto* flag = botw::abi::call<be<u8>*>(0x030ec10cu,
                                                          rawPtr(cast_spawned->aiCtrl390)->varsD4,
                                                          key_reuse.ptr(), 4u, 1u)) {
                    *flag = 1u;
                }
            }
            botw::abi::call<void>(0x03126e5cu, equip, &mSlotNames150[i], spawned);
        }
    }

    if (mExtraActor138.cstr()[0] != '\0') {
        if (botw::abi::call<u32>(0x03126af4u, equip, &mExtraSlot140, heap) == 0u)
            return false;

        botw::GuestLocal<LynelSpawnPack> pack;
        pack->header = 0u;
        pack->tailStr = rodataStr<0x10124128u>("");
        botw::abi::call<void>(0x031f9818u, pack->inner);
        botw::abi::call<void>(0x037b55fcu, pack.ptr(), rawPtr(mActor));

        virtualCall<void>(&mExtraActor138, 0x4u, 2);
        void* spawn_mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c2b8u>());
        auto* spawn_ctx =
            reinterpret_cast<SpawnCtxView*>(rawPtr(botw::global_at<gptr<void>, 0x10463f6cu>()));
        void* spawned = botw::abi::call<void*>(0x037b5cb8u, spawn_mgr, mExtraActor138.cstr(),
                                               rawPtr(spawn_ctx->param10), pack.ptr(), 1u, 0u);
        if (spawned == nullptr) {
            if (botw::abi::call<u32>(0x0294ba8cu) == 0u)
                return false;
        } else {
            if (auto* cast_spawned = reinterpret_cast<LynelActorView*>(
                    dynamicCast<SpawnedActorTypeNode>(spawned, 0xe8u))) {
                botw::abi::call<void>(0x0378dce8u, cast_spawned->link7fc, rawPtr(mActor), 0u);
                botw::abi::call<void>(0x02005044u, cast_spawned, rawPtr(mActor));
                botw::abi::call<void>(0x020050fcu, cast_spawned, rawPtr(mActor));

                botw::GuestLocal<sead::SafeString> key_reuse(
                    rodataStr<0x1012419cu>("IsReuseActor"));
                if (auto* flag = botw::abi::call<be<u8>*>(0x030ec10cu,
                                                          rawPtr(cast_spawned->aiCtrl390)->varsD4,
                                                          key_reuse.ptr(), 4u, 1u)) {
                    *flag = 1u;
                }
                botw::GuestLocal<sead::SafeString> key_scale(rodataStr<0x10124190u>("ScaleTime"));
                if (auto* scale = botw::abi::call<be<f32>*>(0x030ec10cu,
                                                            rawPtr(cast_spawned->aiCtrl390)->varsD4,
                                                            key_scale.ptr(), 2u, 1u)) {
                    *scale = 10.0f;
                }
            }
            botw::abi::call<void>(0x03126e5cu, equip, &mExtraSlot140, spawned);
        }
    }

    botw::abi::call<void>(0x02b3a8fcu, &mSub1a8, heap, rawPtr(mActor), &mParam168);
    mFloat1b4 = static_cast<f32>(*rawPtr(mParam134));
    *rawPtr(mOutPtr178) = &mSub1a8;
    *rawPtr(mOutPtr17c) = &mSub180;
    return true;
}

void LynelRoot::calc_() {
    botw::abi::call<void>(0x025e75c4u, this);
    botw::abi::call<void>(0x02752544u, this);
    botw::abi::call<void>(0x027526b0u, this);
    botw::abi::call<void>(0x02752380u, this);
    botw::abi::call<void>(0x02b3aa04u, &mSub1a8, rawPtr(mActor));

    const u32 active =
        botw::abi::call<u32>(0x02950f58u, rawPtr(mActor), static_cast<u32>(*rawPtr(mField130)));
    if (active != 0u) {
        if (static_cast<u32>(mFlag2e4) == 0u) {
            botw::abi::call<void>(0x0294f720u, rawPtr(mActor), 0u, &mSub2dc);
        }
    } else if (static_cast<u32>(mFlag2e4) != 0u) {
        botw::abi::call<void>(0x0294f828u, rawPtr(mActor), &mSub2dc);
    }

    bool can_ride = false;
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x101241e0u>("Ridden"));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) == 0u) {
            auto* actor = reinterpret_cast<LynelActorView*>(rawPtr(mActor));
            if (((static_cast<u32>(actor->flags364) >> 26) & 1u) == 0u)
                can_ride = true;
        }
    }

    if (can_ride) {
        auto* sub = virtualCall<LynelSubView*>(rawPtr(mActor), 0xe8u, 130);
        if (sub != nullptr && (static_cast<u32>(sub->state100) & 0xffu) == 1u) {
            *rawPtr(mFlagPtr170) = static_cast<u32>(*rawPtr(mFlagPtr170)) | 1u;
            aiChangeChildRaw(this, rodataStr<0x101241e0u>("Ridden"), nullptr);
            return;
        }
    }

    botw::abi::call<void>(0x025e7950u, this);
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x101241e0u>("Ridden"));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) != 1u) {
            *rawPtr(mFlagPtr170) = static_cast<u32>(*rawPtr(mFlagPtr170)) & ~1u;
        }
    }

    void* child = virtualCall<void*>(this, 0x0cu, 25);
    if (virtualCall<u32>(child, 0x0cu, 4) == 0u && virtualCall<u32>(child, 0x0cu, 3) == 0u) {
        virtualCall<void>(child, 0x0cu, 5);
    }
}

bool LynelRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cb5cu, 0x1048cb60u, 0x10124118u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x101240a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10124090u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10124080u>>(type);
}

void LynelRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr u32 kIsRidden = 0x02000000u;
    constexpr s32 kRideInfo = 0x390;
    constexpr s32 kRideState = 0xac;
    constexpr u32 kRideStateNone = 5;
    auto* actor = actor::actorView(mActor);
    botw::abi::call<void>(0x02b3a930u, &mSub1a8, actor);
    botw::abi::call<void>(0x029539a8u, actor);
    disableAttackSensor(actor, 0x101241b4u);
    disableAttackSensor(actor, 0x101241acu);
    if (detail::readField<u32>(detail::readPtr(actor, kRideInfo), kRideState) != kRideStateNone &&
        detail::readBool(*mIsNearCreate_m)) {
        actor->mFlags = actor->mFlags | kIsRidden;
    }
    const auto weapon_num = botw::abi::call<s32>(0x0294ca64u, actor);
    for (s32 i = 0; i < weapon_num; ++i)
        botw::abi::call<void>(0x02950cacu, actor, i);
    botw::abi::call<void>(0x02752380u, this);
    if (auto* body = detail::ptrOf(actor->mMainBody))
        botw::abi::call<void>(0x0348d300u, body, 0);
    if (auto* controller = botw::abi::call<void*>(0x037966a8u, actor))
        botw::abi::call<void>(0x0344f14cu, controller, 1);
    botw::GuestLocal<sead::SafeString> front_leg(sead::SafeString::fromGuestAddr(0x101241c4u));
    botw::abi::call<void>(0x02b560e4u, &mFrontLegKey, actor, front_leg.ptr());
    botw::abi::call<void>(0x025e754cu, this, params);
}

BOTW_EXPORT(0x02751848, &LynelRoot::construct);
BOTW_EXPORT(0x02751bb4, &LynelRoot::destroy);
BOTW_EXPORT(0x02751f40, &LynelRoot::init_);
BOTW_EXPORT(0x02752748, &LynelRoot::calc_);
BOTW_EXPORT(0x02752e04, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0275302c, &LynelRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02752400, &LynelRoot::enter_);

} // namespace uking::ai
