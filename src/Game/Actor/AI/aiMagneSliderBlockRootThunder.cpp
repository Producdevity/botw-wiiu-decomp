#include "Game/Actor/AI/aiMagneSliderBlockRootThunder.h"

#include <array>

#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct SensorSub64View {
    BOTW_PAD(0x0, 0x3c);
    gptr<void> field3c;
};
BOTW_CHECK_OFFSET(SensorSub64View, field3c, 0x3c);

struct SensorView {
    BOTW_PAD(0x0, 0x64);
    gptr<SensorSub64View> sub64;
};
BOTW_CHECK_OFFSET(SensorView, sub64, 0x64);

struct SliderConstraintArg {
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
BOTW_CHECK_SIZE(SliderConstraintArg, 0x78);

} // namespace

bool MagneSliderBlockRootThunder::init_(sead::Heap* heap) {
    if (botw::abi::call<u32>(0x027594b8u, this, heap) == 0u)
        return false;

    auto* actor = rawPtr(mActor);
    if (!actor)
        return true;

    auto* sensor = botw::abi::call<SensorView*>(
        0x037a7f44u, actor, rodataStr<0x1012598cu>("Entity"), rodataStr<0x10125984u>("Body"));
    if (!sensor)
        return true;

    if (auto* sub64 = rawPtr(sensor->sub64))
        sub64->field3c = &mSub68;

    auto* body = rawPtr(actorView(actor)->mFieldF4);
    if (!body)
        return true;

    botw::GuestLocal<SliderConstraintArg> arg{};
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

void MagneSliderBlockRootThunder::loadParams_() { botw::abi::call<void>(0x027594c8u, this); }

BOTW_EXPORT(0x02759c0c, &MagneSliderBlockRootThunder::init_);
BOTW_EXPORT(0x0275a0a4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0275a0e0, &aiPostLeave);

BOTW_EXPORT(0x02759f2c, &MagneSliderBlockRootThunder::loadParams_);

} // namespace uking::ai
