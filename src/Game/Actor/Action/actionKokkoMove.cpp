// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionKokkoMove.h"

#include <cmath>

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void KokkoMove::enter_(ksys::act::ai::InlineParamPack* /*params*/) {
    const u32 zero_bits = detail::readGlobal<u32>(0x10075904u);
    const u32 one_bits = detail::readGlobal<u32>(0x10075908u);
    detail::writeField<u32>(this, 0x3c, zero_bits);
    detail::writeField<u32>(this, 0x50, one_bits);
    detail::writeField<u32>(this, 0x44, one_bits);
    detail::writeField<u32>(this, 0x48, zero_bits);
    detail::writeField<u32>(this, 0x40, zero_bits);
    detail::writeField<u8>(this, 0x54, 1u);
    detail::writeField<u32>(this, 0x4c, zero_bits);

    auto* target = detail::ptrOf(mTargetPos_d);
    if (std::isnan(static_cast<f32>(target->x)) || std::isnan(static_cast<f32>(target->y)) ||
        std::isnan(static_cast<f32>(target->z))) {
        setFailed();
        return;
    }

    void* actor = detail::ptrOf(mActor);
    void* nav = detail::vcallAt<void*>(actor, 0xe8, 0x16c);
    void* obj = nullptr;
    void* as_ctrl = nullptr;
    if (!nav || !(obj = botw::abi::call<void*>(0x037966a8u, actor)) ||
        !(as_ctrl = detail::readPtr(actor, 0x394))) {
        setFailed();
        return;
    }

    auto readNanBits = []() -> u32 {
        if (detail::readGlobal<u32>(0x10485d38u) == 0u) {
            detail::writeGlobal<u32>(0x10486b1cu, 0x7fc00000u);
            detail::writeGlobal<u32>(0x10485d38u, 1u);
        }
        return detail::readGlobal<u32>(0x10486b1cu);
    };

    auto resetNavPath = [&]() {
        void* mutex = detail::fieldPtr(nav, 0x198);
        botw::abi::call<void>(0x030bb668u, mutex);
        detail::writeField<u32>(nav, 0x1d4, detail::readField<u32>(nav, 0x1d4) | 0x00010000u);
        detail::writeField<u32>(nav, 0x1d4, detail::readField<u32>(nav, 0x1d4) & 0xffdfefffu);
        detail::writeField<u8>(nav, 0x248, 0u);
        const u32 nan_a = readNanBits();
        detail::writeField<u32>(nav, 0x15c, nan_a);
        detail::writeField<u32>(nav, 0x160, nan_a);
        detail::writeField<u32>(nav, 0x164, nan_a);
        const u32 nan_b = readNanBits();
        detail::writeField<u32>(nav, 0x1f0, zero_bits);
        detail::writeField<u32>(nav, 0x168, nan_b);
        detail::writeField<u32>(nav, 0x1f4, zero_bits);
        detail::writeField<u32>(nav, 0x16c, nan_b);
        detail::writeField<u32>(nav, 0x1f8, zero_bits);
        detail::writeField<u32>(nav, 0x170, nan_b);
        detail::writeField<u8>(nav, 0x197, 0u);
        detail::writeField<u32>(nav, 0x280, zero_bits);
        botw::abi::call<void>(0x030bb69cu, mutex);
        botw::abi::call<void>(0x034676b4u, nav, target);
    };

    const f32 zero = detail::readGlobal<f32>(0x10075904u);
    if (detail::readBool(*mIsCancelRequestedPathFirst_s)) {
        resetNavPath();
    } else {
        const f32 gx = detail::readField<f32>(nav, 0x15c);
        const f32 gy = detail::readField<f32>(nav, 0x160);
        const f32 gz = detail::readField<f32>(nav, 0x164);
        if ((std::isnan(gx) || std::isnan(gy) || std::isnan(gz)) &&
            (detail::readField<u32>(nav, 0x1d4) & 0x41000u) != 0u) {
            const f32 tx = static_cast<f32>(target->x);
            const f32 ty = static_cast<f32>(target->y);
            const f32 tz = static_cast<f32>(target->z);
            if (std::isnan(tx) || std::isnan(ty) || std::isnan(tz) ||
                (tx == zero && ty == zero && tz == zero)) {
                setFailed();
                return;
            }
            resetNavPath();
        }
    }

    if (detail::readBool(*mIsChangeable_s)) {
        mFlags.set(Flag_Changeable);
    } else {
        mFlags.reset(Flag_Changeable);
    }

    if (static_cast<u8>(*mASName_s.cstr()) == detail::readGlobal<u8>(0x10263a00u)) {
        setFailed();
    }

    const f32 scaled_speed = static_cast<f32>(*mSpeed_s) * detail::readGlobal<f32>(0x1007590cu);
    botw::abi::call<void>(0x03467dd8u, nav);
    botw::abi::call<void>(0x03467a10u, nav, detail::readBool(*mUseLocalSteering_s) ? 1u : 0u);

    const f32 max_speed = detail::readGlobal<f32>(0x10075910u);
    if (!std::isnan(scaled_speed) && !(std::fabs(scaled_speed) > max_speed) &&
        !(scaled_speed < zero)) {
        void* mutex = detail::fieldPtr(nav, 0x198);
        botw::abi::call<void>(0x030bb668u, mutex);
        detail::writeField<f32>(nav, 0x270, scaled_speed);
        detail::writeField<u32>(nav, 0x1d4, detail::readField<u32>(nav, 0x1d4) | 0x400u);
        botw::abi::call<void>(0x030bb69cu, mutex);
    }

    const void* nav_sub4 = detail::readPtr(nav, 0x04);
    const void* nav_sub78 = detail::readPtr(nav_sub4, 0x78);
    const f32 min_speed = detail::readField<f32>(nav_sub78, 0x08);
    if (!(scaled_speed < min_speed)) {
        f32 clamped_speed = scaled_speed;
        if (std::fabs(clamped_speed) > max_speed) {
            clamped_speed = detail::readGlobal<f32>(0x102c8ce0u);
        }
        void* mutex = detail::fieldPtr(nav, 0x198);
        botw::abi::call<void>(0x030bb668u, mutex);
        detail::writeField<f32>(nav, 0x274, clamped_speed);
        detail::writeField<u32>(nav, 0x1d4, detail::readField<u32>(nav, 0x1d4) | 0x800u);
        botw::abi::call<void>(0x030bb69cu, mutex);
    }

    botw::abi::call<void>(0x03467794u, nav, zero);
    botw::abi::call<void>(0x03467784u, nav, static_cast<f32>(*mNavMeshGoalDistanceTolerance_s));

    if (!detail::readBool(*mAvoidPlayer_s)) {
        botw::GuestLocal<detail::LocalStorage<0x0c>> access;
        detail::writeField<u8>(access.ptr(), 0x00, 0u);
        detail::writeField<u32>(access.ptr(), 0x04, 0u);
        detail::writeField<u8>(access.ptr(), 0x08, 0u);

        const void* player_link = botw::abi::call<const void*>(0x02b62ba8u);
        const s32 id = detail::readField<s32>(player_link, 0x04);
        if (id == -1) {
            botw::abi::call<void>(0x031f9dc0u, access.ptr(), nullptr);
        } else {
            void* lock = botw::abi::call<void*>(0x0378d87cu, detail::readPtr(player_link, 0x00));
            void* proc = botw::abi::call<void*>(0x0378d8dcu, detail::readPtr(player_link, 0x00),
                                                static_cast<u32>(id),
                                                detail::readField<u8>(player_link, 0x08));
            void* acquired = nullptr;
            if (proc != nullptr) {
                if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                    detail::writeGlobal<u32>(0x10485cd8u, 1u);
                    detail::writeGlobal<u32>(0x10485cdcu, 0x100758f4u);
                }
                if (detail::vcallAt<u32>(proc, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u) {
                    proc = nullptr;
                }
                acquired = botw::abi::call<void*>(0x031f9dc0u, access.ptr(), proc);
            }
            if (lock != nullptr) {
                botw::abi::call<void>(0x030bb69cu, lock);
            }
            if (acquired != nullptr) {
                if (void* pos = botw::abi::call<void*>(0x030e16f8u, access.ptr())) {
                    botw::abi::call<void>(0x03471444u, nav, pos);
                }
            }
        }
        botw::abi::call<void>(0x031f9d70u, access.ptr(), 2u);
    }

    const u32 nan_bits = readNanBits();
    botw::GuestLocal<sead::Vector3f> vec;
    detail::writeField<u32>(vec.ptr(), 0x00, nan_bits);
    detail::writeField<u32>(vec.ptr(), 0x04, nan_bits);
    detail::writeField<u32>(vec.ptr(), 0x08, nan_bits);

    if (callVirtual<u32>(0x104u) != 0u) {
        const u32 c_914 = detail::readGlobal<u32>(0x10075914u);
        detail::writeField<u32>(this, 0x4c, c_914);
        detail::writeField<u32>(this, 0x48, c_914);
    }

    detail::writeField<u32>(vec.ptr(), 0x00, detail::readField<u32>(actor, 0x200));
    detail::writeField<u32>(vec.ptr(), 0x04, detail::readField<u32>(actor, 0x210));
    detail::writeField<u32>(vec.ptr(), 0x08, detail::readField<u32>(actor, 0x220));
    botw::abi::call<void>(0x03448b44u, obj, scaled_speed);
    botw::abi::call<void>(0x0344a29cu, obj, vec.ptr());

    botw::GuestLocal<sead::Vector3f> out_vel;
    botw::abi::call<void>(0x0344c0b8u, obj, out_vel.ptr());
    botw::GuestLocal<sead::Vector3f> tmp_vel;
    detail::copyWords(tmp_vel.ptr(), out_vel.ptr(), 3u);
    botw::abi::call<void>(0x03467c58u, nav, tmp_vel.ptr());
    botw::abi::call<void>(0x03467cfcu, nav, vec.ptr());

    if (detail::readBool(*mIsIgnoreSameAS_s)) {
        auto* cur_as = botw::abi::call<sead::SafeString*>(0x0370e458u, as_ctrl, 0u, 0u);
        if (cur_as->isEqual(mASName_s)) {
            return;
        }
    }

    const f32 blend = detail::readGlobal<f32>(0x10075908u);
    botw::abi::call<void>(0x0370dcf8u, as_ctrl, &mASName_s, 0u, 0u, 1u, blend, blend);
}

