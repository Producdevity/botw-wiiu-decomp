#include "Game/Actor/AI/aiEnemyHorseRide.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x100ec050u>;
using EnemyTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x100ec0e8u>;

struct ActorLinkLocal {
    be<u8> acquired{};
    u8 pad0[3]{};
    be<u32> actor{};
    be<u8> flag{};
    u8 pad1[3]{};
};
BOTW_CHECK_SIZE(ActorLinkLocal, 0x0C);

struct Matrix34Raw {
    be<f32> m[12]{};
};
BOTW_CHECK_SIZE(Matrix34Raw, 0x30);

} // namespace

bool EnemyHorseRide::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x032dd818u, this, heap);
}

void EnemyHorseRide::leave_() {
    botw::abi::call<void>(0x032ddb44u, this);
    auto* actor = rawPtr(mActor);

    if (void* obj = virtualCall<void*>(actor, 0xE8u, 126)) {
        virtualCall<void>(obj, 0x1Cu, 11, &fieldAt<u8>(this, 0xA0));
        virtualCall<void>(obj, 0x1Cu, 11, &fieldAt<u8>(this, 0xB4));
        virtualCall<void>(obj, 0x1Cu, 11, &fieldAt<u8>(this, 0xC8));
    }

    botw::abi::call<void>(0x025b6978u, this);
    botw::abi::call<void>(0x02953a00u, actor);

    if (void* mover = virtualCall<void*>(actor, 0xE8u, 44)) {
        const auto& zero_vec = botw::global_at<sead::Vector3f, 0x10549dd0u>();
        const f32 zx = zero_vec.x;
        const f32 zy = zero_vec.y;
        const f32 zz = zero_vec.z;
        if (zx == zx && zy == zy && zz == zz) {
            void* lock = &fieldAt<u8>(mover, 0x198);
            botw::abi::call<void>(0x030bb668u, lock);
            fieldAt<be<f32>>(mover, 0x23C) = zy;
            fieldAt<be<f32>>(mover, 0x240) = zz;
            fieldAt<be<f32>>(mover, 0x238) = zx;
            botw::abi::call<void>(0x030bb69cu, lock);
        }
        botw::abi::call<void>(0x034715b4u, mover);
    }

    if (void* look = botw::abi::call<void*>(0x0294c4acu, actor)) {
        botw::abi::call<void>(0x0318ec58u, look);
        botw::abi::call<void>(0x0318eb90u, look);
    }

    if (void* enemy = dynamicCast<EnemyTypeNode>(rawPtr(mActor), 0xE8u)) {
        fieldAt<be<u32>>(enemy, 0xA0C) =
            static_cast<u32>(fieldAt<be<u32>>(enemy, 0xA0C)) & ~0x00002000u;
    }
}

bool EnemyHorseRide::handleMessage_(const ksys::Message* message) {
    if (*virtualCall<const be<u32>*>(message, 0x00u, 3) == 0x03000003u)
        virtualCall<void>(this, 0x0Cu, 33);
    return false;
}

bool EnemyHorseRide::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd20u, 0x1048bd24u, 0x100ec088u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bd18u, 0x1048bd1cu, 0x100ec040u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ec030u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ec020u>>(type);
}

BOTW_EXPORT(0x025b6420, &EnemyHorseRide::init_);
BOTW_EXPORT(0x025b6d08, &EnemyHorseRide::leave_);
BOTW_EXPORT(0x025b6f74, &EnemyHorseRide::handleMessage_);
BOTW_EXPORT(0x025b756c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025b75a8, &aiPostLeave);
BOTW_EXPORT(0x025b75b4, &EnemyHorseRide::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
