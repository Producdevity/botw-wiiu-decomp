#include "Game/Actor/AI/aiDungeonRemainsFire.h"

#include <array>
#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

void DungeonRemainsFire::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* mgr_sub = detail::readPtr(detail::readGlobalPtr(0x1046e110u), 0x1c);
    void* rail = botw::abi::call<void*>(0x03135a80u, mgr_sub, &mRailName);
    if (rail == nullptr) {
        setFailed();
        return;
    }

    for (s32 i = 0; i < 3; ++i) {
        void* actor = detail::ptrOf(mActor);
        const f32 x = detail::readField<f32>(actor, 0x204);
        const f32 y = detail::readField<f32>(actor, 0x214);
        const f32 z = detail::readField<f32>(actor, 0x224);
        botw::abi::call<void>(0x03c7006cu, mMatrices[static_cast<std::size_t>(i)].data(), x, y, z);
    }

    const s32 count = botw::abi::call<s32>(0x0314dae8u, rail);
    if (count < 3) {
        setFailed();
        return;
    }

    const s32 iter_count = count > 0 ? count : 1;
    const u32 rot_x_bits = detail::readGlobal<u32>(0x100e5410u);
    const u32 rot_y_bits = detail::readGlobal<u32>(0x100e544cu);

    for (s32 idx = 0; idx < iter_count; ++idx) {
        if (botw::abi::call<u32>(0x0314db28u, rail, idx) == 0u)
            continue;

        const void* pt_pos = botw::abi::call<const void*>(0x0314dba0u, rail, idx);
        botw::GuestLocal<std::array<be<u32>, 3>> pos;
        std::memcpy(pos.ptr(), pt_pos, 12);

        const void* pt_rot = botw::abi::call<const void*>(0x0314db80u, rail, idx);
        botw::GuestLocal<std::array<be<f32>, 9>> mtx1;
        botw::abi::call<void>(0x020344ecu, mtx1.ptr(), pt_rot);

        botw::GuestLocal<std::array<be<u32>, 3>> extra_rot;
        (*extra_rot)[0] = rot_x_bits;
        (*extra_rot)[1] = rot_y_bits;
        (*extra_rot)[2] = rot_x_bits;

        botw::GuestLocal<std::array<be<f32>, 9>> mtx2;
        botw::abi::call<void>(0x020344ecu, mtx2.ptr(), extra_rot.ptr());

        const f32 m00 = static_cast<f32>((*mtx1)[0]);
        const f32 m01 = static_cast<f32>((*mtx1)[1]);
        const f32 m02 = static_cast<f32>((*mtx1)[2]);
        const f32 m10 = static_cast<f32>((*mtx1)[3]);
        const f32 m11 = static_cast<f32>((*mtx1)[4]);
        const f32 m12 = static_cast<f32>((*mtx1)[5]);
        const f32 m20 = static_cast<f32>((*mtx1)[6]);
        const f32 m21 = static_cast<f32>((*mtx1)[7]);
        const f32 m22 = static_cast<f32>((*mtx1)[8]);

        const f32 a00 = static_cast<f32>((*mtx2)[0]);
        const f32 a01 = static_cast<f32>((*mtx2)[1]);
        const f32 a02 = static_cast<f32>((*mtx2)[2]);
        const f32 a10 = static_cast<f32>((*mtx2)[3]);
        const f32 a11 = static_cast<f32>((*mtx2)[4]);
        const f32 a12 = static_cast<f32>((*mtx2)[5]);
        const f32 a20 = static_cast<f32>((*mtx2)[6]);
        const f32 a21 = static_cast<f32>((*mtx2)[7]);
        const f32 a22 = static_cast<f32>((*mtx2)[8]);

        (*mtx1)[0] = std::fmaf(m02, a20, std::fmaf(m01, a10, m00 * a00));
        (*mtx1)[1] = std::fmaf(m02, a21, std::fmaf(m01, a11, m00 * a01));
        (*mtx1)[2] = std::fmaf(m02, a22, std::fmaf(m00, a02, m01 * a12));
        (*mtx1)[3] = std::fmaf(m12, a20, std::fmaf(m11, a10, m10 * a00));
        (*mtx1)[4] = std::fmaf(m12, a21, std::fmaf(m11, a11, m10 * a01));
        (*mtx1)[5] = std::fmaf(m12, a22, std::fmaf(m10, a02, m11 * a12));
        (*mtx1)[6] = std::fmaf(m22, a20, std::fmaf(m21, a10, m20 * a00));
        (*mtx1)[7] = std::fmaf(m22, a21, std::fmaf(m21, a11, m20 * a01));
        (*mtx1)[8] = std::fmaf(m22, a22, std::fmaf(m20, a02, m21 * a12));

        if (idx < 3) {
            auto& dst = mMatrices[static_cast<std::size_t>(idx)];
            dst[0] = (*mtx1)[0];
            dst[1] = (*mtx1)[1];
            dst[2] = (*mtx1)[2];
            std::memcpy(&dst[3], &(*pos)[0], 4);
            dst[4] = (*mtx1)[3];
            dst[5] = (*mtx1)[4];
            dst[6] = (*mtx1)[5];
            std::memcpy(&dst[7], &(*pos)[1], 4);
            dst[8] = (*mtx1)[6];
            dst[9] = (*mtx1)[7];
            dst[10] = (*mtx1)[8];
            std::memcpy(&dst[11], &(*pos)[2], 4);

            if (idx == 0) {
                botw::abi::call<void>(0x037989d8u, detail::ptrOf(mActor), pos.ptr(), mtx1.ptr(),
                                      0u);
                botw::abi::call<void>(0x037ad814u, detail::ptrOf(mActor));
            }
        }
    }

    botw::GuestLocal<std::array<u8, 0x684>> child_params;
    botw::abi::call<void>(0x0420cbd8u, child_params.ptr(), 0x20u, 0x34u, 0x025857e8u);
    detail::writeField<u32>(child_params.ptr(), 0x680, 0u);

    auto append_vec3_param = [&](u32 idx0, u32 idx1, u32 idx2, u32 key_addr) {
        botw::GuestLocal<std::array<be<u32>, 3>> vec;
        std::memcpy(&(*vec)[0], &mMatrices[0][idx0], 4);
        std::memcpy(&(*vec)[1], &mMatrices[0][idx1], 4);
        std::memcpy(&(*vec)[2], &mMatrices[0][idx2], 4);
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
        botw::abi::call<void>(0x030ec7dcu, child_params.ptr(), vec.ptr(), key.ptr(), 0xffffffffu);
    };

    append_vec3_param(3u, 7u, 11u, 0x100e5468u);
    append_vec3_param(1u, 5u, 9u, 0x100e5450u);
    append_vec3_param(2u, 6u, 10u, 0x100e5458u);

    botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x100e5460u), child_params.ptr());
    botw::abi::call<void>(0x0420cd64u, child_params.ptr(), 0x20u, 0x34u, 0x02585884u, 0u, 0u);
}

bool DungeonRemainsFire::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bb4cu, 0x1048bb48u, 0x100e543cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e542cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e541cu>>(type);
}

BOTW_EXPORT(0x02584548, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025845a4, &DungeonRemainsFire::enter_);
BOTW_EXPORT(0x02585a8c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02585ac8, &aiPostLeave);
BOTW_EXPORT(0x02585ad4, &DungeonRemainsFire::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
