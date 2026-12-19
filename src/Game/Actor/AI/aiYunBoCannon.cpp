// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/AI/aiYunBoCannon.h"

#include <array>

namespace uking::ai {

namespace {

struct YunBoMatrix34 {
    be<u32> words[12];
};
BOTW_CHECK_SIZE(YunBoMatrix34, 0x30);

struct YunBoActorMtxView {
    BOTW_PAD(0x0, 0x1f8);
    YunBoMatrix34 mMtx;
};
BOTW_CHECK_OFFSET(YunBoActorMtxView, mMtx, 0x1f8);

struct YunBoSafeStringView {
    gptr<const char> mStringTop;
    be<u32> mVtable;
};
BOTW_CHECK_SIZE(YunBoSafeStringView, 0x8);

#if BOTW_GUEST_LAYOUT
void initSafeString(void* base, u32 offset) {
    fieldAt<gptr<const void>>(base, offset) = gptr<const void>::from_raw(0x10263a00u);
    fieldAt<gptr<const void>>(base, offset + 4u) = gptr<const void>::from_raw(0x10263910u);
}

void initActorMessageHeader(void* base, u32 offset, u32 actor_raw, u32 msg_id, u32 vtbl) {
    fieldAt<be<u32>>(base, offset) = actor_raw + 0x3d4u;
    fieldAt<be<u32>>(base, offset + 4u) = msg_id;
    fieldAt<u8>(base, offset + 8u) = 0u;
    fieldAt<be<u32>>(base, offset + 0x0cu) = vtbl;
}
#endif

} // namespace

YunBoCannon* YunBoCannon::construct(YunBoCannon* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<YunBoCannon*>(kOperatorNew, 0x178u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025121a4u, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x10177640u);

    auto* base = reinterpret_cast<u8*>(self);
    initSafeString(self, 0xc0u);
    fieldAt<be<u32>>(self, 0xc8u) = 0u;
    initSafeString(self, 0xccu);
    botw::abi::call<void>(0x039886b4u, base + 0xd4u);

    const u32 actor_raw = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    initActorMessageHeader(self, 0xf4u, actor_raw, 0x08000000u, 0x101774c8u);
    botw::abi::call<void>(0x0378dca0u, base + 0x104u);
    const auto& ident = botw::global_at<std::array<be<u32>, 12>, 0x10549864u>();
    for (u32 i = 0; i < 12u; ++i)
        fieldAt<be<u32>>(self, 0x110u + i * 4u) = ident[i];
    fieldAt<be<u32>>(self, 0x140u) = 0x08000000u;
    fieldAt<be<u32>>(self, 0x144u) = 0u;

    initActorMessageHeader(self, 0x148u, actor_raw, 0x08000040u, 0x101774e0u);
    botw::abi::call<void>(0x0378dca0u, base + 0x158u);
    fieldAt<be<u32>>(self, 0x164u) = 0u;

    botw::abi::call<void>(0x0378dca0u, base + 0x168u);
    fieldAt<be<u16>>(self, 0x174u) = 0u;
    fieldAt<u8>(self, 0x176u) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void YunBoCannon::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025124b4u, this, params);
    botw::GuestLocal<sead::SafeString> key(rodataStr<0x10177510u>(""));
    botw::abi::call<void>(0x0398863cu, mFieldD8, rawPtr(actorView(rawPtr(mActor))->mField330),
                          key.ptr());
    mField176 = 0u;
    mField174 = 0u;
    botw::abi::call<void>(0x029a32e8u, this);
    botw::abi::call<void>(0x029a33e4u, this);
}

void YunBoCannon::loadParams_() {
    botw::abi::call<void>(0x02512b40u, this); // uking::ai::BigCannon::loadParams_
    getStaticParam(&mReturnAnchorName_s, "ReturnAnchorName");
    getMapUnitParam(&mCannonSpot_m, "CannonSpot");
    getMapUnitParam(&mActorName_m, "ActorName");
}

bool YunBoCannon::init_(sead::Heap* heap) { return botw::abi::call<bool>(0x02512408u, this, heap); }

void YunBoCannon::leave_() { botw::abi::call<void>(0x02512b38u, this); }

bool YunBoCannon::handleMessage_(const ksys::Message& message) {
    auto* actor = reinterpret_cast<YunBoActorMtxView*>(rawPtr(mActor));
    switch (msgType(message)) {
    case 0x0800005eu: {
        const u16 flags = static_cast<u16>(mField174);
        if ((flags & 0x40u) != 0u)
            mField174 = static_cast<u16>(flags | 1u);
        else
            botw::abi::call<void>(0x029a33d4u, this);
        break;
    }
    case 0x0800005fu:
        mField174 = static_cast<u16>(static_cast<u16>(mField174) | 2u);
        break;
    case 0x08000060u:
        mField174 = static_cast<u16>(static_cast<u16>(mField174) | 0x20u);
        break;
    case 0x08000061u:
        mField174 = static_cast<u16>(static_cast<u16>(mField174) | 4u);
        break;
    case 0x08000063u:
        botw::abi::call<void>(0x029a33d4u, this);
        break;
    case 0x08000068u: {
        botw::GuestLocal<YunBoMatrix34> mtx;
        *mtx.ptr() = actor->mMtx;
        virtualCall<void>(&mReturnAnchorName_s, 0x4u, 2u);
        botw::GuestLocal<YunBoSafeStringView> name;
        name->mStringTop = mReturnAnchorName_s.cstr();
        name->mVtable = 0x10263910u;
        botw::abi::call<void>(0x029a3678u, this, mtx.ptr(), name.ptr());
        botw::abi::call<void>(0x029a3488u, this, mtx.ptr(), 0x08000065u, 1u);
        break;
    }
    default:
        break;
    }
    return false;
}

bool YunBoCannon::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e3a8u, 0x1048e3acu, 0x101774f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b61cu, 0x1048b618u, 0x10177490u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10177480u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10177470u>>(type);
}

BOTW_EXPORT(0x029a2fd8, &YunBoCannon::construct);
BOTW_EXPORT(0x029a3414, &YunBoCannon::enter_);
BOTW_EXPORT(0x029a3d8c, &YunBoCannon::loadParams_);
BOTW_EXPORT(0x029a3e28, &YunBoCannon::handleMessage_);

BOTW_EXPORT(0x029a32e4, &YunBoCannon::init_);
BOTW_EXPORT(0x029a3d88, &YunBoCannon::leave_);
BOTW_EXPORT(0x029a43d8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029a4420, &YunBoCannon::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
