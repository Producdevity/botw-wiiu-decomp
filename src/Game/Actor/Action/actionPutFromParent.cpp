// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPutFromParent.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct PutActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mRigidF4{};
    BOTW_PAD(0xf8, 0x108);
    be<f32> mCol0X{};
    BOTW_PAD(0x204, 0x0c);
    be<f32> mCol0Y{};
    BOTW_PAD(0x214, 0x0c);
    be<f32> mCol0Z{};
};
BOTW_CHECK_OFFSET(PutActorView, mRigidF4, 0xf4);
BOTW_CHECK_OFFSET(PutActorView, mCol0X, 0x200);
BOTW_CHECK_OFFSET(PutActorView, mCol0Y, 0x210);
BOTW_CHECK_OFFSET(PutActorView, mCol0Z, 0x220);

struct PutPhysView {
    BOTW_PAD(0x00, 0x34);
    be<f32> mVelX{};
    be<f32> mVelY{};
    be<f32> mVelZ{};
};
BOTW_CHECK_OFFSET(PutPhysView, mVelX, 0x34);
BOTW_CHECK_OFFSET(PutPhysView, mVelZ, 0x3c);

struct PutCompView {
    BOTW_PAD(0x00, 0x9c);
    sead::Vector3f mVec9c{};
};
BOTW_CHECK_OFFSET(PutCompView, mVec9c, 0x9c);

[[maybe_unused]] void* castParentActor(void* actor) {
    if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
        detail::writeGlobal<u32>(0x10485cdcu, 0x10090a80u);
        detail::writeGlobal<u32>(0x10485cd8u, 1u);
    }
    if (actor && detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) != 0u) {
        return actor;
    }
    return nullptr;
}

} // namespace

void PutFromParent::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = detail::ptrOf(mActor);
    void* parent = castParentActor(botw::abi::call<void*>(0x0378af6cu, actor));

    botw::abi::call<void>(0x0378dce8u, mParentLink, parent, 0u);
    detail::vcallAt<void>(mParentLink, 0x14, 0x54, mParentLink);

    auto* bone_name = botw::abi::call<sead::SafeString*>(0x02951ce0u, actor);
    detail::vcallAt<void>(bone_name, 0x04, 0x1c);
    detail::writeField<s16>(this, 0x3a, static_cast<s16>(-1));
    detail::writePtr(this, 0x34, detail::ptrOf(bone_name->mStringTop));
    detail::writeField<s16>(this, 0x38, static_cast<s16>(-1));

    void* mtx = botw::abi::call<void*>(0x02951ca0u, actor);
    botw::abi::call<void>(0x03c6fe5cu, mtx, detail::fieldPtr(this, 0x58));
    detail::writeField<u32>(this, 0x88, 0u);
    botw::abi::call<void>(0x03798804u, detail::ptrOf(mActor), mParentLink);

    void* parent2 = castParentActor(botw::abi::call<void*>(0x0378af6cu, actor));
    botw::abi::call<void>(0x02b749d8u, actor, parent2);

    void* phys = botw::abi::call<void*>(0x037966a8u, actor);
    const f32 zero = detail::readGlobal<f32>(0x10090aa0u);
    const f32 neg_one = detail::readGlobal<f32>(0x10090aa4u);
    if (phys != nullptr) {
        botw::abi::call<void>(0x0344e9e0u, phys, 0u);
        mSavedParam9c = botw::abi::call<f32>(0x0344e9d8u, phys);
        botw::abi::call<void>(0x0344e908u, phys, neg_one);
        botw::GuestLocal<be<s32>> mode(3);
        botw::abi::call<void>(0x0344a898u, phys, mode.ptr());
    } else if (void* rigid = detail::readPtr(actor, 0xf4)) {
        botw::abi::call<void>(0x0348d10cu, rigid, 0u);
        mSavedParam9c = botw::abi::call<f32>(0x0348d0b0u, rigid);
        botw::abi::call<void>(0x0348d05cu, rigid, neg_one);
        mSavedParamA4 = botw::abi::call<f32>(0x0348cebcu, rigid);
        mSavedParamA0 = botw::abi::call<f32>(0x0348cf5cu, rigid);
        botw::abi::call<void>(0x0348ce64u, rigid, zero);
        botw::abi::call<void>(0x0348cf04u, rigid, zero);
    }

    mRotSpeed = detail::readGlobal<f32>(0x10090aa8u);
    if (void* comp = detail::vcallAt<void*>(actor, 0xe8, 0x324)) {
        const f32 angle = botw::abi::call<f32>(0x032c60a4u, comp);
        void* parent3 = castParentActor(botw::abi::call<void*>(0x0378af6cu, actor));
        if (botw::abi::call<u32>(0x03396334u, parent3) != 0u) {
            if (botw::abi::call<void*>(0x030e9a18u, this) != nullptr) {
                void* res1 = botw::abi::call<void*>(0x030e9a18u, this);
                const u32 cnt1 = detail::readField<u32>(res1, 0x240);
                void* arr1 = detail::readPtr(res1, 0x244);
                void* item1 = detail::readPtr(arr1, (cnt1 > 30u) ? 0x78 : 0);
                if (item1 != nullptr) {
                    void* res2 = botw::abi::call<void*>(0x030e9a18u, this);
                    const u32 cnt2 = detail::readField<u32>(res2, 0x240);
                    void* arr2 = detail::readPtr(res2, 0x244);
                    void* item2 = detail::readPtr(arr2, (cnt2 > 30u) ? 0x78 : 0);
                    const f32 frames = static_cast<f32>(detail::readField<s32>(item2, 0x114));
                    if (frames > zero) {
                        f32 spd = angle / frames;
                        const f32 min_spd = detail::readGlobal<f32>(0x10090ab8u);
                        if (spd < min_spd)
                            spd = min_spd;
                        mRotSpeed = spd;
                    }
                }
            }
        }
    }

    mFlagAc = 0;
    detail::writeField<u8>(this, 0x98, 0u);
    detail::writeField<u8>(this, 0x99, 0u);
    detail::writeField<u8>(this, 0x9a, 0u);
    detail::writeField<f32>(this, 0x8c, zero);
    detail::writeField<f32>(this, 0x90, zero);
    detail::writeField<f32>(this, 0x94, detail::readGlobal<f32>(0x10090abcu));
}

