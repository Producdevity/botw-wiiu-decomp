// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiMasterSwordBase100EnemyRoot.h"

#include <cmath>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool MasterSwordBase100EnemyRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cc08u, 0x1048cc0cu, 0x10126598u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10126588u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10126578u>>(type);
}

bool MasterSwordBase100EnemyRoot::init_(sead::Heap* heap) { return true; }

void MasterSwordBase100EnemyRoot::calc_() {
    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    bool check = false;
    if (!aiIsCurrentChildRaw(this, rodataStr<0x101267ecu>(""))) {
        if (aiIsChildChangeable(child) || aiIsChildFinished(child)) {
            check = true;
        }
    }

    if (check) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x101267fcu>(""))) {
            const f32 timer = static_cast<f32>(fieldAt<be<f32>>(this, 0x50u));
            const f32 limit = static_cast<f32>(*rawPtr(mKillAttentionWaitFrame_s));
            if (timer < limit) {
                u8* world_mgr = rawPtr(botw::global_at<gptr<u8>, 0x1047c258u>());
                const u32 core_id = botw::abi::call<u32>(0x04005070u);
                const u32 slot =
                    static_cast<u32>(botw::global_ptr_at<be<u32>, 0x1054aba0u>()[core_id]);
                const u32 offset = 0xd8u + (slot < 3u ? slot * 4u : 0u);
                const f32 dt = static_cast<f32>(*rawPtr(fieldAt<gptr<be<f32>>>(world_mgr, offset)));
                const f32 scale = static_cast<f32>(botw::global_at<be<f32>, 0x101267e8u>());
                fieldAt<be<f32>>(this, 0x50u) = std::fmaf(dt, scale, timer);
                return;
            }
        } else {
            if (!aiIsCurrentChildRaw(this, rodataStr<0x101267f4u>(""))) {
                return;
            }
            if (botw::abi::call<u32>(0x02e14d98u, 0u) == 0u) {
                if (fieldAt<u8>(this, 0x40u) != 0u) {
                    botw::abi::call<void>(0x0275ed24u, this);
                }
                return;
            }
            botw::abi::call<void>(0x0275ec00u, this);
            return;
        }
    } else {
        if (!aiIsCurrentChildRaw(this, rodataStr<0x101267ecu>(""))) {
            return;
        }
        if (botw::abi::call<u32>(0x02e14d98u, 0u) != 0u) {
            botw::abi::call<void>(0x0275ec00u, this);
            return;
        }
    }

    botw::abi::call<void>(0x0275ec50u, this);
}

void MasterSwordBase100EnemyRoot::leave_() {}

void MasterSwordBase100EnemyRoot::loadParams_() {
    getStaticParam(&mKillAttentionWaitFrame_s, "KillAttentionWaitFrame");
}

BOTW_EXPORT(0x0275f7c4, &MasterSwordBase100EnemyRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0275ebf8, &MasterSwordBase100EnemyRoot::init_);
BOTW_EXPORT(0x0275ed94, &MasterSwordBase100EnemyRoot::calc_);
BOTW_EXPORT(0x0275ef90, &MasterSwordBase100EnemyRoot::leave_);
BOTW_EXPORT(0x0275ef94, &MasterSwordBase100EnemyRoot::loadParams_);

} // namespace uking::ai
