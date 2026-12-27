// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDragonFixPlacement.h"

#include <bit>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct Mtx34Buf {
    be<f32> m[3][4]{};
};
BOTW_CHECK_SIZE(Mtx34Buf, 0x30);

struct VibParamBuf {
    sead::Vector3f mPos{};
    u8 mPad0C[4]{};
    be<f32> mPower{};
    be<f32> mRange{};
    be<u32> mType{};
    be<u8> mLoop{};
    be<u8> mFlag{};
    u8 mPad1E[0x32]{};
};
BOTW_CHECK_SIZE(VibParamBuf, 0x50);

f32 s32ToF32Bias(s32 val) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | (static_cast<u32>(val) ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - detail::readGlobal<f64>(0x10033e78u));
}

} // namespace

bool DragonFixPlacement::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487f94u, 0x10487f98u, 0x10033e08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487f8cu, 0x10487f90u, 0x10033df8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10033de8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10033dd8u>>(type);
}

bool DragonFixPlacement::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0233c838u, this, heap);
}

void DragonFixPlacement::loadParams_() {
    botw::abi::call<void>(0x0233c904u, this); // base::loadParams_
    getStaticParam(&mBlendStartFrame_s, "BlendStartFrame");
    getStaticParam(&mHeadFixedModeTime_s, "HeadFixedModeTime");
    getStaticParam(&mRailAdjustModeTime_s, "RailAdjustModeTime");
    getStaticParam(&mCameraVibStartFrame_s, "CameraVibStartFrame");
    getStaticParam(&mCameraVibLoop_s, "CameraVibLoop");
    getStaticParam(&mBlendStartRate_s, "BlendStartRate");
    getStaticParam(&mBlendTime_s, "BlendTime");
    getStaticParam(&mCameraVibPower_s, "CameraVibPower");
    getStaticParam(&mCameraVibRange_s, "CameraVibRange");
    getStaticParam(&mRotate_s, "Rotate");
    getStaticParam(&mPosition_s, "Position");
}

