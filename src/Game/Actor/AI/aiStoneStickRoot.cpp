// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiStoneStickRoot.h"

#include <array>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct StoneStickSub3a0View {
    BOTW_PAD(0x00, 0x3c);
    be<u32> count3c;
    BOTW_PAD(0x40, 0x4);
    gptr<gptr<void>> entries44;
};
BOTW_CHECK_OFFSET(StoneStickSub3a0View, count3c, 0x3c);
BOTW_CHECK_OFFSET(StoneStickSub3a0View, entries44, 0x44);

struct StoneStickActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mBodyF4{};
    BOTW_PAD(0xf8, 0x2a8);
    gptr<StoneStickSub3a0View> mSub3a0{};
};
BOTW_CHECK_OFFSET(StoneStickActorView, mBodyF4, 0xf4);
BOTW_CHECK_OFFSET(StoneStickActorView, mSub3a0, 0x3a0);

struct StoneStickHolderView {
    BOTW_PAD(0x00, 0x08);
    be<s32> mCount08{};
    BOTW_PAD(0x0c, 0x08);
    be<s32> mSlots14[2]{};
    BOTW_PAD(0x1c, 0x18);
    u8 mList34[0x08]{};
};
BOTW_CHECK_OFFSET(StoneStickHolderView, mCount08, 0x08);
BOTW_CHECK_OFFSET(StoneStickHolderView, mSlots14, 0x14);
BOTW_CHECK_OFFSET(StoneStickHolderView, mList34, 0x34);

struct StoneStickConstraintParam {
    gptr<void> bodyA{};
    be<u32> bodyB{};
    be<u32> val08{};
    be<u8> flag0c{};
    be<u8> flag0d{};
    u8 pad0e[2]{};
    be<f32> strength10{};
    be<u8> flag14{};
    u8 pad15[3]{};
    be<u32> mtxA[12]{};
    be<u32> mtxB[12]{};
};
BOTW_CHECK_OFFSET(StoneStickConstraintParam, strength10, 0x10);
BOTW_CHECK_OFFSET(StoneStickConstraintParam, mtxA, 0x18);
BOTW_CHECK_OFFSET(StoneStickConstraintParam, mtxB, 0x48);

struct StoneStickIterView {
    be<u32> mCur{};
    be<u32> mPad4{};
    be<u32> mEnd{};
};
BOTW_CHECK_SIZE(StoneStickIterView, 0x0c);

struct StoneStickRef {
    u8 mFlag0{};
    u8 mPad1[3]{};
    gptr<void> mActor{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(StoneStickRef, 0x0c);

struct StoneStickMatrix34 {
    u8 mData[0x30]{};
};
BOTW_CHECK_SIZE(StoneStickMatrix34, 0x30);

struct StoneStickVec3 {
    be<f32> x{};
    be<f32> y{};
    be<f32> z{};
};
BOTW_CHECK_SIZE(StoneStickVec3, 0x0c);

bool isCurrentChildStick(ksys::act::ai::Ai* ai, u32 strAddr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(strAddr));
    return botw::abi::call<s32>(0x037b82e8u, ai, key.ptr()) != 0;
}

} // namespace

bool StoneStickRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dcccu, 0x1048dcd0u, 0x1015fe78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015fe68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015fe58u>>(type);
}

void StoneStickRoot::enter_(ksys::act::ai::InlineParamPack*) {
    if (void* p34 = fieldAt<gptr<void>>(this, 0x34u))
        botw::abi::call<void>(0x03485e4cu, p34);
    if (void* p38 = fieldAt<gptr<void>>(this, 0x38u))
        botw::abi::call<void>(0x03485e4cu, p38);

    ksys::act::Actor* actor = mActor;
    if (!actor)
        return;

    struct NameHashKey {
        gptr<const char> name;
        be<u32> hash;
    };
    botw::GuestLocal<be<s32>> idx(-1);
    botw::GuestLocal<NameHashKey> key;
    key->name = rodataStr<0x1015fe88u>("");
    key->hash = 0x7fe6e43fu;
    fieldAt<gptr<void>>(this, 0x2Cu) =
        botw::abi::call<void*>(0x02902ba4u, actor, idx.ptr(), key.ptr());

    const bool flag_a = botw::abi::call<bool>(0x0339a0e0u, actor);
    if (flag_a && botw::abi::call<bool>(0x0339a0d0u, actor)) {
        botw::abi::call<void>(0x02902dc8u, this);
        return;
    }
    if (botw::abi::call<bool>(0x02902f84u, this)) {
        botw::abi::call<void>(0x02902dc8u, this);
        return;
    }
    aiChangeChildRaw(this, rodataStr<0x1015fee0u>("通常"));
}

