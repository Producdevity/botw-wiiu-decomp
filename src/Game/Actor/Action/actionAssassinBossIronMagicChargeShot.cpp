// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAssassinBossIronMagicChargeShot.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct FixedString32 {
    be<u32> string_top;
    be<u32> vtable;
    be<s32> buffer_size;
    u8 buffer[32];
};

bool isAssassinBossActor(void* actor) {
    if (detail::readGlobal<u32>(0x104867bcu) == 0u) {
        detail::writeGlobal<u32>(0x104867bcu, 1u);
        detail::writeGlobal<u32>(0x104867b8u, 0x1001e3c0u);
    }
    return actor != nullptr &&
           detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104867b8u)) != 0u;
}

void initFixedString32(FixedString32* name) {
    detail::writePtr(name, 0x0, detail::fieldPtr(name, 0x0c));
    name->vtable = 0x10263950u;
    name->buffer_size = 32;
    botw::abi::call<void>(0x030b0fbcu, name);
    detail::writeField<u8>(detail::readPtr(name, 0x0), 0x0, detail::readGlobal<u8>(0x10263a00u));
    name->vtable = 0x1001e318u;
}

void* resolveHeap(sead::Heap* heap) {
    if (heap != nullptr)
        return heap;
    return botw::abi::call<void*>(0x030aa1acu, detail::readGlobalPtr(0x1046c8b0u));
}

struct Vec3Bits {
    u32 x;
    u32 y;
    u32 z;
};

// Bits of sead::Vector3f::zero.
Vec3Bits readZeroVec3() {
    return {detail::readGlobal<u32>(0x10549dd0u), detail::readGlobal<u32>(0x10549dd4u),
            detail::readGlobal<u32>(0x10549dd8u)};
}

// The attack type and the velocity are functions, because the charge and the shot do not read them
// at the same time.
template <typename GetAttackType, typename GetVelocity>
void dispatchIronBall(AssassinBossIronMagicChargeShot* self,
                      const sead::Buffer<AssassinBossIronMagicChargeShot::IronBallSlot>& iron_balls,
                      void* actor, FixedString32* name, u32 index, GetAttackType get_attack_type,
                      GetVelocity get_velocity, u32 is_level2) {
    detail::vcallAt<void>(detail::fieldPtr(self, 0x1c), 0x4, 0x1c);
    botw::abi::call<void>(0x030b0e10u, name, detail::globalPtr(0x1001e3e8u),
                          detail::readPtr(self, 0x1c), index);
    const u32 link_target = botw::abi::call<u32>(0x031271f0u, detail::fieldPtr(actor, 0xbf0), name);

    auto* buf = detail::ptrOf(iron_balls.mBuffer);
    void* elem = iron_balls.isRangeValid(index) ? (buf + index) : buf;

    void* base_actor = detail::ptrOf(self->mActor);
    const u32 pos_x = detail::readField<u32>(base_actor, 0x204);
    const u32 pos_y = detail::readField<u32>(base_actor, 0x214);
    const u32 pos_z = detail::readField<u32>(base_actor, 0x224);
    const u32 attack_type = get_attack_type();

    while (detail::readField<u32>(elem, 0x58) == 1u) {
    }
    while (detail::readField<u32>(elem, 0x58) != 0u) {
    }
    detail::writeField<u32>(elem, 0x58, 1u);

    botw::abi::call<void>(0x0378dce8u, detail::fieldPtr(elem, 0x10), base_actor, 0u);
    botw::abi::call<void>(0x0378dc60u, detail::fieldPtr(elem, 0x1c),
                          detail::fieldPtr(actor, 0x844));

    const Vec3Bits velocity = get_velocity();
    detail::writeField<u32>(elem, 0x4c, 0u);
    detail::writeField<u32>(elem, 0x28, pos_x);
    detail::writeField<u32>(elem, 0x2c, pos_y);
    detail::writeField<u32>(elem, 0x30, pos_z);
    detail::writeField<u32>(elem, 0x50, attack_type);
    detail::writeField<u32>(elem, 0x34, velocity.x);
    detail::writeField<u32>(elem, 0x38, velocity.y);
    detail::writeField<u32>(elem, 0x3c, velocity.z);
    detail::writeField<u32>(elem, 0x40, pos_x);
    detail::writeField<u32>(elem, 0x44, pos_y);
    detail::writeField<u32>(elem, 0x54, is_level2);
    detail::writeField<u32>(elem, 0x48, pos_z);

    botw::abi::call<void>(0x02022594u);
    while (detail::readField<u32>(elem, 0x58) != 1u) {
    }
    detail::writeField<u32>(elem, 0x58, 0u);

    auto* buf_after = detail::ptrOf(iron_balls.mBuffer);
    void* elem_after = iron_balls.isRangeValid(index) ? (buf_after + index) : buf_after;
    botw::abi::call<u32>(0x02b38a6cu, elem_after, link_target, 1u);
}

} // namespace