void DragonFixPlacement::calc_() {
    botw::abi::call<void>(0x0233c8b4u, this);

    if (detail::readGlobal<u32>(0x104867c4u) == 0u) {
        detail::writeGlobal<u32>(0x104867c4u, 1u);
        detail::writeGlobal<u32>(0x104867c0u, 0x10033e58u);
    }

    void* actor = detail::ptrOf(mActor);
    if (actor == nullptr ||
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104867c0u)) == 0u) {
        return;
    }

    void* model = detail::readPtr(actor, 0x394);
    const u32 active = botw::abi::call<u32>(0x02013a90u, actor);
    u32 flags_364 = detail::readField<u32>(actor, 0x364);
    if (active != 0u)
        flags_364 |= 0x01000000u;
    else
        flags_364 &= 0xfeffffffu;
    detail::writeField<u32>(actor, 0x364, flags_364);

    if (model != nullptr) {
        botw::abi::call<void>(0x03713120u, model, 0x42u, 1u, active, 0u);
    }

    void* motion_ctrl = botw::abi::call<void*>(0x037966a8u, actor);
    if (motion_ctrl == nullptr)
        return;

    botw::GuestLocal<Mtx34Buf> mtx{};
    detail::copyWords(mtx.ptr(), detail::globalPtr(0x10549860u), 12u);
    botw::abi::call<void>(0x037cfed8u, mtx.ptr(), detail::ptrOf(mRotate_s));

    botw::GuestLocal<sead::Vector3f> pos{};
    detail::copyWords(pos.ptr(), detail::ptrOf(mPosition_s), 3u);

    if (((detail::readField<u16>(actor, 0x16cc) >> 6u) & 1u) != 0u) {
        botw::GuestLocal<sead::Vector3f> offset{};
        detail::copyWords(offset.ptr(), detail::fieldPtr(actor, 0x1658), 3u);
        botw::abi::call<void>(0x03c6fe08u, mtx.ptr(), offset.ptr(), offset.ptr());
        pos->x = static_cast<f32>(pos->x) + static_cast<f32>(offset->x);
        pos->y = static_cast<f32>(pos->y) + static_cast<f32>(offset->y);
        pos->z = static_cast<f32>(pos->z) + static_cast<f32>(offset->z);
    }

    std::memcpy(&mtx->m[0][3], &pos->x, sizeof(f32));
    std::memcpy(&mtx->m[1][3], &pos->y, sizeof(f32));
    std::memcpy(&mtx->m[2][3], &pos->z, sizeof(f32));
    botw::abi::call<void>(0x0200fc80u, actor, mtx.ptr());

    botw::GuestLocal<Mtx34Buf> out_mtx{};
    detail::copyWords(out_mtx.ptr(), detail::globalPtr(0x10549860u), 12u);
    std::memcpy(&out_mtx->m[0][3], &pos->x, sizeof(f32));
    std::memcpy(&out_mtx->m[1][3], &pos->y, sizeof(f32));
    std::memcpy(&out_mtx->m[2][3], &pos->z, sizeof(f32));

    const f32 dx = detail::readField<f32>(actor, 0x204) - static_cast<f32>(pos->x);
    const f32 dy = detail::readField<f32>(actor, 0x214) - static_cast<f32>(pos->y);
    const f32 dz = detail::readField<f32>(actor, 0x224) - static_cast<f32>(pos->z);
    const f32 dist_sq = std::fmaf(dx, dx, std::fmaf(dy, dy, dz * dz));

    if (dist_sq > detail::readGlobal<f32>(0x10033e6cu)) {
        botw::abi::call<void>(0x0344b964u, motion_ctrl, out_mtx.ptr());
        botw::abi::call<void>(0x0344ae90u, motion_ctrl, detail::globalPtr(0x10549dd0u));
    } else {
        botw::abi::call<void>(0x0344b07cu, motion_ctrl, out_mtx.ptr());
    }

    const f32 one = detail::readGlobal<f32>(0x10033e70u);
    const f32 zero = detail::readGlobal<f32>(0x10033e68u);

    const s32 vib_start = static_cast<s32>(*mCameraVibStartFrame_s);
    if (vib_start >= 0) {
        if (static_cast<u8>(mCamVibStarted1) == 0u) {
            if (static_cast<f32>(mTimer) > s32ToF32Bias(vib_start)) {
                botw::GuestLocal<VibParamBuf> vib_param{};
                botw::abi::call<void>(0x03621440u, vib_param.ptr());
                detail::writeField<u32>(&vib_param->mPos, 0x0,
                                        detail::readField<u32>(actor, 0x204));
                detail::writeField<u32>(&vib_param->mPos, 0x4,
                                        detail::readField<u32>(actor, 0x214));
                detail::writeField<u32>(&vib_param->mPos, 0x8,
                                        detail::readField<u32>(actor, 0x224));

                f32 power = static_cast<f32>(*mCameraVibPower_s);
                if (power < zero)
                    power = zero;
                else if (power > one)
                    power = one;

                vib_param->mPower = power;
                detail::writeField<u32>(
                    &vib_param->mRange, 0x0,
                    detail::readField<u32>(detail::ptrOf(mCameraVibRange_s), 0x0));
                vib_param->mType = 4u;
                vib_param->mLoop =
                    static_cast<u8>(static_cast<u32>(static_cast<s32>(*mCameraVibLoop_s)));
                vib_param->mFlag = 0u;
                botw::abi::call<void>(0x0361fbb8u, detail::readGlobalPtr(0x1047b444u),
                                      vib_param.ptr());
                mCamVibStarted1 = 1u;
            }
        }

        if (static_cast<u8>(mCamVibStarted2) == 0u) {
            const s32 vib_start_2 = static_cast<s32>(*mCameraVibStartFrame_s) + 4;
            if (static_cast<f32>(mTimer) > s32ToF32Bias(vib_start_2)) {
                botw::GuestLocal<VibParamBuf> vib_param{};
                botw::abi::call<void>(0x03621440u, vib_param.ptr());
                detail::writeField<u32>(&vib_param->mPos, 0x0,
                                        detail::readField<u32>(actor, 0x204));
                detail::writeField<u32>(&vib_param->mPos, 0x4,
                                        detail::readField<u32>(actor, 0x214));
                detail::writeField<u32>(&vib_param->mPos, 0x8,
                                        detail::readField<u32>(actor, 0x224));

                f32 half_power =
                    static_cast<f32>(*mCameraVibPower_s) * detail::readGlobal<f32>(0x10033e80u);
                if (half_power < zero)
                    half_power = zero;
                else if (half_power > one)
                    half_power = one;

                vib_param->mPower = half_power;
                detail::writeField<u32>(
                    &vib_param->mRange, 0x0,
                    detail::readField<u32>(detail::ptrOf(mCameraVibRange_s), 0x0));
                vib_param->mType = 4u;
                vib_param->mLoop =
                    static_cast<u8>(static_cast<u32>(static_cast<s32>(*mCameraVibLoop_s)));
                vib_param->mFlag = 0u;
                botw::abi::call<void>(0x0361fbb8u, detail::readGlobalPtr(0x1047b444u),
                                      vib_param.ptr());
                mCamVibStarted2 = 1u;
            }
        }
    }

    const s32 blend_start = static_cast<s32>(*mBlendStartFrame_s);
    if (blend_start >= 0) {
        if (static_cast<f32>(mTimer) > s32ToF32Bias(blend_start)) {
            f32 blend_rate = static_cast<f32>(mBlendRate);
            if (blend_rate < one) {
                blend_rate += one / static_cast<f32>(*mBlendTime_s);
                if (blend_rate > one)
                    blend_rate = one;
                mBlendRate = blend_rate;
                detail::writeField<f32>(actor, 0x1654, blend_rate);
            }
        }
    }

    botw::abi::call<void>(0x0379241cu, &mTimer, one);

    const f32 rail_adjust_f = s32ToF32Bias(static_cast<s32>(*mRailAdjustModeTime_s));
    if (rail_adjust_f >= zero) {
        detail::writeField<f32>(actor, 0x164c, rail_adjust_f);
    }

    if (model != nullptr) {
        botw::GuestLocal<sead::SafeString> as_name{};
        detail::copyWords(as_name.ptr(), detail::globalPtr(0x10033dd0u), 2u);
        if (botw::abi::call<u32>(0x03712d8cu, model, 0u, 0u, as_name.ptr()) != 0u)
            return;
        if (botw::abi::call<u32>(0x0370e3bcu, model, 0u, 0u) == 0u)
            return;
    }

    const f32 head_fixed_f = s32ToF32Bias(static_cast<s32>(*mHeadFixedModeTime_s));
    if (head_fixed_f >= zero) {
        const u16 flags_16cc = detail::readField<u16>(actor, 0x16cc);
        detail::writeField<u16>(actor, 0x16cc, static_cast<u16>(flags_16cc | 0x0400u));
        botw::abi::call<void>(0x03c6fe5cu, detail::fieldPtr(actor, 0x151c),
                              detail::fieldPtr(actor, 0x1664));
        botw::abi::call<void>(0x03c6fe5cu, detail::fieldPtr(actor, 0x12cc),
                              detail::fieldPtr(actor, 0x1694));
        detail::writeField<f32>(actor, 0x16c8, head_fixed_f);
        detail::writeField<f32>(actor, 0x16c4, zero);
    }

    detail::setFinished(this);
}