void StoneStickRoot::calc_() {
    auto* actor = reinterpret_cast<StoneStickActorView*>(rawPtr(mActor));
    if (!actor)
        return;
    void* body = rawPtr(actor->mBodyF4);
    if (!body)
        return;

    if (botw::abi::call<s32>(0x0339a0e0u, actor) != 0) {
        const u32 flag = botw::abi::call<u32>(0x0339a0d0u, actor);
        if (flag != static_cast<u32>(mSavedFlag24)) {
            if (flag != 0u)
                botw::abi::call<void>(0x02902d4cu, this);
            else
                botw::abi::call<void>(0x0290315cu, this);
            mSavedFlag24 = static_cast<u8>(flag);
        }
    }

    botw::GuestLocal<StoneStickMatrix34> mtx;
    botw::GuestLocal<StoneStickVec3> vecOut;
    botw::abi::call<void>(0x03488a84u, mtx.ptr(), body);
    botw::abi::call<void>(0x03c6fdb4u, mtx.ptr(), rawPtr(mFixPoint_s), vecOut.ptr());

    bool active = false;
    auto* holder = reinterpret_cast<StoneStickHolderView*>(rawPtr(mHolder3C));
    if (holder != nullptr && static_cast<s32>(holder->mCount08) != 0) {
        botw::GuestLocal<StoneStickIterView> iter;
        botw::abi::call<void>(0x034cefacu, iter.ptr(), holder->mList34,
                              static_cast<s32>(holder->mCount08));
        if (static_cast<u32>(iter->mCur) != static_cast<u32>(iter->mEnd)) {
            mCountdown40 = 10;
            active = true;
        } else {
            s32 cd = static_cast<s32>(mCountdown40);
            if (cd > 0) {
                cd -= 1;
                mCountdown40 = cd;
            }
            active = cd > 0;
        }
    } else {
        s32 cd = static_cast<s32>(mCountdown40);
        if (cd > 0) {
            cd -= 1;
            mCountdown40 = cd;
        }
        active = cd > 0;
    }

    if (isCurrentChildStick(this, 0x1015fef4u)) {
        auto* child = vcallSelf<ksys::act::ai::ActionBase*, 0xd4u>(this);
        if (vcallSelf<s32, 0x2cu>(child) != 0) {
            if (botw::abi::call<s32>(0x02902f84u, this) != 0 && !active) {
                botw::abi::call<void>(0x02902dc8u, this);
                botw::abi::call<void>(0x0359baa8u, rawPtr(mActor), rodataStr<0x1015fee8u>("Put"),
                                      0);
                return;
            }
            aiChangeChildRaw(this, rodataStr<0x1015feecu>("Normal"), nullptr);
            return;
        }
        if (active)
            aiChangeChildRaw(this, rodataStr<0x1015feecu>("Normal"), nullptr);
        return;
    }

    if (isCurrentChildStick(this, 0x1015feecu)) {
        botw::GuestLocal<StoneStickRef> ref;
        ref->mFlag0 = 0u;
        ref->mActor = nullptr;
        ref->mFlag8 = 0u;
        if (void* field2c = rawPtr(mField2C)) {
            botw::abi::call<void>(0x03138570u, field2c, ref.ptr());
            if (rawPtr(ref->mActor) != nullptr && botw::abi::call<s32>(0x02902f84u, this) != 0 &&
                !active) {
                aiChangeChildRaw(this, rodataStr<0x1015fef4u>("FixStart"), nullptr);
            }
        }
        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2);
    }
}

