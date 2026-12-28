// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGolemRoot.h"

#include <limits>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "botw/globals.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct GolemActorPosView {
    BOTW_PAD(0x0, 0x204);
    be<f32> mPosX;
    BOTW_PAD(0x208, 0xc);
    be<f32> mPosY;
    BOTW_PAD(0x218, 0xc);
    be<f32> mPosZ;
};
BOTW_CHECK_OFFSET(GolemActorPosView, mPosX, 0x204);
BOTW_CHECK_OFFSET(GolemActorPosView, mPosY, 0x214);
BOTW_CHECK_OFFSET(GolemActorPosView, mPosZ, 0x224);

struct GolemWorldMgrView {
    BOTW_PAD(0x0, 0x530);
    be<s32> mState530;
    BOTW_PAD(0x534, 0x104);
    be<s32> mState638;
    be<s32> mState63C;
};
BOTW_CHECK_OFFSET(GolemWorldMgrView, mState530, 0x530);
BOTW_CHECK_OFFSET(GolemWorldMgrView, mState638, 0x638);
BOTW_CHECK_OFFSET(GolemWorldMgrView, mState63C, 0x63c);

f32 quietCopyF32(f32 v) { return static_cast<f32>(static_cast<f64>(v)); }

using GolemActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10486b78u, 0x10486b7cu, 0x10103378u>;
using GolemEnemyTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x10103368u>;
using GolemMsgActorTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101032c8u>;

struct GolemLinkRef {
    u8 acquired{};
    u8 pad0[3]{};
    be<u32> actor{};
    u8 flag{};
    u8 pad1[3]{};
};
BOTW_CHECK_SIZE(GolemLinkRef, 0x0c);

void forwardGolemLinkedMessage(void* actor, const ksys::Message& message) {
    void* obj = detail::vcallAt<void*>(actor, 0xe8, 0x32c);
    if (obj == nullptr)
        return;

    botw::GuestLocal<sead::SafeString> key(rodataStr<0x101033a0u>("Owner"));
    void* link_data = botw::abi::call<void*>(0x031271f0u, obj, key.ptr());
    if (botw::abi::call<u32>(0x0378da88u, link_data) == 0u)
        return;

    botw::GuestLocal<GolemLinkRef> ref{};
    ref->acquired = 0u;
    ref->actor = 0u;
    ref->flag = 0u;

    const s32 handle_id = static_cast<s32>(fieldAt<be<s32>>(link_data, 0x4u));
    if (handle_id == -1) {
        botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
    } else {
        void* mgr = rawPtr(fieldAt<gptr<void>>(link_data, 0x0u));
        void* lock = botw::abi::call<void*>(0x0378d87cu, mgr);
        const u8 handle_flag = fieldAt<u8>(link_data, 0x8u);
        void* target =
            botw::abi::call<void*>(0x0378d8dcu, mgr, handle_id, static_cast<u32>(handle_flag));
        if (target != nullptr) {
            target = dynamicCast<GolemMsgActorTypeNode>(target, 0xe8u);
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    }

    void* sender = botw::abi::call<void*>(0x030e0414u, ref.ptr());
    const void* type_ptr = virtualCall<const void*>(&message, 0u, 3u);
    botw::abi::call<void>(0x03799f44u, actor, sender, type_ptr, 0u, 1u);
    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
}

[[maybe_unused]] void enableBreakContactTree(void* actor) {
    void* key = botw::abi::call<void*>(0x033a4318u);
    virtualCall<void>(key, 0x4u, 2u);
    void* list =
        botw::abi::call<void*>(0x037a7ef0u, actor, static_cast<u32>(fieldAt<be<u32>>(key, 0x0u)));
    if (list == nullptr)
        return;
    for (s32 i = 0; i < static_cast<s32>(fieldAt<be<s32>>(list, 0xcu)); ++i) {
        const u32 count = static_cast<u32>(fieldAt<be<s32>>(list, 0xcu));
        void* body = (static_cast<u32>(i) < count)
                         ? rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(list, 0x14u)),
                                                      static_cast<u32>(i) * 4u))
                         : nullptr;
        if (body != nullptr)
            botw::abi::call<void>(0x0295157cu, body, 0, 0, 0, 0, 0, 1);
    }
}

// The CPU does not stop on a division by zero. That happens for an enemy with less than four health
// points.
s32 divideLikeCpu(s32 a, s32 b) {
    if (b == 0)
        return a < 0 ? -1 : 0;
    if (a == std::numeric_limits<s32>::min() && b == -1)
        return -1;
    return a / b;
}

} // namespace

