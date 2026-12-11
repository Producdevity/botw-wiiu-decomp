// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLastAttackerSpecialActionSelect.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

#include <cstring>

namespace uking::ai {

namespace {

struct LastAttackerLinkView {
    gptr<void> mMgr;
    be<s32> mId;
    u8 mFlag;
    u8 mPad[3];
};
BOTW_CHECK_SIZE(LastAttackerLinkView, 0xc);

struct LastAttackerEnemyView {
    BOTW_PAD(0x0, 0x998);
    LastAttackerLinkView mLastAttacker;
};
BOTW_CHECK_OFFSET(LastAttackerEnemyView, mLastAttacker, 0x998);

struct LastAttackerRef {
    u8 mAcquired{};
    u8 mPad0[3]{};
    be<u32> mActor{};
    u8 mFlag{};
    u8 mPad1[3]{};
};
BOTW_CHECK_SIZE(LastAttackerRef, 0xc);

u8 readRawBool(const be<bool>* ptr) {
    u8 v = 0u;
    std::memcpy(&v, ptr, sizeof(v));
    return v;
}

} // namespace

void LastAttackerSpecialActionSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    using EnemyType = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x1011c018u>;
    auto* enemy =
        reinterpret_cast<LastAttackerEnemyView*>(dynamicCast<EnemyType>(rawPtr(mActor), 0xe8u));
    if (enemy != nullptr) {
        if (botw::abi::call<s32>(0x02b75828u, rawPtr(mActor), &enemy->mLastAttacker) != 0) {
            aiChangeChildRaw(this, rodataStr<0x1011c028u>("Special"), params);
            return;
        }
        if (readRawBool(mIsAngerActorSpecial_s) != 0u) {
            botw::GuestLocal<LastAttackerRef> ref;
            ref->mActor = 0u;
            ref->mAcquired = 0u;
            ref->mFlag = 0u;
            if (static_cast<s32>(enemy->mLastAttacker.mId) != -1) {
                void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(enemy->mLastAttacker.mMgr));
                if (void* targetRaw = botw::abi::call<void*>(
                        0x0378d8dcu, rawPtr(enemy->mLastAttacker.mMgr),
                        static_cast<s32>(enemy->mLastAttacker.mId), enemy->mLastAttacker.mFlag);
                    targetRaw != nullptr) {
                    using ActorType =
                        sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1011bfe8u>;
                    void* target = dynamicCast<ActorType>(targetRaw, 0xe8u);
                    botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
                }
                if (lock != nullptr)
                    botw::abi::call<void>(0x030bb69cu, lock);
            } else {
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), static_cast<void*>(nullptr));
            }

            const char* child = rodataStr<0x1011c038u>("Normal");
            if (botw::abi::call<s32>(0x02020c38u, ref.ptr(), 64) != 0)
                child = rodataStr<0x1011c028u>("Special");
            aiChangeChildRaw(this, child, params);
            botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2);
            return;
        }
    }

    aiChangeChildRaw(this, rodataStr<0x1011c038u>("Normal"), params);
}

bool LastAttackerSpecialActionSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c894u, 0x1048c898u, 0x1011bfd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011bfc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011bfb8u>>(type);
}

bool LastAttackerSpecialActionSelect::init_(sead::Heap* heap) { return true; }

void LastAttackerSpecialActionSelect::leave_() {}

void LastAttackerSpecialActionSelect::loadParams_() {
    getStaticParam(&mIsAngerActorSpecial_s, "IsAngerActorSpecial");
}

bool LastAttackerSpecialActionSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool LastAttackerSpecialActionSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x02716c4c, &LastAttackerSpecialActionSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027166f8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0271674c, &LastAttackerSpecialActionSelect::init_);
BOTW_EXPORT(0x02716754, &LastAttackerSpecialActionSelect::enter_);
BOTW_EXPORT(0x02716964, &LastAttackerSpecialActionSelect::leave_);
BOTW_EXPORT(0x02716968, &LastAttackerSpecialActionSelect::loadParams_);

BOTW_EXPORT(0x02716d08, &LastAttackerSpecialActionSelect::isFinished);
BOTW_EXPORT(0x02716d44, &LastAttackerSpecialActionSelect::isFailed);

BOTW_EXPORT(0x0271668c, (&constructAiZero<LastAttackerSpecialActionSelect, kAiCtor, 0x1011c070u>));

} // namespace uking::ai
