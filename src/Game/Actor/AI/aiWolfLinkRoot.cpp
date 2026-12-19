#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiWolfLinkRoot.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

using WolfActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10488100u, 0x10488104u, 0x101767b4u>;
using WolfAsCtrlTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10486254u, 0x10486510u, 0x10176774u>;

struct WolfLinkActorView {
    BOTW_PAD(0x0, 0xe8);
    be<u32> mVtable;
    BOTW_PAD(0xec, 0x10c);
    u8 mMtx1F8[0x8];
    be<f32> mMtx200;
    BOTW_PAD(0x204, 0xc);
    be<f32> mMtx210;
    BOTW_PAD(0x214, 0xc);
    be<f32> mMtx220;
    BOTW_PAD(0x224, 0x168);
    gptr<void> mSensor38C;
    BOTW_PAD(0x390, 0x4);
    gptr<void> mAsCtrl394;
    BOTW_PAD(0x398, 0x8);
    gptr<void> mPhys3A0;
};
BOTW_CHECK_OFFSET(WolfLinkActorView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(WolfLinkActorView, mMtx1F8, 0x1f8);
BOTW_CHECK_OFFSET(WolfLinkActorView, mMtx200, 0x200);
BOTW_CHECK_OFFSET(WolfLinkActorView, mMtx210, 0x210);
BOTW_CHECK_OFFSET(WolfLinkActorView, mMtx220, 0x220);
BOTW_CHECK_OFFSET(WolfLinkActorView, mSensor38C, 0x38c);
BOTW_CHECK_OFFSET(WolfLinkActorView, mAsCtrl394, 0x394);
BOTW_CHECK_OFFSET(WolfLinkActorView, mPhys3A0, 0x3a0);

struct WolfSensorView {
    BOTW_PAD(0x0, 0x260);
    be<u32> mFlags260;
};
BOTW_CHECK_OFFSET(WolfSensorView, mFlags260, 0x260);

struct WolfDmgCtrlView {
    BOTW_PAD(0x0, 0x1c);
    be<u32> mVtable;
    BOTW_PAD(0x20, 0x2c);
    be<u32> mField4C;
};
BOTW_CHECK_OFFSET(WolfDmgCtrlView, mVtable, 0x1c);
BOTW_CHECK_OFFSET(WolfDmgCtrlView, mField4C, 0x4c);

f32 quietCopyF32(f32 v) { return static_cast<f32>(static_cast<f64>(v)); }

} // namespace

void WolfLinkRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* actor = reinterpret_cast<WolfLinkActorView*>(rawPtr(mActor));
    if (actor == nullptr) {
        botw::abi::call<void>(0x030ea2e0u, this);
        return;
    }

#if BOTW_GUEST_LAYOUT
    const u32 getDmgFn = *botw::guest_to_host<be<u32>>(static_cast<u32>(actor->mVtable) + 0x3fcu);
    void* dmgRaw = botw::abi::call<void*>(getDmgFn, actor);
#else
    void* dmgRaw = nullptr;
#endif
    auto* dmg = reinterpret_cast<WolfDmgCtrlView*>(dynamicCast<WolfAsCtrlTypeNode>(dmgRaw, 0x1cu));
    if (dmg == nullptr) {
        botw::abi::call<void>(0x030ea2e0u, this);
        return;
    }

    auto* sensor = reinterpret_cast<WolfSensorView*>(rawPtr(actor->mSensor38C));
    if (sensor == nullptr) {
        botw::abi::call<void>(0x030ea2e0u, this);
        return;
    }

    void* keyObj = botw::abi::call<void*>(0x02c1960cu);
    void* physBody = botw::abi::call<void*>(0x034bcbbcu, rawPtr(actor->mPhys3A0), keyObj);
    if (physBody == nullptr) {
        botw::abi::call<void>(0x030ea2e0u, this);
        return;
    }

    void* subBody =
        botw::abi::call<void*>(0x034a9a10u, physBody, &botw::global_at<u8, 0x104f5428u>());
    if (subBody == nullptr) {
        botw::abi::call<void>(0x030ea2e0u, this);
        return;
    }

    void* asCtrl = rawPtr(actor->mAsCtrl394);
    if (asCtrl == nullptr) {
        botw::abi::call<void>(0x030ea2e0u, this);
        return;
    }

    botw::abi::call<void>(0x0317f638u, sensor);
    sensor->mFlags260 = 0x002000b8u;
    botw::abi::call<void>(0x03486cd4u, subBody, actor->mMtx1F8, 1);
    botw::abi::call<void>(0x02c1a140u, subBody, 0);
    botw::abi::call<void>(0x02c199ecu, subBody, 0);
    dmg->mField4C = botw::abi::call<u32>(0x024b7b94u, rawPtr(mWolfActor));
