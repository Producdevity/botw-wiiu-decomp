// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAirWallHorse.h"
#include "Game/Actor/actorHelpers.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct ShapeList {
    BOTW_PAD(0x00, 0x0c);
    sead::PtrArray<void> mShapes;

    void* getShape(s32 index) const {
        return static_cast<u32>(index) < static_cast<u32>(mShapes.size()) ? mShapes.at(index)
                                                                          : nullptr;
    }
};
BOTW_CHECK_OFFSET(ShapeList, mShapes, 0x0c);

void* castToBoxShape(void* shape) {
    constexpr u32 kTypeGuard = 0x10487348u;
    constexpr u32 kTypeInfo = 0x10487344u;
    constexpr u32 kTypeVtable = 0x10016438u;
    if (detail::readGlobal<u32>(kTypeGuard) == 0u) {
        detail::writeGlobal<u32>(kTypeGuard, 1u);
        detail::writeGlobal<u32>(kTypeInfo, kTypeVtable);
    }
    if (shape == nullptr ||
        detail::vcallAt<u32>(shape, 0x0c, 0x14, detail::globalPtr(kTypeInfo)) == 0u) {
        return nullptr;
    }
    return shape;
}

} // namespace

bool AirWallHorse::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487334u, 0x10487338u, 0x10016418u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10016408u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100163f8u>>(type);
}

void AirWallHorse::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    constexpr s32 kPhysicsBodies = 0x3a0;
    constexpr s32 kActorScale = 0x274;
    constexpr s32 kActorMtx = 0x1f8;
    auto* actor = detail::ptrOf(mActor);
    auto* bodies = detail::readPtr(actor, kPhysicsBodies);
    if (bodies == nullptr)
        return;
    const auto* shapes =
        botw::abi::call<const ShapeList*>(0x034bcbbcu, bodies, botw::abi::call<u32>(0x02c19614u));
    if (shapes == nullptr)
        return;
    const s32 num = shapes->mShapes.size();
    for (s32 i = 0; i < num; ++i) {
        if (auto* box = castToBoxShape(shapes->getShape(i))) {
            const auto& scale = *detail::fieldPtr<const sead::Vector3f>(actor, kActorScale);
            botw::GuestLocal<sead::Vector3f> size(scale.x * 2.0f, scale.y * 2.0f, scale.z * 2.0f);
            botw::abi::call<void>(0x03490d80u, box, size.ptr());
        }
    }
    botw::abi::call<void>(0x034bfe18u, bodies, detail::fieldPtr(actor, kActorMtx), 0, 0, 1.0f);
    botw::abi::call<void>(0x034c0a20u, bodies);
    botw::abi::call<void>(0x034c4060u, bodies, 0);
}

BOTW_EXPORT(0x020be4b8, &constructAction<AirWallHorse, 0x10016458u>);
BOTW_EXPORT(0x020be51c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020be7c8, &AirWallHorse::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020be578, &AirWallHorse::enter_);

} // namespace uking::action
