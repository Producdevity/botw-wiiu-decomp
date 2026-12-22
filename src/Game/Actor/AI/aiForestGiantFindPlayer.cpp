#include "Game/Actor/AI/aiForestGiantFindPlayer.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using BaseActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x100f8df4u>;

struct GiantActorRef {
    u8 mFlag0{};
    u8 mPad1[3]{};
    be<u32> mVal4{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(GiantActorRef, 0x0c);

} // namespace

void ForestGiantFindPlayer::calc_() {
    botw::abi::call<void>(0x0265302cu, this);

    botw::GuestLocal<GiantActorRef> ref{};
    void* actor = rawPtr(mActor);
    void* link = virtualCall<void*>(actor, 0xe8u, 97u);
    if (botw::abi::call<u32>(0x0378da88u, link) != 0u) {
        const s32 link_idx = static_cast<s32>(fieldAt<be<s32>>(link, 4u));
        if (link_idx == -1) {
            botw::abi::call<void*>(0x031f9dc0u, ref.ptr(), static_cast<void*>(nullptr));
        } else {
            void* mgr = rawPtr(fieldAt<gptr<void>>(link, 0u));
            void* lock = botw::abi::call<void*>(0x0378d87cu, mgr);
            const u8 flag = fieldAt<u8>(link, 8u);
            void* raw_target = botw::abi::call<void*>(0x0378d8dcu, mgr, link_idx, flag);
            if (raw_target != nullptr) {
                void* casted = dynamicCast<BaseActorTypeNode>(raw_target, 0xe8u);
                botw::abi::call<void*>(0x031f9dc0u, ref.ptr(), casted);
            }
            if (lock != nullptr) {
                botw::abi::call<void>(0x030bb69cu, lock);
            }
        }
    }

    if (static_cast<u32>(ref->mVal4) != 0u && botw::abi::call<u32>(0x030e46b0u, ref.ptr()) != 0u) {
        botw::abi::call<void>(0x0294d96cu, rawPtr(mActor), botw::global_ptr_at<u8, 0x10549dd0u>(),
                              0u, 0u, 0u, 0u, 0u);
    }
    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
}

void ForestGiantFindPlayer::leave_() { botw::abi::call<void>(0x02653030u, this); }

void ForestGiantFindPlayer::loadParams_() { botw::abi::call<void>(0x02653034u, this); }

BOTW_EXPORT(0x0261fff0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02652fd0u>);
BOTW_EXPORT(0x026200a0, &ForestGiantFindPlayer::calc_);
BOTW_EXPORT(0x02620210, &ForestGiantFindPlayer::leave_);
BOTW_EXPORT(0x0262048c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026204c8, &aiPostLeave);

BOTW_EXPORT(0x02620214, &ForestGiantFindPlayer::loadParams_);

} // namespace uking::ai
