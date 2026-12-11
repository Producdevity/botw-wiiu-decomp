#include "Game/Actor/AI/aiDeadlyBlowWeaponRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct DeadlyBlowEffectMgrView {
    BOTW_PAD(0x00, 0x175c4);
    gptr<void> mSubMgr{};
};
BOTW_CHECK_OFFSET(DeadlyBlowEffectMgrView, mSubMgr, 0x175c4);

void releaseEffect(gptr<void>& slot) {
    if (void* eff = rawPtr(slot)) {
        if (auto* mgr = rawPtr(botw::global_at<gptr<DeadlyBlowEffectMgrView>, 0x1046d3acu>())) {
            if (void* sub = rawPtr(mgr->mSubMgr)) {
                botw::abi::call<void>(0x031e28f0u, sub, eff);
                slot = nullptr;
            }
        }
    }
}

} // namespace

bool DeadlyBlowWeaponRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0327a894u, this, heap);
}

void DeadlyBlowWeaponRoot::leave_() {
    botw::abi::call<void>(0x0327d844u, this);
    releaseEffect(mEffect0);
    releaseEffect(mEffect1);
}

bool DeadlyBlowWeaponRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b940u, 0x1048b944u, 0x100df080u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b520u, 0x1048b524u, 0x100df070u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100df060u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100df050u>>(type);
}

void DeadlyBlowWeaponRoot::loadParams_() { botw::abi::call<void>(0x0327d848u, this); }

BOTW_EXPORT(0x0255ce98, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0327a840u>);
BOTW_EXPORT(0x0255ceec, &DeadlyBlowWeaponRoot::init_);
BOTW_EXPORT(0x0255d96c, &DeadlyBlowWeaponRoot::leave_);
BOTW_EXPORT(0x0255e7a8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0255e7e4, &aiPostLeave);
BOTW_EXPORT(0x0255e80c, &DeadlyBlowWeaponRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0255dd30, &DeadlyBlowWeaponRoot::loadParams_);

} // namespace uking::ai