void KokkoMove::leave_() {
    void* nav = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    void* obj = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (!nav || !obj)
        return;
    if (!detail::readBool(*mAvoidPlayer_s)) {
        botw::abi::call<void>(0x03471628u, nav);
    }
    botw::abi::call<void>(0x0344a2b8u, obj, 1.0f);
    botw::abi::call<void>(0x0344a2c8u, obj, 0.0f);
    botw::abi::call<void>(0x03448b44u, obj, 0.0f);
}

void KokkoMove::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mAngularSpeed_s, "AngularSpeed");
    getStaticParam(&mNavMeshGoalDistanceTolerance_s, "NavMeshGoalDistanceTolerance");
    getStaticParam(&mIsIgnoreSameAS_s, "IsIgnoreSameAS");
    getStaticParam(&mIsCancelRequestedPathFirst_s, "IsCancelRequestedPathFirst");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mAvoidPlayer_s, "AvoidPlayer");
    getStaticParam(&mUseLocalSteering_s, "UseLocalSteering");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool KokkoMove::init_(sead::Heap* heap) { return true; }

bool KokkoMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489844u, 0x10489840u, 0x100758e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100758d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100758c4u>>(type);
}

BOTW_EXPORT(0x022c5f14, &KokkoMove::enter_);
BOTW_EXPORT(0x022c6f54, &KokkoMove::leave_);
BOTW_EXPORT(0x022c7020, &KokkoMove::loadParams_);

BOTW_EXPORT(0x022c5eb8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022c5f0c, &KokkoMove::init_);
BOTW_EXPORT(0x022c756c, &KokkoMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