GolemRoot* GolemRoot::construct(GolemRoot* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<GolemRoot*>(detail::allocObject(0x234u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02661fe0u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x101034a0u);

    detail::writeField<u32>(self, 0x1cc, 0u);
    detail::writeField<u32>(self, 0x1d0, 0u);
    detail::writeField<u32>(self, 0x1d4, 0u);
    for (s32 off = 0x1d8; off <= 0x1e8; off += 8) {
        detail::writeGuestPtr(self, off, 0x10263a00u);
        detail::writeGuestPtr(self, off + 4, 0x10263910u);
    }

    detail::writeField<u32>(self, 0x1f0, 0u);
    detail::writeField<u32>(self, 0x1f4, 0u);
    detail::writeField<u32>(self, 0x1f8, detail::readGlobal<u32>(0x101033c0u));
    detail::writeField<u32>(self, 0x1fc, 0u);
    detail::writeField<u32>(self, 0x200, 0u);
    detail::writeField<u32>(self, 0x204, 0u);

    const u32 actor_raw = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(self, 0x208, actor_raw + 0x3d4u);
    detail::writeField<u32>(self, 0x20c, 0x080000aau);
    detail::writeField<u8>(self, 0x210, 0u);
    detail::writeGuestPtr(self, 0x214, 0x101032d8u);
    detail::writeGuestPtr(self, 0x214, 0x10103388u);

    detail::writeGuestPtr(self, 0x218, 0x101af4e8u);
    detail::writeField<u32>(self, 0x21c, detail::readGlobal<u32>(0x101033d0u));

    detail::writeField<u32>(self, 0x220, 0u);
    detail::writeField<u32>(self, 0x224, 0u);
    detail::writeField<u32>(self, 0x228, 0u);
    detail::writeField<u32>(self, 0x22c, 0u);
    detail::writeGuestPtr(self, 0x230, 0x10103300u);
    detail::writeGuestPtr(self, 0x230, 0x10103478u);
    return self;
}

bool GolemRoot::init_(sead::Heap* heap) {
    if (!botw::abi::call<bool>(0x02662d40u, this, heap))
        return false;
    if (!botw::abi::call<bool>(0x02660cacu, this, heap) && !botw::abi::call<bool>(0x0294ba8cu))
        return false;

    botw::abi::call<void>(0x02660274u, mSub1F4, rawPtr(mActor), rawPtr(mGolemClimbedTime_a),
                          rawPtr(mClimbFinishTime_s), rawPtr(mStandContactHeight_s));

    if (void* phys = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x3a0u)); phys != nullptr) {
        const u32 layer = botw::abi::call<u32>(0x033a430cu);
        if (void* list = botw::abi::call<void*>(0x034bcbbcu, phys, layer); list != nullptr) {
            for (s32 i = 0; i < static_cast<s32>(fieldAt<be<s32>>(list, 0xcu)); ++i) {
                const u32 count = static_cast<u32>(fieldAt<be<s32>>(list, 0xcu));
                void* body =
                    (static_cast<u32>(i) < count)
                        ? rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(list, 0x14u)),
                                                     static_cast<u32>(i) * 4u))
                        : nullptr;
                if (body != nullptr) {
                    auto& flags = fieldAt<be<u32>>(body, 0x50u);
                    flags = static_cast<u32>(flags) | 0x200u;
                }
            }
        }
    }

    if (static_cast<bool>(*rawPtr(mIsBreakContactTree_s)))
        enableBreakContactTree(rawPtr(mActor));

    if (void* golem = dynamicCast<GolemActorTypeNode>(rawPtr(mActor), 0xe8u); golem != nullptr) {
        void* actor = rawPtr(mActor);
        void* key = botw::abi::call<void*>(0x02c19610u);
        virtualCall<void>(key, 0x4u, 2u);
        const u32 body_id =
            botw::abi::call<u32>(0x037a7f44u, actor, static_cast<u32>(fieldAt<be<u32>>(key, 0x0u)),
                                 rodataStr<0x101033e0u>("TgtBody"));
        fieldAt<be<u32>>(golem, 0xee8u) = body_id;
    }
    return true;
}

