// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCameraEdit.h"

namespace uking::action {

bool CameraEdit::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fbf4u, 0x10490554u, 0x101b3890u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101b3880u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101b3870u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101b3860u>>(type);
}

BOTW_EXPORT(0x02b9ff2c, &CameraEdit::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ba0028, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
