// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRemainsFireDroneNormal.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

void initProcLinkHold(void* base, s32 offset, u32 vtable) {
    void* obj = detail::addOffset(base, offset);
    botw::abi::call<void>(0x0378dca0u, obj);
    detail::writeField<u32>(obj, 0x0c, 0xffffffffu);
    detail::writeField<u32>(obj, 0x10, 0xffffffffu);
    detail::writeField<u32>(obj, 0x14, 0u);
    detail::writeField<u32>(obj, 0x18, 0u);
    detail::writeField<u8>(obj, 0x1c, 0u);
    detail::writeGuestPtr(obj, 0x20, vtable);
}

void initPosLink(void* base, s32 offset) {
    void* obj = detail::addOffset(base, offset);
    botw::abi::call<void>(0x0378dca0u, obj);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(obj, 0x0c));
    detail::writeField<u32>(obj, 0x18, 0x7fffffffu);
    detail::writeField<u32>(obj, 0x1c, 0u);
    detail::writeField<u32>(obj, 0x20, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(obj, 0x24, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(obj, 0x28, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u8>(obj, 0x2c, 0u);
    detail::writeField<u32>(obj, 0x30, 0u);
}

struct DroneSearchLightView {
    BOTW_PAD(0x0, 0x1c4);
    gptr<void> mSub1C4;
};
BOTW_CHECK_OFFSET(DroneSearchLightView, mSub1C4, 0x1c4);

struct DroneElemView {
    BOTW_PAD(0x0, 0x2c);
    be<u32> mVal2C;
    BOTW_PAD(0x30, 0x1c);
    be<u32> mVal4C;
};
BOTW_CHECK_OFFSET(DroneElemView, mVal2C, 0x2c);
BOTW_CHECK_OFFSET(DroneElemView, mVal4C, 0x4c);

struct DroneArrayHolderView {
    BOTW_PAD(0x0, 0x240);
    be<u32> mCount;
    gptr<gptr<DroneElemView>> mBuf;
};
BOTW_CHECK_OFFSET(DroneArrayHolderView, mCount, 0x240);
BOTW_CHECK_OFFSET(DroneArrayHolderView, mBuf, 0x244);

struct DroneSub39CView {
    BOTW_PAD(0x0, 0x78);
    gptr<DroneArrayHolderView> mHolder;
};
BOTW_CHECK_OFFSET(DroneSub39CView, mHolder, 0x78);

struct DroneActorView {
    BOTW_PAD(0x0, 0x38c);
    gptr<DroneSearchLightView> mSearchLight;
    BOTW_PAD(0x390, 0x4);
    gptr<void> mSub394;
    BOTW_PAD(0x398, 0x4);
    gptr<DroneSub39CView> mSub39C;
    gptr<void> mSub3A0;
};
BOTW_CHECK_OFFSET(DroneActorView, mSearchLight, 0x38c);
BOTW_CHECK_OFFSET(DroneActorView, mSub394, 0x394);
BOTW_CHECK_OFFSET(DroneActorView, mSub39C, 0x39c);
BOTW_CHECK_OFFSET(DroneActorView, mSub3A0, 0x3a0);

struct DroneLightArg {
    be<u32> mVtbl;
    be<f32> mF04;
    be<f32> mF08;
    be<f32> mF0C;
    be<f32> mF10;
    be<f32> mF14;
    be<f32> mF18;
    be<f32> mF1C;
    be<f32> mF20;
    be<f32> mF24;
    be<f32> mF28;
    be<f32> mF2C;
    be<f32> mF30;
    be<f32> mF34;
    be<f32> mF38;
    u8 mFlag3C;
    u8 mPad3D[3];
    be<f32> mF40;
    be<f32> mF44;
};
BOTW_CHECK_SIZE(DroneLightArg, 0x48);

struct DroneMaterialMask {
    be<u32> mBits0;
    be<u32> mBits4;
    be<u32> mVtable;
};
BOTW_CHECK_SIZE(DroneMaterialMask, 0xc);

using RigidBodyTypeNode = sead::RuntimeTypeInfo::TypeNode<0x1048c688u, 0x1048c684u, 0x101484ecu>;

} // namespace

RemainsFireDroneNormal* RemainsFireDroneNormal::construct(RemainsFireDroneNormal* self,
                                                          const InitArg* arg) {
    if (!self) {
        self = static_cast<RemainsFireDroneNormal*>(detail::allocObject(0x21cu));
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02510898u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101487dcu);

    for (s32 off = 0x6c; off < 0x84; off += 4) {
        detail::writeField<u32>(self, off, 0u);
    }

    const u32 actor_addr = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(self, 0x84, actor_addr + 0x3d4u);
    detail::writeField<u32>(self, 0x88, 0x08000040u);
    detail::writeField<u8>(self, 0x8c, 0u);
    detail::writeGuestPtr(self, 0x90, 0x10148474u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x94));
    detail::writeField<u32>(self, 0xa0, 0u);

    const u32 actor_addr2 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(self, 0xa4, actor_addr2 + 0x3d4u);
    detail::writeField<u32>(self, 0xa8, 0x08000006u);
    detail::writeField<u8>(self, 0xac, 0u);
    detail::writeGuestPtr(self, 0xb0, 0x1014843cu);
    initPosLink(self, 0xb4);

    initProcLinkHold(self, 0xe8, 0x101acf10u);
    initPosLink(self, 0x10c);
    initProcLinkHold(self, 0x140, 0x101484fcu);

    detail::writeField<u8>(self, 0x164, 0u);
    detail::writeField<u8>(self, 0x165, 0u);
    detail::writeField<u8>(self, 0x166, 0u);

    botw::abi::call<void>(0x039886b4u, detail::addOffset(self, 0x168));
    botw::abi::call<void>(0x039886b4u, detail::addOffset(self, 0x188));
    botw::abi::call<void>(0x039886b4u, detail::addOffset(self, 0x1a8));
    botw::abi::call<void>(0x039886b4u, detail::addOffset(self, 0x1c8));

    for (s32 off = 0x1e8; off < 0x204; off += 4) {
        detail::writeField<u32>(self, off, 0u);
    }

    detail::writeField<u32>(self, 0x204, detail::readGlobal<u32>(0x101485a4u));
    detail::writeField<u32>(self, 0x208, detail::readGlobal<u32>(0x101485a8u));

    const u32 f_3e4 = detail::readGlobal<u32>(0x101483e4u);
    detail::writeField<u32>(self, 0x20c, f_3e4);
    detail::writeField<u32>(self, 0x210, f_3e4);
    detail::writeField<u32>(self, 0x214, f_3e4);
    detail::writeField<u32>(self, 0x218, f_3e4);
    return self;
}

