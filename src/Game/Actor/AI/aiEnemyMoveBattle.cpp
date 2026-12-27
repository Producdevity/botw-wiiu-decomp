// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyMoveBattle.h"

#include <cstring>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

inline void copyVec3Bits(sead::Vector3f* dst, const sead::Vector3f* src) {
    std::memcpy(&dst->x, &src->x, sizeof(dst->x));
    std::memcpy(&dst->y, &src->y, sizeof(dst->y));
    std::memcpy(&dst->z, &src->z, sizeof(dst->z));
}

template <u32 GuestAddr> inline void copyGlobalWordBits(be<f32>& dst) {
    const be<u32> raw = botw::global_at<be<u32>, GuestAddr>();
    std::memcpy(&dst, &raw, sizeof(dst));
}

inline bool isCurrentChildKey(const ksys::act::ai::Ai* self, u32 key_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    return botw::abi::call<u32>(0x037b82e8u, self, key.ptr()) != 0u;
}

inline void setTargetPosParam(ksys::act::ai::ActionBase* child, void* value) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x100ecdbcu));
    botw::GuestLocal<ksys::act::ai::GhsPmf> pmf(ksys::act::ai::GhsPmf{0, -1, 0x025bd708u});
    child->setDynamicParamImpl<0x025bda54u>(value, key.ptr(), pmf.ptr());
}

} // namespace

