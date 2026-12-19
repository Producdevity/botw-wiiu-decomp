#include "Game/Actor/AI/aiLynelRoot.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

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
                botw::abi::call<void>(0x03126e5cu, equip, &mSlotNames150[i], cast_spawned);
            }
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
        } else if (auto* cast_spawned = reinterpret_cast<LynelActorView*>(
                       dynamicCast<SpawnedActorTypeNode>(spawned, 0xe8u))) {
            botw::abi::call<void>(0x0378dce8u, cast_spawned->link7fc, rawPtr(mActor), 0u);
            botw::abi::call<void>(0x02005044u, cast_spawned, rawPtr(mActor));
            botw::abi::call<void>(0x020050fcu, cast_spawned, rawPtr(mActor));

            botw::GuestLocal<sead::SafeString> key_reuse(rodataStr<0x1012419cu>("IsReuseActor"));
            if (auto* flag =
                    botw::abi::call<be<u8>*>(0x030ec10cu, rawPtr(cast_spawned->aiCtrl390)->varsD4,
                                             key_reuse.ptr(), 4u, 1u)) {
                *flag = 1u;
            }
            botw::GuestLocal<sead::SafeString> key_scale(rodataStr<0x10124190u>("ScaleTime"));
            if (auto* scale =
                    botw::abi::call<be<f32>*>(0x030ec10cu, rawPtr(cast_spawned->aiCtrl390)->varsD4,
                                              key_scale.ptr(), 2u, 1u)) {
                *scale = 10.0f;
            }
            botw::abi::call<void>(0x03126e5cu, equip, &mExtraSlot140, cast_spawned);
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

BOTW_EXPORT(0x02751848, &LynelRoot::construct);
BOTW_EXPORT(0x02751f40, &LynelRoot::init_);
BOTW_EXPORT(0x02752748, &LynelRoot::calc_);
BOTW_EXPORT(0x02752e04, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0275302c, &LynelRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