bool RemainsFireDroneNormal::init_(sead::Heap* heap) {
    if (!botw::abi::call<bool>(0x02510960u, this, heap))
        return false;

    void* actor = rawPtr(mActor);
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x1014863cu>("Propeller_Top"));
        botw::abi::call<void>(0x0398863cu, mBoneTop, rawPtr(fieldAt<gptr<void>>(actor, 0x330u)),
                              key.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x1014864cu>("Propeller_Bottom"));
        botw::abi::call<void>(0x0398863cu, mBoneBottom, rawPtr(fieldAt<gptr<void>>(actor, 0x330u)),
                              key.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10148630u>("Searchlight"));
        botw::abi::call<void>(0x0398863cu, mBoneSearchlight,
                              rawPtr(fieldAt<gptr<void>>(actor, 0x330u)), key.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10148628u>("Body"));
        botw::abi::call<void>(0x0398863cu, mBoneBody, rawPtr(fieldAt<gptr<void>>(actor, 0x330u)),
                              key.ptr());
    }

    void* cb = botw::abi::call<void*>(0x0308e5a0u, 0x74u, heap, 4u);
    if (cb != nullptr) {
        botw::abi::call<void>(0x0312534cu, cb);
        fieldAt<gptr<void>>(cb, 0x70u) = this;
#if BOTW_GUEST_LAYOUT
        fieldAt<be<u32>>(cb, 0x14u) = 0x1014854cu;
#endif
        mCallback200 = cb;
    } else {
        mCallback200 = nullptr;
    }

    const u32 has_rail = botw::abi::call<u32>(0x033aa78cu, rawPtr(mActor), 0u);
    mFlag165 = (has_rail != 0u) ? 1u : 0u;

    if (void* phys = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x3a0u))) {
        botw::GuestLocal<sead::SafeString> body_key(rodataStr<0x10148628u>("Body"));
        botw::GuestLocal<sead::SafeString> barrier_key(rodataStr<0x10148620u>("Barrier"));
        void* body = botw::abi::call<void*>(0x034bcc24u, phys, body_key.ptr(), barrier_key.ptr());
        const auto* type = RigidBodyTypeNode::get();
        if (body != nullptr && !virtualCall<bool>(body, 0x0cu, 1u, type))
            body = nullptr;
        if (body != nullptr) {
            auto& flags = fieldAt<be<u32>>(body, 0x50u);
            flags = static_cast<u32>(flags) | 0x01000000u;
            botw::abi::call<void>(0x0348e540u, body, 0.0f);
            botw::abi::call<void>(0x0348e490u, body, 0.0f);
            botw::abi::call<void>(0x0348e624u, body, 0.0f);
            const auto* cur_mask = botw::abi::call<const u8*>(0x0349e9d0u, body);
            botw::GuestLocal<DroneMaterialMask> mask;
            mask->mVtable = 0x102b3138u;
            mask->mBits0 = static_cast<u32>(fieldAt<be<u32>>(cur_mask, 0x0u)) | 0x40000000u;
            mask->mBits4 = fieldAt<be<u32>>(cur_mask, 0x4u);
            botw::abi::call<void>(0x0349e9c8u, body, mask.ptr());
            botw::abi::call<void>(0x0333bcecu, mask.ptr(), 2u);
        }
    }
    return true;
}

void RemainsFireDroneNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* actor = reinterpret_cast<DroneActorView*>(rawPtr(mActor));
    mFlag166 = 0u;
    if (mFlag165 == 0u) {
        botw::abi::call<void>(0x0285f248u, this);
    } else {
        botw::abi::call<void>(0x02510968u, this, 0.0f);
        botw::abi::call<void>(0x02511338u, this);
    }

    auto* search_light = rawPtr(actor->mSearchLight);
    if (search_light != nullptr) {
        botw::abi::call<void>(0x0317f700u, search_light, 0u);

        botw::GuestLocal<DroneLightArg> arg;
        arg->mVtbl = 0x101484acu;
        arg->mF04 = 0.0f;
        arg->mF08 = 0.0f;
        arg->mF0C = 0.0f;
        arg->mF10 = 0.0f;
        arg->mF14 = 0.0f;
        arg->mF18 = 0.0f;
        arg->mF1C = 0.0f;
        arg->mF20 = 0.0f;
        arg->mF24 = 0.0f;
        arg->mF28 = 0.0f;
        arg->mF2C = 0.0f;
        arg->mF30 = 0.0f;
        arg->mF34 = 0.0f;
        arg->mF38 = -1.0f;
        arg->mFlag3C = 0u;
        arg->mF40 = 0.0f;
        arg->mF44 = 0.0f;

        if (rawPtr(search_light->mSub1C4) != nullptr)
            virtualCall<void>(rawPtr(search_light->mSub1C4), 0x38u, 4u, arg.ptr());

        const f32 radius = *rawPtr(mLightRadius_m);
        const f32 neg_len = -static_cast<f32>(*rawPtr(mLightLength_m));
        arg->mF04 = radius;
        arg->mF0C = neg_len;
        arg->mF10 = neg_len;
        arg->mF18 = neg_len;
        botw::abi::call<void>(0x0317d0b4u, search_light, arg.ptr(), 0u);
    }

    mVal210 = 0.0f;
    botw::abi::call<void>(0x03798804u, rawPtr(mActor), rawPtr(mCallback200));
    mFlag164 = 0u;
    botw::abi::call<void>(0x0285f330u, this);
    botw::abi::call<void>(0x02c19b48u, rawPtr(mActor));
    void* res = botw::abi::call<void*>(0x02c199c0u, rawPtr(mActor));

    auto* holder =
        rawPtr(rawPtr(reinterpret_cast<DroneActorView*>(rawPtr(mActor))->mSub39C)->mHolder);
    const auto* e0 = rawPtr(rawPtr(holder->mBuf)[static_cast<u32>(holder->mCount) > 8u ? 8u : 0u]);
    const u32 elem_val_a = e0->mVal2C;
    const auto* e1 = rawPtr(rawPtr(holder->mBuf)[static_cast<u32>(holder->mCount) > 8u ? 8u : 0u]);
    const u32 elem_val_b = e1->mVal4C;
    botw::abi::call<void>(0x02c14f90u, res, 0x2000u, 17u, elem_val_a, elem_val_b, 0u, 1u, -1, 0u,
                          1u, -1, 0.0f);

    botw::GuestLocal<sead::SafeString> mat_name(rodataStr<0x101486a8u>("MaterialDefault"));
    botw::abi::call<void>(0x0370dcf8u, rawPtr(actor->mSub394), mat_name.ptr(), 0u, 0u, 1u, -1.0f,
                          -1.0f);

    auto* sub3a0 = rawPtr(reinterpret_cast<DroneActorView*>(rawPtr(mActor))->mSub3A0);
    botw::GuestLocal<be<u32>> key(2u);
    void* mgr = botw::global_at<gptr<void>, 0x1047c3d8u>();
    void* val = botw::abi::call<void*>(0x037fffe4u, mgr, 0u, key.ptr());
    if (sub3a0 != nullptr)
        botw::abi::call<void>(0x034c44a4u, sub3a0, val);
}

