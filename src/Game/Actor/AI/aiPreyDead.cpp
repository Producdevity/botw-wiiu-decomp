// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiPreyDead.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"
#include "Game/Actor/Action/actorCastView.h"

#include <cmath>

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct PreyDeadFlagView {
    BOTW_PAD(0x00, 0x100);
    be<u32> mFlags{};
};
BOTW_CHECK_OFFSET(PreyDeadFlagView, mFlags, 0x100);

} // namespace

PreyDead* PreyDead::construct(PreyDead* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<PreyDead*>(detail::allocObject(0x78u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeField<u32>(self, 0x24, 0u);
    detail::writeGuestPtr(self, 0x0c, 0x10138364u);
    const u32 actor_addr = detail::readField<u32>(self, 0x00);
    detail::writeField<u32>(self, 0x20, 0u);

    detail::writeField<u8>(self, 0x30, 0u);
    detail::writeField<u32>(self, 0x28, actor_addr + 0x3d4u);
    detail::writeGuestPtr(self, 0x34, 0x1013827cu);
    detail::writeField<u32>(self, 0x2c, 0x080000a4u);
    detail::writeGuestPtr(self, 0x34, 0x10138294u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x38));
    detail::writeField<u32>(self, 0x5c, 0u);

    const f32 f_val = static_cast<f32>(*botw::global_ptr_at<const be<f32>, 0x101382dcu>());
    self->mField60 = f_val;
    self->mField64 = f_val;
    self->mField68 = f_val;
    return self;
}

bool PreyDead::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d09cu, 0x1048d098u, 0x1013825cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013824cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013823cu>>(type);
}

bool PreyDead::init_(sead::Heap* heap) { return true; }

void PreyDead::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    struct PosMatrixView {
        BOTW_PAD(0x00, 0x7c);
        be<f32> mX{};
        BOTW_PAD(0x80, 0xc);
        be<f32> mY{};
        BOTW_PAD(0x90, 0xc);
        be<f32> mZ{};
    };
    BOTW_CHECK_OFFSET(PosMatrixView, mX, 0x7c);
    BOTW_CHECK_OFFSET(PosMatrixView, mY, 0x8c);
    BOTW_CHECK_OFFSET(PosMatrixView, mZ, 0x9c);
    struct InlineParamPackBuf {
        u8 mEntries[52 * 32]{};
        be<s32> mCount{};
    };
    BOTW_CHECK_SIZE(InlineParamPackBuf, 0x684);

    botw::abi::call<void>(0x02b62e04u, rawPtr(mActor));
    if (auto* mat = botw::abi::call<const PosMatrixView*>(0x037966a8u, rawPtr(mActor))) {
        mSavedPos.x = static_cast<f32>(static_cast<f64>(static_cast<f32>(mat->mX)));
        mSavedPos.y = static_cast<f32>(static_cast<f64>(static_cast<f32>(mat->mY)));
        mSavedPos.z = static_cast<f32>(static_cast<f64>(static_cast<f32>(mat->mZ)));
    }
    botw::abi::call<void>(0x0339bd70u, rawPtr(mActor));
    if (auto* flag_obj = virtualCall<PreyDeadFlagView*>(rawPtr(mActor), 0xe8u, 130u))
        flag_obj->mFlags = 0x200u;
    auto* flags = &actorView(rawPtr(mActor))->mActorFlags2;
    *flags = static_cast<u32>(*flags) | 0x04000000u;
    mField68 = -1.0f;
    mField64 = -1.0f;
    mField60 = -1.0f;

    botw::GuestLocal<InlineParamPackBuf> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x027edfa8u);
    pack->mCount = 0;
    botw::GuestLocal<sead::SafeString> key(rodataStr<0x101382f0u>("IsIgnoreSame"));
    botw::abi::call<void>(0x030ec860u, pack.ptr(), 0u, key.ptr(), -1);
    aiChangeChildRaw(this, rodataStr<0x101382e4u>("倒れ中"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x027ee044u, 0u, 0u);
}