void EnemyMoveBattle::calc_() {
    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    if (child->callVirtual<u32>(0x2cu) != 0u || child->callVirtual<u32>(0x24u) != 0u) {
        if (isCurrentChildKey(this, 0x100ecdc8u)) {
            if (vcallGetCurrentChild()->callVirtual<u32>(0x24u) != 0u) {
                setFailed();
                return;
            }
            botw::abi::call<void>(0x025bc820u, this, rawPtr(mTargetPos_d));
            return;
        }
        if (isCurrentChildKey(this, 0x100ecdd8u)) {
            if (vcallGetCurrentChild()->callVirtual<u32>(0x24u) != 0u) {
                setFailed();
                return;
            }
            setFinished();
            return;
        }
        if (isCurrentChildKey(this, 0x100ecdacu)) {
            if (vcallGetCurrentChild()->callVirtual<u32>(0x24u) != 0u) {
                setFailed();
                return;
            }
            if (botw::abi::call<u32>(0x025bc480u, this, nullptr) != 0u) {
                vcallSelf<void, 0x134u>(this);
                return;
            }
            botw::abi::call<void>(0x025bc928u, this);
            return;
        }
        if (isCurrentChildKey(this, 0x100ecdb4u)) {
            if (botw::abi::call<u32>(0x025bc480u, this, nullptr) != 0u) {
                setFinished();
                return;
            }
            vcallSelf<void, 0x134u>(this);
            return;
        }
    } else if (vcallGetCurrentChild()->callVirtual<u32>(0x34u) != 0u) {
        if (isCurrentChildKey(this, 0x100ecdc8u)) {
            const f32 move_dist_thresh = static_cast<f32>(botw::global_at<be<f32>, 0x100ecd48u>());
            botw::GuestLocal<sead::Vector3f> out_pos;
            u32 found = 0u;
            if (static_cast<f32>(*rawPtr(mMoveDist_s)) > move_dist_thresh)
                found = botw::abi::call<u32>(0x025bc480u, this, out_pos.ptr());
            else
                found = botw::abi::call<u32>(0x025bc480u, this, nullptr);

            botw::GuestLocal<sead::Vector3f> pos;
            copyVec3Bits(pos.ptr(), rawPtr(mTargetPos_d));
            void* actor = rawPtr(mActor);
            if (found != 0u) {
                botw::abi::call<void>(0x0295067cu, pos.ptr(), actor);
            } else {
                const auto* actor_pos = botw::abi::call<const sead::Vector3f*>(0x0294ecd8u, actor);
                copyVec3Bits(pos.ptr(), actor_pos);
            }
            botw::abi::call<void>(0x029505e4u, rawPtr(mActor), pos.ptr());

            ksys::act::ai::ActionBase* cur_child = vcallGetCurrentChild();
            void* target_val = botw::abi::call<void*>(0x0294e940u, rawPtr(mActor));
            setTargetPosParam(cur_child, target_val);

            if (vcallSelf<u32, 0x13cu>(this) != 0u) {
                if (found == 0u || !(static_cast<f32>(*rawPtr(mMoveDist_s)) > move_dist_thresh)) {
                    vcallSelf<void, 0x134u>(this);
                    return;
                }
                botw::GuestLocal<sead::Vector3f> adjusted_pos;
                botw::abi::call<void>(0x025bc9d8u, this, adjusted_pos.ptr(), out_pos.ptr());
                botw::abi::call<void>(0x025bc820u, this, adjusted_pos.ptr());
                return;
            }
        } else if (isCurrentChildKey(this, 0x100ecdacu)) {
            botw::GuestLocal<sead::Vector3f> pos;
            copyVec3Bits(pos.ptr(), rawPtr(mTargetPos_d));
            const u32 found = botw::abi::call<u32>(0x025bc480u, this, nullptr);
            if (found != 0u) {
                botw::abi::call<void>(0x0295067cu, pos.ptr(), rawPtr(mActor));
                copyGlobalWordBits<0x100ecd78u>(mTimer64.mField04);
                copyGlobalWordBits<0x100ecd4cu>(mTimer64.mField08);
                copyGlobalWordBits<0x100ecd78u>(mTimer64.mValue);
                botw::abi::call<void>(0x029505e4u, rawPtr(mActor), pos.ptr());
            } else {
                botw::abi::call<void>(0x037924b4u, &mTimer64);
                const auto* actor_pos =
                    botw::abi::call<const sead::Vector3f*>(0x0294ecd8u, rawPtr(mActor));
                copyVec3Bits(pos.ptr(), actor_pos);
                botw::abi::call<void>(0x029505e4u, rawPtr(mActor), pos.ptr());
            }

            const f32 timer_thresh = static_cast<f32>(botw::global_at<be<f32>, 0x100ecda8u>());
            if (!(static_cast<f32>(mTimer64.mValue) > timer_thresh)) {
                vcallSelf<void, 0x134u>(this);
                return;
            }
            botw::abi::call<void>(0x037924b4u, &mTimer58);
            if (!(static_cast<f32>(mTimer58.mValue) > timer_thresh)) {
                setFailed();
                return;
            }
        }
    }

    if (isCurrentChildKey(this, 0x100ecdd8u)) {
        const auto* actor_pos = botw::abi::call<const sead::Vector3f*>(0x0294ecd8u, rawPtr(mActor));
        botw::GuestLocal<sead::Vector3f> pos;
        copyVec3Bits(pos.ptr(), actor_pos);
        botw::abi::call<void>(0x029505e4u, rawPtr(mActor), pos.ptr());

        ksys::act::ai::ActionBase* cur_child = vcallGetCurrentChild();
        void* target_val = botw::abi::call<void*>(0x0294e940u, rawPtr(mActor));
        setTargetPosParam(cur_child, target_val);
    }
}

void EnemyMoveBattle::loadParams_() {
    botw::abi::call<void>(0x025964c4u, this); // uking::ai::EnemyBattle::loadParams_
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mLimitMoveTime_s, "LimitMoveTime");
    getStaticParam(&mMoveDist_s, "MoveDist");
}

bool EnemyMoveBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd58u, 0x1048bd54u, 0x100ecd28u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x100ecd08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100eccf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ecce8u>>(type);
}

bool EnemyMoveBattle::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x025bcc38, &EnemyMoveBattle::calc_);
BOTW_EXPORT(0x025bd4dc, &EnemyMoveBattle::loadParams_);

BOTW_EXPORT(0x025bc344, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025bdba0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025bdc28, &EnemyMoveBattle::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025bdd24, &EnemyMoveBattle::isChangeable);

} // namespace uking::ai
