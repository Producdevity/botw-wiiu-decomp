#include "Game/Actor/AI/aiGanonBeastWait.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void GanonBeastWait::leave_() {
    botw::GuestLocal<sead::Vector3f> pos;
    pos->x = 0.0f;
    pos->y = 0.0f;
    pos->z = 35.0f;
    botw::abi::call<void>(0x02950b10u, rawPtr(mActor), pos.ptr());
}

bool GanonBeastWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c0e4u, 0x1048c0e8u, 0x100fd340u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fd330u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fd320u>>(type);
}

BOTW_EXPORT(0x0263af4c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0263b3f4, &GanonBeastWait::leave_);
BOTW_EXPORT(0x0263b7f8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0263b834, &aiPostLeave);
BOTW_EXPORT(0x0263b840, &GanonBeastWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