void PreyDead::calc_() {
    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    if (child->callVirtual<u32>(0x2cu) != 0u || child->callVirtual<u32>(0x24u) != 0u) {
        botw::abi::call<void>(0x037b8284u, this, botw::global_ptr_at<const char, 0x10138318u>(),
                              nullptr);
    }

    bool emit = false;
    if (detail::readBool(*mIsEmitForceEscapeSignal_s)) {
        botw::GuestLocal<sead::SafeString> child_name(
            botw::global_ptr_at<const char, 0x10138320u>());
        if (botw::abi::call<u32>(0x037b82e8u, this, child_name.ptr()) != 0u)
            emit = true;
    }
    if (!emit)
        return;

    botw::abi::call<void>(0x037924b4u, &mField60);
    if (static_cast<f32>(mField60) > detail::readGlobal<f32>(0x10138308u))
        return;

    const u32 reset_a = detail::readGlobal<u32>(0x1013830cu);
    const u32 reset_b = detail::readGlobal<u32>(0x101382e0u);
    detail::writeField<u32>(this, 0x60, reset_a);
    detail::writeField<u32>(this, 0x68, reset_b);
    detail::writeField<u32>(this, 0x64, reset_a);

    void* enemy =
        uking::action::dynamicCastActor<void, 0x104867bcu, 0x104867b8u, 0x101382ccu>(mActor);
    if (!enemy) {
        void* actor = detail::ptrOf(mActor);
        botw::GuestLocal<sead::Vector3f> pos;
        pos->x = detail::readField<f32>(actor, 0x204) - detail::readField<f32>(enemy, 0x200);
        pos->y = detail::readField<f32>(actor, 0x214) - detail::readField<f32>(enemy, 0x210);
        pos->z = detail::readField<f32>(actor, 0x224) - detail::readField<f32>(enemy, 0x220);
        botw::abi::call<void>(0x02b11a3cu, actor, detail::fieldPtr(this, 0x28), pos.ptr(), 3u,
                              static_cast<f32>(*mSendRadius_s));
        return;
    }

    botw::GuestLocal<detail::LocalStorage<0x0cu>> actor_ref;
    detail::writeField<u8>(actor_ref.ptr(), 0x8, static_cast<u8>(0u));
    detail::writeField<u32>(actor_ref.ptr(), 0x4, 0u);
    detail::writeField<u8>(actor_ref.ptr(), 0x0, static_cast<u8>(0u));

    const s32 target_id = detail::readField<s32>(enemy, 0x99c);
    bool has_target = false;
    if (target_id == -1) {
        botw::abi::call<void>(0x031f9dc0u, actor_ref.ptr(), nullptr);
    } else {
        const u32 link_id = detail::readField<u32>(enemy, 0x998);
        void* lock = botw::abi::call<void*>(0x0378d87cu, link_id);
        void* proc = botw::abi::call<void*>(0x0378d8dcu, link_id, static_cast<u32>(target_id),
                                            detail::readField<u8>(enemy, 0x9a0));
        if (proc != nullptr) {
            if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                detail::writeGlobal<u32>(0x10485cd8u, 1u);
                detail::writeGlobal<u32>(0x10485cdcu, 0x1013826cu);
            }
            if (detail::vcallAt<u32>(proc, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u)
                proc = nullptr;
            has_target = botw::abi::call<u32>(0x031f9dc0u, actor_ref.ptr(), proc) != 0u;
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    }

    if (has_target) {
        void* sub_pos = botw::abi::call<void*>(0x030e3a9cu, actor_ref.ptr());
        botw::GuestLocal<sead::Vector3f> pos;
        pos->x = detail::readField<f32>(sub_pos, 0x0c);
        pos->y = detail::readField<f32>(sub_pos, 0x1c);
        pos->z = detail::readField<f32>(sub_pos, 0x2c);
        botw::abi::call<void>(0x031f9d70u, actor_ref.ptr(), 2u);
        botw::abi::call<void>(0x02b11a3cu, detail::ptrOf(mActor), detail::fieldPtr(this, 0x28),
                              pos.ptr(), 3u, static_cast<f32>(*mSendRadius_s));
        return;
    }

    void* actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> pos;
    pos->x = detail::readField<f32>(actor, 0x204);
    pos->y = detail::readField<f32>(actor, 0x214);
    pos->z = detail::readField<f32>(actor, 0x224);

    const auto* center = botw::abi::call<const sead::Vector3f*>(0x02b62a40u);
    const f32 dx = static_cast<f32>(center->x) - static_cast<f32>(pos->x);
    const f32 dy = static_cast<f32>(center->y) - static_cast<f32>(pos->y);
    const f32 dz = static_cast<f32>(center->z) - static_cast<f32>(pos->z);
    const f32 len_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
    const f32 zero = detail::readGlobal<f32>(0x101382dcu);
    if (len_sq > zero) {
        const f32 inv_len = detail::invSqrt(len_sq);
        const f32 len = len_sq * inv_len;
        const f32 dir_x = dx * inv_len;
        const f32 dir_y = dy * inv_len;
        const f32 dir_z = dz * inv_len;
        if (len > zero) {
            pos->x = static_cast<f32>(pos->x) + dir_x;
            pos->y = static_cast<f32>(pos->y) + dir_y;
            pos->z = static_cast<f32>(pos->z) + dir_z;
            botw::abi::call<void>(0x031f9d70u, actor_ref.ptr(), 2u);
            botw::abi::call<void>(0x02b11a3cu, detail::ptrOf(mActor), detail::fieldPtr(this, 0x28),
                                  pos.ptr(), 3u, static_cast<f32>(*mSendRadius_s));
            return;
        }
    }

    pos->x = static_cast<f32>(pos->x) - detail::readField<f32>(enemy, 0x200);
    pos->y = static_cast<f32>(pos->y) - detail::readField<f32>(enemy, 0x210);
    pos->z = static_cast<f32>(pos->z) - detail::readField<f32>(enemy, 0x220);
    botw::abi::call<void>(0x031f9d70u, actor_ref.ptr(), 2u);
    botw::abi::call<void>(0x02b11a3cu, detail::ptrOf(mActor), detail::fieldPtr(this, 0x28),
                          pos.ptr(), 3u, static_cast<f32>(*mSendRadius_s));
}

void PreyDead::leave_() {
    if (void* pos = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor)))
        botw::abi::call<void>(0x0344ba78u, pos, &mSavedPos);
    if (auto* flag_obj = virtualCall<PreyDeadFlagView*>(rawPtr(mActor), 0xe8u, 130u))
        flag_obj->mFlags = static_cast<u32>(flag_obj->mFlags) & ~0x200u;
}

void PreyDead::loadParams_() {
    getStaticParam(&mSendRadius_s, "SendRadius");
    getStaticParam(&mIsEmitForceEscapeSignal_s, "IsEmitForceEscapeSignal");
}

BOTW_EXPORT(0x027ed4a8, &PreyDead::construct);
BOTW_EXPORT(0x027ee150, &PreyDead::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027ed638, &PreyDead::init_);
BOTW_EXPORT(0x027ed640, &PreyDead::enter_);
BOTW_EXPORT(0x027ed764, &PreyDead::calc_);
BOTW_EXPORT(0x027edc5c, &PreyDead::leave_);
BOTW_EXPORT(0x027edd0c, &PreyDead::loadParams_);

} // namespace uking::ai
