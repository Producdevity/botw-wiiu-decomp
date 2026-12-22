#include "Game/Actor/AI/aiDgnObj_DLC_SliderBlock.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool DgnObj_DLC_SliderBlock::handleMessage_(const ksys::Message* message) {
    if (message != nullptr && msgType(*message) == 0x03000003u) {
        if (void* rigid = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0xf4u))) {
#if BOTW_GUEST_LAYOUT
            const f32 val = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x100e068cu));
#else
            const f32 val = 0.0f;
#endif
            botw::abi::call<void>(0x0348c418u, rigid, val);
            botw::abi::call<void>(0x0348c4a0u, rigid, val);
        }
    }
    return false;
}

bool DgnObj_DLC_SliderBlock::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ba00u, 0x1048ba04u, 0x100e0678u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e0668u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e0658u>>(type);
}

BOTW_EXPORT(0x025631a4, &DgnObj_DLC_SliderBlock::handleMessage_);
BOTW_EXPORT(0x02563288, &DgnObj_DLC_SliderBlock::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02563380, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025633bc, &aiPostLeave);

} // namespace uking::ai