#if BOTW_GUEST_LAYOUT
    const u32 fn1 = *botw::guest_to_host<be<u32>>(static_cast<u32>(dmg->mVtable) + 0x5cu);
    botw::abi::call<void>(fn1, dmg, 1, mCb5C);
    const u32 fn2 = *botw::guest_to_host<be<u32>>(static_cast<u32>(dmg->mVtable) + 0x5cu);
    botw::abi::call<void>(fn2, dmg, 4, mCb44);
    const u32 fn3 = *botw::guest_to_host<be<u32>>(static_cast<u32>(dmg->mVtable) + 0x5cu);
    botw::abi::call<void>(fn3, dmg, 4, mCb70);
#endif
    {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x101767c8u));
        botw::abi::call<void>(0x0370e85cu, rawPtr(actor->mAsCtrl394), key.ptr());
    }
    botw::abi::call<void>(0x03713060u, asCtrl, 9, 0, 0.0f);
    mSavedForward.x = quietCopyF32(static_cast<f32>(actor->mMtx200));
    mSavedForward.y = quietCopyF32(static_cast<f32>(actor->mMtx210));
    mSavedForward.z = quietCopyF32(static_cast<f32>(actor->mMtx220));
    mField30 = 0.0f;
    mField2C = 0.0f;
    vcallSelf<void, 0x13cu>(this);
}

bool WolfLinkRoot::init_(sead::Heap* heap) {
    (void)heap;
    mField98 = 0u;
    auto* wolf = dynamicCast<WolfActorTypeNode>(rawPtr(mActor), 0xe8u);
    mWolfActor = wolf;
    if (!wolf)
        return false;
    auto* gparam = rawPtr(rawPtr(actorView(wolf)->mParamHandler)->mGParamList);
    auto* obj = getGParamListObj(gparam, 73u);
    mWolfParamObj = obj;
    return obj != nullptr;
}

void WolfLinkRoot::leave_() {
    auto* as_ctrl = virtualCall<void*>(static_cast<void*>(mActor), 0xE8u, 126);
    if (!as_ctrl) {
        aiSetFailed(this);
        return;
    }
    virtualCall<void>(as_ctrl, 0x1Cu, 11, &fieldAt<u8>(this, 0x5C));
    virtualCall<void>(as_ctrl, 0x1Cu, 11, &fieldAt<u8>(this, 0x70));
    virtualCall<void>(as_ctrl, 0x1Cu, 11, &fieldAt<u8>(this, 0x44));
}

bool WolfLinkRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e380u, 0x1048e384u, 0x1017670cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101766fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101766ecu>>(type);
}

WolfLinkRoot* WolfLinkRoot::construct(WolfLinkRoot* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<WolfLinkRoot*>(detail::allocObject(0x9cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x10176888u);

    const u32 f_val = detail::readGlobal<u32>(0x101767c4u);
    for (s32 off = 0x20; off <= 0x28; off += 4)
        detail::writeField<u32>(self, off, f_val);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x2c));
    for (s32 off = 0x38; off <= 0x40; off += 4)
        detail::writeField<u32>(self, off, f_val);

    for (s32 off = 0x44; off <= 0x50; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeGuestPtr(self, 0x54, 0x1017672cu);
    detail::writeField<u8>(self, 0x58, 0u);
    detail::writeGuestPtr(self, 0x54, 0x101b21bcu);

    for (s32 off = 0x5c; off <= 0x68; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeGuestPtr(self, 0x6c, 0x1017672cu);

    const u32 actor_raw = detail::readField<u32>(self, 0x0);
    detail::writeGuestPtr(self, 0x6c, 0x101769c8u);

    for (s32 off = 0x70; off <= 0x7c; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeGuestPtr(self, 0x80, 0x1017672cu);
    detail::writeGuestPtr(self, 0x80, 0x101769f0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x84));
    botw::abi::call<void>(0x0378dce8u, detail::addOffset(self, 0x84), actor_raw, 0u);

    detail::writeField<u32>(self, 0x90, 0u);
    detail::writeField<u32>(self, 0x94, 0u);
    detail::writeField<u8>(self, 0x98, 0u);
    return self;
}

BOTW_EXPORT(0x0299b7e4, &WolfLinkRoot::construct);
BOTW_EXPORT(0x0299b9ec, &WolfLinkRoot::init_);
BOTW_EXPORT(0x0299bad4, &WolfLinkRoot::enter_);
BOTW_EXPORT(0x0299c034, &WolfLinkRoot::leave_);
BOTW_EXPORT(0x0299d084, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0299d0c0, &aiPostLeave);
BOTW_EXPORT(0x0299d0cc, &WolfLinkRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