void DragonFixPlacement::leave_() {
    botw::abi::call<void>(0x0233c900u, this);
    auto* gval_1 = detail::readGlobalPtr(0x104867c4u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104867c0u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u16 val_3 = detail::readField<u16>(detail::ptrOf(mActor), 0x16cc);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1654, 1.0f);
        detail::writeField<u16>(detail::ptrOf(mActor), 0x16cc,
                                static_cast<u16>((val_3 & 0xffffffbfu)));
        return;
    } else {
        detail::writeGlobal<u32>(0x104867c4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104867c0u, static_cast<u32>(0x10033e58u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104867c0u));
        if (res_4 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u16 val_5 = detail::readField<u16>(detail::ptrOf(mActor), 0x16cc);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1654, 1.0f);
        detail::writeField<u16>(detail::ptrOf(mActor), 0x16cc,
                                static_cast<u16>((val_5 & 0xffffffbfu)));
        return;
    }
}

BOTW_EXPORT(0x021693f8, &DragonFixPlacement::calc_);
BOTW_EXPORT(0x02169b60, &DragonFixPlacement::leave_);
BOTW_EXPORT(0x0216a084, &DragonFixPlacement::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02169254, &DragonFixPlacement::init_);
BOTW_EXPORT(0x02169c00, &DragonFixPlacement::loadParams_);

} // namespace uking::action