void RemainsFireDroneNormal::leave_() {
    botw::abi::call<void>(0x025117b8u, this);
    botw::abi::call<void>(0x0379884cu, rawPtr(mActor), rawPtr(mCallback200));

    auto fadeHandle = [](XLinkHandle& handle, const char* fmt) {
        if (void* ev = rawPtr(handle.mEvent);
            ev != nullptr && fieldAt<be<u32>>(ev, 0x0cu) == handle.mCreateId) {
            void* user = rawPtr(fieldAt<gptr<void>>(ev, 0x10u));
            void* info = rawPtr(fieldAt<gptr<void>>(ev, 0x14u));
            botw::abi::call<void>(0x03b9f470u, user, fmt,
                                  static_cast<u32>(fieldAt<be<u32>>(info, 0x0u)));
            void* ev2 = rawPtr(handle.mEvent);
            void* info2 = rawPtr(fieldAt<gptr<void>>(ev2, 0x14u));
            botw::abi::call<void>(0x03ba12a8u, user, ev2, fmt,
                                  static_cast<u32>(fieldAt<be<u32>>(info2, 0x0u)));
            botw::abi::call<void>(0x03b95ad8u, rawPtr(handle.mEvent), -1);
        }
    };

    fadeHandle(mELinkHandle, rodataStr<0x1014851cu>("HandleELink::fade(%s)"));
    fadeHandle(mSLinkHandle1, rodataStr<0x10148534u>("HandleSLink::fade(%s)"));
    fadeHandle(mSLinkHandle2, rodataStr<0x10148534u>("HandleSLink::fade(%s)"));

    botw::abi::call<void>(0x02c19cc4u, rawPtr(mActor));
}

void RemainsFireDroneNormal::loadParams_() {
    botw::abi::call<void>(0x025117bcu, this); // base::loadParams_
    getStaticParam(&mLightLengthOffset_s, "LightLengthOffset");
    getStaticParam(&mAdjustRadius_s, "AdjustRadius");
    getMapUnitParam(&mSearchLightType_m, "SearchLightType");
    getMapUnitParam(&mLightRadius_m, "LightRadius");
    getMapUnitParam(&mLightLength_m, "LightLength");
    getAITreeVariable(&mTargetSpeed_a, "TargetSpeed");
}

bool RemainsFireDroneNormal::handleAck_(const ksys::MessageAck& ack) {
    if (botw::abi::call<u32>(0x02b38decu, reinterpret_cast<u8*>(this) + 0x84, &ack) == 0u)
        return false;
    if (fieldAt<u8>(this, 0x8cu) != 0u)
        mFlag164 = 1u;
    return true;
}

bool RemainsFireDroneNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d754u, 0x1048d750u, 0x1014848cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10486e8cu, 0x10486e90u, 0x10148414u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10148404u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101483f4u>>(type);
}

BOTW_EXPORT(0x0285df4c, &RemainsFireDroneNormal::construct);
BOTW_EXPORT(0x0285efac, &RemainsFireDroneNormal::init_);
BOTW_EXPORT(0x0285f424, &RemainsFireDroneNormal::enter_);
BOTW_EXPORT(0x02860bd8, &RemainsFireDroneNormal::leave_);
BOTW_EXPORT(0x02860d50, &RemainsFireDroneNormal::loadParams_);
BOTW_EXPORT(0x02860f44, &RemainsFireDroneNormal::handleAck_);

BOTW_EXPORT(0x02861474, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028615c4, &RemainsFireDroneNormal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