void PutFromParent::calc_() {
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u) {
        return;
    }

    void* actor = detail::ptrOf(mActor);
    void* comp = detail::vcallAt<void*>(actor, 0xe8, 0x324);
    if (comp == nullptr) {
        detail::setFailed(this);
        return;
    }

    botw::abi::call<void>(0x032c512cu, comp, static_cast<f32>(mRotSpeed),
                          detail::readGlobal<f32>(0x10090ac8u));
    void* mtx = botw::abi::call<void*>(0x02951ca0u, actor);
    botw::abi::call<void>(0x03c6fe5cu, mtx, detail::fieldPtr(this, 0x58));

    if (detail::readField<u8>(this, 0x98) == 0u && botw::abi::call<u32>(0x02368dd0u, this) != 0u) {
        detail::writeField<u8>(this, 0x98, 1u);
        botw::abi::call<void>(0x02b74ac8u, actor);
        botw::abi::call<void>(0x02368e84u, this);
    }

    const u32 zero_bits = detail::readGlobal<u32>(0x10090aa0u);
    const f32 zero = detail::readGlobal<f32>(0x10090aa0u);
    const f32 c_val = detail::readGlobal<f32>(0x10090accu);

    bool run_post_release = detail::readField<u8>(this, 0x99) != 0u;
    if (!run_post_release) {
        const u32 release_mode = botw::abi::call<u32>(0x02368f58u, this);
        if (detail::readField<u8>(this, 0x99) != 0u) {
            run_post_release = true;
        } else if (botw::abi::call<void*>(0x0378af6cu, actor) == nullptr ||
                   botw::abi::call<u32>(0x02951b8cu, actor) != 0u ||
                   (release_mode != 0u && botw::abi::call<u32>(0x02c1b5c4u, actor, 0u) != 0u) ||
                   botw::abi::call<u32>(0x023692e8u, this) != 0u ||
                   detail::readField<u8>(this, 0x98) != 0u) {
            detail::writeField<u8>(this, 0x99, 1u);
            botw::GuestLocal<detail::LocalStorage<0x30>> mtx34;
            detail::copyWords(mtx34.ptr(), detail::fieldPtr(actor, 0x1f8), 12u);
            botw::abi::call<void>(0x02b74ac8u, actor);

            if (void* phys = botw::abi::call<void*>(0x037966a8u, actor); phys != nullptr) {
                botw::GuestLocal<be<s32>> mode(1);
                botw::abi::call<void>(0x0344a898u, phys, mode.ptr());
                if (release_mode == 0u) {
                    botw::abi::call<void>(0x0344b07cu, phys, mtx34.ptr());
                } else {
                    botw::GuestLocal<sead::Vector3f> pos;
                    botw::abi::call<void>(0x0344c0b8u, phys, pos.ptr());
                    detail::writeField<u32>(mtx34.ptr(), 0x0c,
                                            detail::readField<u32>(pos.ptr(), 0x0));
                    detail::writeField<u32>(mtx34.ptr(), 0x1c,
                                            detail::readField<u32>(pos.ptr(), 0x4));
                    detail::writeField<u32>(mtx34.ptr(), 0x2c,
                                            detail::readField<u32>(pos.ptr(), 0x8));
                    botw::abi::call<void>(0x0344b964u, phys, mtx34.ptr());
                }
                detail::writeField<u8>(this, 0x9a, 1u);
            } else if (void* rigid = detail::readPtr(actor, 0xf4); rigid != nullptr) {
                if (release_mode == 0u) {
                    botw::abi::call<void>(0x03489a80u, rigid, mtx34.ptr(), c_val);
                } else {
                    botw::GuestLocal<sead::Vector3f> pos;
                    botw::abi::call<void>(0x0348957cu, rigid, pos.ptr());
                    detail::writeField<u32>(mtx34.ptr(), 0x0c,
                                            detail::readField<u32>(pos.ptr(), 0x0));
                    detail::writeField<u32>(mtx34.ptr(), 0x1c,
                                            detail::readField<u32>(pos.ptr(), 0x4));
                    detail::writeField<u32>(mtx34.ptr(), 0x2c,
                                            detail::readField<u32>(pos.ptr(), 0x8));
                    botw::abi::call<void>(0x03486cd4u, rigid, mtx34.ptr(), 1u);
                }
                detail::writeField<u8>(this, 0x9a, 1u);
            }

            botw::abi::call<void>(0x0379884cu, actor, mParentLink);
            botw::abi::call<void>(0x0378b1f0u, actor, 0u);
            detail::writeField<u32>(this, 0x8c, zero_bits);
            detail::writeField<u32>(this, 0x90, zero_bits);
            detail::writeField<u32>(this, 0x94, detail::readGlobal<u32>(0x10090abcu));
        }
    }

    if (run_post_release) {
        if (void* phys = botw::abi::call<void*>(0x037966a8u, actor); phys != nullptr) {
            botw::GuestLocal<sead::Vector3f> vel;
            botw::abi::call<void>(0x0344a890u, phys, vel.ptr());
            detail::writeField<u32>(vel.ptr(), 0x0, zero_bits);
            detail::writeField<u32>(vel.ptr(), 0x8, zero_bits);
            if (detail::readField<u8>(this, 0x9a) != 0u) {
                detail::writeField<u8>(this, 0x9a, 0u);
                if (static_cast<f32>(vel->y) < zero)
                    detail::writeField<u32>(vel.ptr(), 0x4, zero_bits);
            }
            botw::abi::call<void>(0x0344ae90u, phys, vel.ptr());
            botw::abi::call<void>(0x0344afc8u, phys, detail::globalPtr(0x10549dd0u));
        } else if (void* rigid = detail::readPtr(actor, 0xf4); rigid != nullptr) {
            botw::GuestLocal<sead::Vector3f> vel;
            botw::abi::call<void>(0x03488aecu, rigid, vel.ptr());
            detail::writeField<u32>(vel.ptr(), 0x0, zero_bits);
            detail::writeField<u32>(vel.ptr(), 0x8, zero_bits);
            if (detail::readField<u8>(this, 0x9a) != 0u) {
                detail::writeField<u8>(this, 0x9a, 0u);
                if (static_cast<f32>(vel->y) < zero)
                    detail::writeField<u32>(vel.ptr(), 0x4, zero_bits);
            }
            botw::abi::call<void>(0x03489708u, rigid, vel.ptr(), c_val);
            botw::abi::call<void>(0x03489868u, rigid, detail::globalPtr(0x10549dd0u), c_val);
        }

        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x8c));
        const s32 timer_val = detail::readField<s32>(detail::ptrOf(mTimer_s), 0x0);
        const f32 timer_limit = static_cast<f32>(static_cast<f64>(timer_val));
        if (botw::abi::call<u32>(0x0379253cu, detail::fieldPtr(this, 0x8c), timer_limit) != 0u ||
            timer_val < 1) {
            detail::setFinished(this);
        }
    }

    if (detail::readField<u8>(this, 0x99) != 0u) {
        if (mFlagAc != 0u)
            return;
        if (botw::abi::call<u32>(0x02c1b5c4u, actor, 0u) != 0u ||
            botw::abi::call<u32>(0x02c1b6c0u, actor, 0u) != 0u) {
            botw::abi::call<void>(0x02368e84u, this);
        }
        if (detail::readField<u8>(this, 0x99) != 0u)
            return;
    }

    if (botw::abi::call<void*>(0x0378af6cu, actor) == nullptr)
        detail::setFailed(this);
}