void AssassinBossIronMagicChargeShot::destroy(AssassinBossIronMagicChargeShot* self, u32 flags) {
    if (self == nullptr)
        return;

    detail::writeField<u32>(self, 0x0c, 0x1001e448u);

    void* actor = detail::ptrOf(self->mActor);
    if (isAssassinBossActor(actor)) {
        botw::GuestLocal<FixedString32> name;
        initFixedString32(&*name);

        for (s32 i = 0; i < detail::readField<s32>(detail::ptrOf(self->mIronBallNum_s), 0x0); ++i) {
            detail::vcallAt<void>(detail::fieldPtr(self, 0x1c), 0x4, 0x1c);
            botw::abi::call<void>(0x030b0e10u, &*name, detail::globalPtr(0x1001e3d0u),
                                  detail::readPtr(self, 0x1c), i);
            botw::abi::call<void>(0x03126cb0u, detail::fieldPtr(actor, 0xbf0), &*name);
        }
    }

    void* elem_buf = detail::readPtr(self, 0x28);
    if (elem_buf != nullptr) {
        s32 count = detail::readField<s32>(self, 0x24);
        for (s32 i = 0; i < count; ++i) {
            void* elem = detail::fieldPtr(elem_buf, i * 92);
            detail::vcallAt<void>(elem, 0x0c, 0x0c, 2u);
            count = detail::readField<s32>(self, 0x24);
            elem_buf = detail::readPtr(self, 0x28);
        }
        void* heap = botw::abi::call<void*>(0x030a9eb8u, detail::readGlobalPtr(0x1046c8b0u),
                                            detail::readPtr(self, 0x28));
        detail::vcallAt<void>(heap, 0x0c, 0x3c, detail::readPtr(self, 0x28));
        detail::writeField<u32>(self, 0x24, 0u);
        detail::writePtr(self, 0x28, nullptr);
    }

    if (detail::readPtr(self, 0x30) != nullptr) {
        void* heap = botw::abi::call<void*>(0x030a9eb8u, detail::readGlobalPtr(0x1046c8b0u),
                                            detail::readPtr(self, 0x30));
        detail::vcallAt<void>(heap, 0x0c, 0x3c, detail::readPtr(self, 0x30));
        detail::writeField<u32>(self, 0x2c, 0u);
        detail::writePtr(self, 0x30, nullptr);
    }

    botw::abi::call<void>(0x030eb73cu, detail::fieldPtr(self, 0x4), 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
}

bool AssassinBossIronMagicChargeShot::init_(sead::Heap* heap) {
    s32 iron_ball_num = detail::readField<s32>(detail::ptrOf(mIronBallNum_s), 0x0);
    if (iron_ball_num > 0) {
        void* alloc_heap = resolveHeap(heap);
        void* buf = detail::vcallAt<void*>(alloc_heap, 0x0c, 0x34,
                                           static_cast<u32>(iron_ball_num) * 0x5cu, 4u);
        if (buf != nullptr) {
            const s32 count = iron_ball_num > 0 ? iron_ball_num : 1;
            for (s32 i = 0; i < count; ++i) {
                void* elem = detail::fieldPtr(buf, i * 92);
                detail::writeField<u32>(elem, 0x00, 0u);
                detail::writeField<u8>(elem, 0x08, 0u);
                detail::writeField<u32>(elem, 0x0c, 0x1001e360u);
                detail::writeField<u32>(elem, 0x04, 0x08000037u);
                detail::writeField<u32>(elem, 0x0c, 0x1001e378u);

                void* sub = detail::fieldPtr(elem, 0x10);
                botw::abi::call<void>(0x0378dca0u, detail::fieldPtr(sub, 0x00));
                botw::abi::call<void>(0x0378dca0u, detail::fieldPtr(sub, 0x0c));
                detail::writeField<u32>(sub, 0x18, detail::readGlobal<u32>(0x10549dd0u));
                detail::writeField<u32>(sub, 0x1c, detail::readGlobal<u32>(0x10549dd4u));
                detail::writeField<u32>(sub, 0x20, detail::readGlobal<u32>(0x10549dd8u));
                detail::writeField<u32>(sub, 0x40, 0u);
                detail::writeField<u32>(sub, 0x44, 0u);
                detail::writeField<u32>(sub, 0x3c, 0u);
                detail::writeField<u32>(sub, 0x48, 0u);
            }
            mIronBalls.mSize = iron_ball_num;
            mIronBalls.mBuffer = static_cast<IronBallSlot*>(buf);
        }
    }
    if (detail::ptrOf(mIronBalls.mBuffer) == nullptr)
        return false;

    iron_ball_num = detail::readField<s32>(detail::ptrOf(mIronBallNum_s), 0x0);
    if (iron_ball_num > 0) {
        void* alloc_heap = resolveHeap(heap);
        void* buf =
            detail::vcallAt<void*>(alloc_heap, 0x0c, 0x34, static_cast<u32>(iron_ball_num), 4u);
        if (buf != nullptr) {
            mSpawnedFlags.mSize = iron_ball_num;
            mSpawnedFlags.mBuffer = static_cast<be<u8>*>(buf);
        }
    }
    if (detail::ptrOf(mSpawnedFlags.mBuffer) == nullptr)
        return false;

    void* actor = detail::ptrOf(mActor);
    if (isAssassinBossActor(actor)) {
        botw::GuestLocal<FixedString32> name;
        initFixedString32(&*name);

        for (s32 i = 0; i < detail::readField<s32>(detail::ptrOf(mIronBallNum_s), 0x0); ++i) {
            detail::vcallAt<void>(detail::fieldPtr(this, 0x1c), 0x4, 0x1c);
            botw::abi::call<void>(0x030b0e10u, &*name, detail::globalPtr(0x1001e3d8u),
                                  detail::readPtr(this, 0x1c), i);
            botw::abi::call<u32>(0x03126af4u, detail::fieldPtr(actor, 0xbf0), &*name, heap);
        }
    }

    for (s32 i = 0; i < detail::readField<s32>(detail::ptrOf(mIronBallNum_s), 0x0); ++i) {
        IronBallSlot& slot = mIronBalls[static_cast<u32>(i)];
#if BOTW_GUEST_LAYOUT
        detail::writeField<u32>(&slot, 0x0, mActor.raw() + 0x3d4u);
#else
        detail::writeField<u32>(&slot, 0x0, 0x3d4u);
#endif
    }
    return true;
}

void AssassinBossIronMagicChargeShot::calc_() {
    void* actor = detail::ptrOf(mActor);
    const auto* cur_life_ptr = detail::vcallAt<const be<s32>*>(actor, 0xe8, 0x2bc);
    const s32 cur_life = cur_life_ptr != nullptr ? static_cast<s32>(*cur_life_ptr) : 1;
    const f32 cur_life_f = static_cast<f32>(static_cast<f64>(cur_life));

    const s32 max_life = detail::vcallAt<s32>(detail::ptrOf(mActor), 0xe8, 0xf4);
    const f32 max_life_f = static_cast<f32>(static_cast<f64>(max_life));
    const f32 ratio = detail::readField<f32>(detail::ptrOf(mLevel2AttackLifeRatio_s), 0x0);
    const u32 is_level2 = !(cur_life_f > max_life_f * ratio) ? 1u : 0u;

    void* as_ctrl = detail::readPtr(detail::ptrOf(mActor), 0x394);

    const auto& is_event_active = botw::global_at<ksys::act::ai::GhsPmf, 0x1001e2c0u>();
    botw::GuestLocal<ksys::act::ai::GhsPmf> charge_check(is_event_active);
    if (botw::abi::call<u32>(0x0370f324u, as_ctrl, 0x37u, 0u, 0u, 0u, charge_check.ptr(), 1u) !=
        0u) {
        void* boss = detail::ptrOf(mActor);
        if (isAssassinBossActor(boss)) {
            botw::GuestLocal<FixedString32> name;
            initFixedString32(&*name);

            const Vec3Bits zero = readZeroVec3();
            for (s32 i = 0; i < detail::readField<s32>(detail::ptrOf(mIronBallNum_s), 0x0); ++i) {
                dispatchIronBall(
                    this, mIronBalls, boss, &*name, static_cast<u32>(i), [] { return 8u; },
                    [&] { return zero; }, is_level2);
            }
        }
    }

    botw::GuestLocal<ksys::act::ai::GhsPmf> shot_check(is_event_active);
    if (botw::abi::call<u32>(0x0370f324u, as_ctrl, 0x47u, 0u, 0u, 0u, shot_check.ptr(), 1u) != 0u) {
        void* boss = detail::ptrOf(mActor);
        if (isAssassinBossActor(boss)) {
            botw::GuestLocal<FixedString32> name;
            initFixedString32(&*name);

            for (s32 i = 0; i < detail::readField<s32>(detail::ptrOf(mIronBallNum_s), 0x0); ++i) {
                if (static_cast<u8>(mSpawnedFlags[static_cast<u32>(i)]) == 0u) {
                    dispatchIronBall(
                        this, mIronBalls, boss, &*name, static_cast<u32>(i),
                        [&] { return detail::readField<u32>(detail::ptrOf(mAttackType_s), 0x0); },
                        readZeroVec3, is_level2);
                    mSpawnedFlags[static_cast<u32>(i)] = 1u;
                    return;
                }
            }
        }
    }
}

void AssassinBossIronMagicChargeShot::loadParams_() {
    getStaticParam(&mIronBallNum_s, "IronBallNum");
    getStaticParam(&mAttackType_s, "AttackType");
    getStaticParam(&mIronBallPartsName_s, "IronBallPartsName");
    getStaticParam(&mLevel2AttackLifeRatio_s, "Level2AttackLifeRatio");
}

void AssassinBossIronMagicChargeShot::leave_() {}

bool AssassinBossIronMagicChargeShot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487734u, 0x10487738u, 0x1001e390u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001e2d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001e2c8u>>(type);
}

BOTW_EXPORT(0x020f0cd4, &AssassinBossIronMagicChargeShot::destroy);
BOTW_EXPORT(0x020f0ee0, &AssassinBossIronMagicChargeShot::init_);
BOTW_EXPORT(0x020f12ec, &AssassinBossIronMagicChargeShot::calc_);
BOTW_EXPORT(0x020f1950, &AssassinBossIronMagicChargeShot::loadParams_);

BOTW_EXPORT(0x020f194c, &AssassinBossIronMagicChargeShot::leave_);
BOTW_EXPORT(0x020f1f08, &AssassinBossIronMagicChargeShot::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