void StoneStickRoot::leave_() {
    if (void* p30 = fieldAt<gptr<void>>(this, 0x30u))
        botw::abi::call<void>(0x03458474u, p30);
    if (void* p34 = fieldAt<gptr<void>>(this, 0x34u))
        botw::abi::call<void>(0x03485f68u, p34);
    if (void* p38 = fieldAt<gptr<void>>(this, 0x38u))
        botw::abi::call<void>(0x03485f68u, p38);
    botw::abi::call<void>(0x0290315cu, this);
}

bool StoneStickRoot::init_(sead::Heap* heap) {
    (void)heap;
    auto* actor = reinterpret_cast<StoneStickActorView*>(rawPtr(mActor));
    if (actor == nullptr)
        return false;

    botw::GuestLocal<StoneStickConstraintParam> param;
    param->bodyA = rawPtr(actor->mBodyF4);
    param->bodyB = 0u;
    param->val08 = 0u;
    param->flag0c = 1u;
    param->flag0d = 0u;
    param->strength10 = 10.0f;
    param->flag14 = 1u;
    const auto& ident = botw::global_at<std::array<be<u32>, 12>, 0x10549864u>();
    for (u32 i = 0; i < 12u; ++i)
        param->mtxA[i] = ident[i];
    for (u32 i = 0; i < 12u; ++i)
        param->mtxB[i] = ident[i];

    mConstraint30 = botw::abi::call<void*>(0x0345c924u, param.ptr(), heap);
    mLeftStopper34 =
        botw::abi::call<void*>(0x037a7f44u, actor, rodataStr<0x1015feb4u>("BodyParts_00"),
                               rodataStr<0x1015fec4u>("left_Stopper"));
    mRightStopper38 =
        botw::abi::call<void*>(0x037a7f44u, actor, rodataStr<0x1015feb4u>("BodyParts_00"),
                               rodataStr<0x1015fea4u>("right_Stopper"));

    if (auto* sub3a0 = rawPtr(actor->mSub3a0)) {
        botw::GuestLocal<sead::SafeString> key_body(rodataStr<0x1015fe9cu>("Body"));
        const s32 idx = botw::abi::call<s32>(0x034bc874u, sub3a0, key_body.ptr());
        StoneStickHolderView* holder = nullptr;
        if (idx >= 0 && static_cast<u32>(idx) < static_cast<u32>(sub3a0->count3c)) {
            holder =
                reinterpret_cast<StoneStickHolderView*>(rawPtr(rawPtr(sub3a0->entries44)[idx]));
        }
        mHolder3C = holder;
        if (holder != nullptr) {
            holder->mSlots14[0] = -1;
            holder->mSlots14[1] = -1;
        }
    }
    return true;
}

void StoneStickRoot::loadParams_() { getStaticParam(&mFixPoint_s, "FixPoint"); }

bool StoneStickRoot::handleMessage_(const ksys::Message* msg) {
    void* mgr = rawPtr(botw::global_at<gptr<void>, 0x10463748u>());
    if (msg != nullptr && rawPtr(fieldAt<gptr<void>>(this, 0x28u)) != nullptr && mgr != nullptr) {
        if (msgType(*msg) == 0x03000003u) {
            botw::abi::call<void>(0x02a19eacu, mgr, 1u);
            return false;
        }
        if (msgType(*msg) == 0x03000004u) {
            botw::abi::call<void>(0x02a19eacu, mgr, 0u);
            return true;
        }
    }
    return false;
}

bool StoneStickRoot::hasUpdateForPreDeleteCb() { return true; }

BOTW_EXPORT(0x029036dc, &StoneStickRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x029029a8, &StoneStickRoot::init_);
BOTW_EXPORT(0x02903068, &StoneStickRoot::enter_);
BOTW_EXPORT(0x029031bc, &StoneStickRoot::calc_);
BOTW_EXPORT(0x02903444, &StoneStickRoot::leave_);
BOTW_EXPORT(0x029034a4, &StoneStickRoot::loadParams_);
BOTW_EXPORT(0x0290350c, &StoneStickRoot::handleMessage_);
BOTW_EXPORT(0x02903798, &StoneStickRoot::hasUpdateForPreDeleteCb);

} // namespace uking::ai