bool PutFromParent::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a190u, 0x1048a194u, 0x10090a90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10090a70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10090a60u>>(type);
}

void PutFromParent::loadParams_() {
    getStaticParam(&mTimer_s, "Timer");
    getStaticParam(&mHoldOffXLinkKey_s, "HoldOffXLinkKey");
}

void PutFromParent::leave_() {
    auto* actor = reinterpret_cast<PutActorView*>(detail::ptrOf(mActor));
    botw::abi::call<void>(0x0378b1f0u, actor, 0u);
    botw::abi::call<void>(0x0379884cu, actor, mParentLink);
    botw::abi::call<void>(0x02b74ac8u, actor);
    auto* phys = botw::abi::call<PutPhysView*>(0x037966a8u, actor);
    const f32 zero = detail::readGlobal<f32>(0x10090aa0u);
    if (phys != nullptr) {
        botw::abi::call<void>(0x0344e9e0u, phys, 1u);
        botw::abi::call<void>(0x0344e908u, phys, static_cast<f32>(mSavedParam9c));
        botw::GuestLocal<be<s32>> flag(1);
        botw::abi::call<void>(0x0344a898u, phys, flag.ptr());
        if (static_cast<f32>(phys->mVelX) == zero && static_cast<f32>(phys->mVelZ) == zero) {
            botw::GuestLocal<sead::Vector3f> dir;
            dir->x = static_cast<f32>(actor->mCol0X);
            dir->y = static_cast<f32>(actor->mCol0Y);
            dir->z = static_cast<f32>(actor->mCol0Z);
            botw::abi::call<void>(0x02b63230u, phys, dir.ptr());
        }
    } else if (auto* rigid = detail::ptrOf(actor->mRigidF4)) {
        botw::abi::call<void>(0x0348d10cu, rigid, 1u);
        botw::abi::call<void>(0x0348d05cu, rigid, static_cast<f32>(mSavedParam9c));
        botw::abi::call<void>(0x0348ce64u, rigid, static_cast<f32>(mSavedParamA4));
        botw::abi::call<void>(0x0348cf04u, rigid, static_cast<f32>(mSavedParamA0));
    }
    if (auto* comp = detail::vcallAt<PutCompView*>(actor, 0xe8, 0x324)) {
        comp->mVec9c.y = zero;
        comp->mVec9c.x = zero;
        comp->mVec9c.z = zero;
    }
}

BOTW_EXPORT(0x02369dac, &PutFromParent::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02368974, &PutFromParent::enter_);
BOTW_EXPORT(0x023695d4, &PutFromParent::calc_);
BOTW_EXPORT(0x02369aa0, &PutFromParent::leave_);
BOTW_EXPORT(0x02369c1c, &PutFromParent::loadParams_);

} // namespace uking::action