void GolemRoot::calc_() {
    botw::abi::call<void>(0x0266396cu, this);

    if (botw::abi::call<s32>(0x029534d8u, rawPtr(mActor), 19, 0, 0, 0) == 0) {
        if (void* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047bf14u>()); mgr != nullptr) {
            botw::GuestLocal<be<f32>> scale;
            *scale = 1.0f;
            if (void* p = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor)); p != nullptr)
                botw::abi::call<void>(0x0344ec58u, p, scale.ptr(), 0);
            auto* posView = reinterpret_cast<GolemActorPosView*>(rawPtr(mActor));
            botw::GuestLocal<sead::Vector3f> pos;
            pos->x = quietCopyF32(static_cast<f32>(posView->mPosX));
            pos->y = quietCopyF32(static_cast<f32>(posView->mPosY));
            pos->z = quietCopyF32(static_cast<f32>(posView->mPosZ));
            void* sub = botw::abi::call<void*>(0x036f3c04u, mgr);
            botw::abi::call<void>(0x037009d8u, sub, pos.ptr(), static_cast<f32>(*scale));
        }
    }

    botw::abi::call<void>(0x026603bcu, mSub1F4);

    auto* worldMgr =
        reinterpret_cast<GolemWorldMgrView*>(rawPtr(botw::global_at<gptr<void>, 0x1047be88u>()));
    if (!(static_cast<s32>(worldMgr->mState530) == 1 &&
          static_cast<s32>(worldMgr->mState638) == 1 &&
          static_cast<s32>(worldMgr->mState63C) == 1)) {
        if (void* dmg = virtualCall<void*>(rawPtr(mActor), 0xe8u, 126u); dmg != nullptr) {
            const s32 amt = virtualCall<s32>(dmg, 0x1cu, 3u);
            if (amt > 0) {
                const s32 maxHp = virtualCall<s32>(rawPtr(mActor), 0xe8u, 29u);
                const s32 q = maxHp / 4;
                auto* hpPtr1 = virtualCall<const be<s32>*>(rawPtr(mActor), 0xe8u, 86u);
                const s32 hp1 = (hpPtr1 != nullptr) ? static_cast<s32>(*hpPtr1) : 1;
                const s32 b1 = divideLikeCpu(hp1, q);
                auto* hpPtr2 = virtualCall<const be<s32>*>(rawPtr(mActor), 0xe8u, 86u);
                const s32 hp2 = (hpPtr2 != nullptr) ? static_cast<s32>(*hpPtr2) : 1;
                const s32 sum = static_cast<s32>(static_cast<u32>(hp2) + static_cast<u32>(amt));
                const s32 b2 = divideLikeCpu(sum, q);
                if (static_cast<u32>(b1) != static_cast<u32>(b2) && static_cast<u32>(b1) < 3u) {
                    if (botw::abi::call<s32>(0x02b6b498u, rawPtr(mActor), b1) == 0) {
                        botw::abi::call<void>(0x02b6b2e0u, rawPtr(mActor), b1);
                        botw::abi::call<void>(0x026612b8u, this);
                    }
                }
            }
        }
    }
}

void GolemRoot::leave_() {
    botw::abi::call<void>(0x02663abcu, this);
    botw::abi::call<void>(0x0294f828u, static_cast<ksys::act::Actor*>(mActor),
                          reinterpret_cast<u8*>(this) + 0x220u);
}

void GolemRoot::loadParams_() {
    botw::abi::call<void>(0x02663b64u, this); // uking::ai::GolemRootBase::loadParams_
    getStaticParam(&mClimbFinishTime_s, "ClimbFinishTime");
    getStaticParam(&mStandContactHeight_s, "StandContactHeight");
    getStaticParam(&mIsBreakContactTree_s, "IsBreakContactTree");
    getMapUnitParam(&mGolemWeakPointLocation_m, "GolemWeakPointLocation");
    getMapUnitParam(&mGolemSleepType_m, "GolemSleepType");
    getMapUnitParam(&mGolemWeakPointActor_m, "GolemWeakPointActor");
    getAITreeVariable(&mGolemClimbedTime_a, "GolemClimbedTime");
}

bool GolemRoot::handleMessage_(const ksys::Message& message) {
    if (msgType(message) == 0x3000003u) {
        forwardGolemLinkedMessage(rawPtr(mActor), message);
    } else if (msgType(message) == 0x3000004u) {
        forwardGolemLinkedMessage(rawPtr(mActor), message);
    }
    return botw::abi::call<bool>(0x025e85f0u, this, &message);
}

BOTW_EXPORT(0x0266068c, &GolemRoot::construct);
BOTW_EXPORT(0x02660ea0, &GolemRoot::init_);
BOTW_EXPORT(0x02661424, &GolemRoot::calc_);
BOTW_EXPORT(0x02661618, &GolemRoot::leave_);
BOTW_EXPORT(0x02661650, &GolemRoot::loadParams_);
BOTW_EXPORT(0x0266176c, &GolemRoot::handleMessage_);
BOTW_EXPORT(0x02661d58, &aiHandlePendingChildChange);

} // namespace uking::ai
