#include "Game/Actor/AI/aiDragonFireRoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using DragonActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867c4u, 0x104867c0u, 0x100e28f0u>;

struct DragonFireActorView {
    BOTW_PAD(0x0, 0x1804);
    be<u32> flags1804;
};
BOTW_CHECK_OFFSET(DragonFireActorView, flags1804, 0x1804);

struct DragonMgrView {
    BOTW_PAD(0x0, 0xd0);
    be<u32> stateD0;
};
BOTW_CHECK_OFFSET(DragonMgrView, stateD0, 0xd0);

} // namespace

bool DragonFireRoot::reenter_(ksys::act::ai::ActionBase* other) {
    if (botw::abi::call<u32>(0x02579840u, this, other, 1) == 0u)
        return false;
    if (auto* actor = reinterpret_cast<DragonFireActorView*>(
            dynamicCast<DragonActorTypeNode>(rawPtr(mActor), 0xe8u))) {
        if (auto* mgr = reinterpret_cast<DragonMgrView*>(
                rawPtr(botw::global_at<gptr<void>, 0x10463c60u>()))) {
            mgr->stateD0 = ((static_cast<u32>(actor->flags1804) & 0x10000000u) != 0u) ? 2u : 1u;
        }
    }
    return true;
}

void DragonFireRoot::leave_() { botw::abi::call<void>(0x0257a32cu, this); }

void DragonFireRoot::loadParams_() { botw::abi::call<void>(0x0257a494u, this); }

BOTW_EXPORT(0x0256e924, &DragonFireRoot::leave_);
BOTW_EXPORT(0x0256e9d4, &DragonFireRoot::reenter_);
BOTW_EXPORT(0x0256f3a0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0256f3dc, &aiPostLeave);

BOTW_EXPORT(0x0256e928, &DragonFireRoot::loadParams_);

} // namespace uking::ai
