#include "Game/Actor/AI/aiMagneShaftRoot.h"

#include <array>

#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct ShaftConstraintArg {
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
BOTW_CHECK_SIZE(ShaftConstraintArg, 0x78);

} // namespace

bool MagneShaftRoot::init_(sead::Heap* heap) {
    if (botw::abi::call<u32>(0x027594b8u, this, heap) == 0u)
        return false;

    auto* actor = rawPtr(mActor);
    if (!actor)
        return true;

    void* sensor = botw::abi::call<void*>(0x037a7f44u, actor, rodataStr<0x101254ecu>("Entity"),
                                          rodataStr<0x101254e0u>("Body"));
    if (!sensor)
        return true;

    auto* body = rawPtr(actorView(actor)->mFieldF4);
    if (!body)
        return true;

    botw::GuestLocal<ShaftConstraintArg> arg{};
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

void MagneShaftRoot::loadParams_() { botw::abi::call<void>(0x027594c8u, this); }

BOTW_EXPORT(0x02758e20, &MagneShaftRoot::init_);
BOTW_EXPORT(0x02759278, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027592b4, &aiPostLeave);

BOTW_EXPORT(0x027590fc, &MagneShaftRoot::loadParams_);

} // namespace uking::ai
