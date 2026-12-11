#include "Game/Actor/AI/aiDgnObj_DLC_CW_WithEntityBody00.h"

#include <array>

#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct EntityConstraintArg {
    gptr<void> bodyA{};
    gptr<void> bodyB{};
    be<u32> field8{};
    be<u8> flagC{};
    be<u8> flagD{};
    u8 padE[2]{};
    be<f32> radius{};
    be<u8> flag14{};
    u8 pad15[3]{};
    std::array<be<u32>, 12> matA{};
    std::array<be<u32>, 12> matB{};
};
BOTW_CHECK_SIZE(EntityConstraintArg, 0x78);

} // namespace

bool DgnObj_DLC_CW_WithEntityBody00::init_(sead::Heap* heap) {
    if (botw::abi::call<u32>(0x0255fb3cu, this, heap) == 0u)
        return false;

    auto* actor = rawPtr(mActor);
    if (!actor)
        return true;

    void* sensor = botw::abi::call<void*>(0x037a7f44u, actor, rodataStr<0x100e00c0u>("Entity"),
                                          rodataStr<0x100e00b4u>("Body"));
    if (!sensor)
        return true;

    auto* body = rawPtr(actorView(actor)->mFieldF4);
    if (!body)
        return true;

    botw::GuestLocal<EntityConstraintArg> arg{};
    arg.ptr()->bodyA = body;
    arg.ptr()->bodyB = sensor;
    arg.ptr()->field8 = 0u;
    arg.ptr()->flagC = 1u;
    arg.ptr()->flagD = 0u;
    arg.ptr()->radius = 10.0f;
    arg.ptr()->flag14 = 1u;
    const auto& ident = botw::global_at<std::array<be<u32>, 12>, 0x10549864u>();
    arg.ptr()->matA = ident;
    arg.ptr()->matB = ident;
    mConstraint = botw::abi::call<void*>(0x0345c924u, arg.ptr(), heap);
    return true;
}

bool DgnObj_DLC_CW_WithEntityBody00::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b9d8u, 0x1048b9dcu, 0x100e0090u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b9a0u, 0x1048b9a4u, 0x100e0080u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e0070u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e0060u>>(type);
}

void DgnObj_DLC_CW_WithEntityBody00::loadParams_() { botw::abi::call<void>(0x02560414u, this); }

BOTW_EXPORT(0x02561574, &DgnObj_DLC_CW_WithEntityBody00::init_);
BOTW_EXPORT(0x02561894, &DgnObj_DLC_CW_WithEntityBody00::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025619dc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02561a18, &aiPostLeave);
BOTW_EXPORT(0x02561850, &DgnObj_DLC_CW_WithEntityBody00::loadParams_);

} // namespace uking::ai
