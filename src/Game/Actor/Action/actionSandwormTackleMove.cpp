// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSandwormTackleMove.h"

#include <cmath>
#include <limits>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

using detail::rsqrtFast;

struct PairU32 {
    be<u32> first{};
    be<u32> second{};
};

struct Matrix34Buf {
    be<f32> m[12]{};
};

[[maybe_unused]] bool checkASEvent(void* as_list, u32 event_id, void* out_arg, u32 pred_addr) {
    botw::GuestLocal<PairU32> pred{};
    pred->first = detail::readGlobal<u32>(pred_addr);
    pred->second = detail::readGlobal<u32>(pred_addr + 4u);
    return botw::abi::call<u32>(0x0370f324u, as_list, event_id, out_arg, 0u, 0u, pred.ptr(), 1u) !=
           0;
}

} // namespace

void SandwormTackleMove::calc_() {
    void* actor = detail::readPtr(this, 0x0);
    if ((detail::readField<u8>(this, 0xb) & 2u) != 0) {
        detail::writeField<u8>(this, 0x98, 1u);
    }

    bool has_surface_stop = false;
    u32 on_ground = 1u;
    bool is_steep = false;

    void* motion_acc = botw::abi::call<void*>(0x037966a8u, actor);
    if (motion_acc != nullptr) {
        on_ground = botw::abi::call<u32>(0x0344a570u, motion_acc);
        is_steep = botw::abi::call<u32>(0x0344a50cu, motion_acc) != 0;
        if (!is_steep) {
            botw::GuestLocal<sead::Vector3f> normal{};
            if (botw::abi::call<u32>(0x0344a538u, motion_acc, normal.ptr()) != 0) {
                f32 ny = static_cast<f32>(normal->y);
                const f32 nx = static_cast<f32>(normal->x);
                const f32 nz = static_cast<f32>(normal->z);
                const f32 len_sq = std::fmaf(nz, nz, std::fmaf(nx, nx, ny * ny));
                if (len_sq > 0.0f) {
                    const f32 inv = rsqrtFast(len_sq);
                    normal->x = nx * inv;
                    normal->y = ny * inv;
                    normal->z = nz * inv;
                    ny = static_cast<f32>(normal->y);
                }
                if (ny > 0.5f) {
                    is_steep = true;
                }
            }
        }
    }

    void* ground_body = detail::vcallAt<void*>(actor, 0xe8, 0x16c);
    if (ground_body != nullptr) {
        const u32 mat_id = detail::readField<u32>(ground_body, 0x258) & 0xffffu;
        if (mat_id == 23u) {
            if (on_ground != 0) {
                has_surface_stop = true;
            }
        } else {
            const u32 mat_id2 = detail::readField<u32>(ground_body, 0x258) & 0xffffu;
            const u32 ctx = botw::abi::call<u32>(0x03465f34u, ground_body);
            botw::GuestLocal<be<u32>> ctx_local(ctx);
            const f64 val = botw::abi::call<f64>(0x03465f94u, ctx_local.ptr(), mat_id2);
            if (std::fabs(val) > static_cast<f64>(std::numeric_limits<f32>::max())) {
                has_surface_stop = true;
            }
        }
    }

    botw::GuestLocal<sead::Vector3f> target_pos{};
    botw::abi::call<void>(0x0241c698u, this, target_pos.ptr());

    const f32 ax = detail::readField<f32>(actor, 0x204);
    const f32 ay = detail::readField<f32>(actor, 0x214);
    const f32 az = detail::readField<f32>(actor, 0x224);
    f32 dx = static_cast<f32>(target_pos->x) - ax;
    const f32 dz = static_cast<f32>(target_pos->z) - az;
    (void)ay;
    target_pos->x = dx;
    target_pos->y = 0.0f;
    target_pos->z = dz;

    const f32 xz_sq = std::fmaf(dx, dx, dz * dz);
    if (xz_sq > 0.0f) {
        const f32 inv = rsqrtFast(xz_sq);
        target_pos->x = (dx * inv) * 8.0f;
        target_pos->y = (0.0f * inv) * 8.0f;
        target_pos->z = (dz * inv) * 8.0f;
    } else {
        target_pos->x = dx * 8.0f;
        target_pos->y = 0.0f;
        target_pos->z = dz * 8.0f;
    }

    const f32 ax2 = detail::readField<f32>(actor, 0x204);
    const f32 ay2 = detail::readField<f32>(actor, 0x214);
    const f32 az2 = detail::readField<f32>(actor, 0x224);
    target_pos->x = static_cast<f32>(target_pos->x) + ax2;
    target_pos->y = static_cast<f32>(target_pos->y) + ay2;
    target_pos->z = static_cast<f32>(target_pos->z) + az2;

    const u32 ground_check = botw::abi::call<u32>(0x02b6733cu, actor, target_pos.ptr(), 3.0f);

    if (detail::readField<u8>(this, 0x98) == 0) {
        if (botw::abi::call<u32>(0x0294e318u, actor) == 0) {
            detail::writeField<u8>(this, 0x98, 1u);
        } else {
            void* target_actor = detail::vcallAt<void*>(actor, 0xe8, 0x3ec);
            if (detail::readGlobal<u32>(0x104862d0u) == 0) {
                detail::writeGlobal<u32>(0x104862d0u, 1u);
                detail::writeGlobal<u32>(0x10486514u, 0x100982f4u);
            }

            bool hit_stop = false;
            if (target_actor != nullptr &&
                detail::vcallAt<u32>(target_actor, 0x4, 0xc, detail::globalPtr(0x10486514u)) != 0 &&
                detail::vcallAt<u32>(target_actor, 0x4, 0x5c) != 0) {
                if (detail::readGlobal<u32>(0x104867bcu) == 0) {
                    detail::writeGlobal<u32>(0x104867bcu, 1u);
                    detail::writeGlobal<u32>(0x104867b8u, 0x10098314u);
                }
                if (detail::vcallAt<u32>(actor, 0xe8, 0xc, detail::globalPtr(0x104867b8u)) != 0) {
                    void* actor_sub = detail::fieldPtr(actor, 0x844);
                    if (botw::abi::call<u32>(0x0378da88u, actor_sub) != 0) {
                        const s32 count = botw::abi::call<s32>(0x02c13328u, target_actor);
                        for (s32 i = 0; i < count; ++i) {
                            void* item = botw::abi::call<void*>(0x02c1363cu, target_actor, i);
                            if (item != nullptr &&
                                botw::abi::call<u32>(0x0378daccu, actor_sub,
                                                     detail::fieldPtr(item, 0x34)) != 0) {
                                hit_stop = true;
                                break;
                            }
                        }
                    }
                }
            }

            if (hit_stop) {
                detail::writeField<u8>(this, 0x98, 1u);
            } else if (detail::readField<u8>(this, 0x98) == 0 &&
                       (ground_check == 0 || (on_ground != 0 && has_surface_stop))) {
                detail::writeField<u8>(this, 0x98, 1u);
            }
        }
    }

    void* as_list = detail::readPtr(actor, 0x394);
    bool handled_event_finish = false;
    if (as_list != nullptr) {
        detail::writeField<u8>(this, 0x99, 0u);
        botw::GuestLocal<PairU32> ev_str{};
        ev_str->first = 0x10263a00u;
        ev_str->second = 0x10263910u;
        if (checkASEvent(as_list, 68u, ev_str.ptr(), 0x10098284u)) {
            const f32 val = botw::abi::call<f32>(0x030b3e30u, ev_str.ptr());
            detail::writeField<f32>(this, 0x94, val);
        }

        if (checkASEvent(as_list, 2u, nullptr, 0x1009828cu)) {
            if (detail::readField<u8>(this, 0x98) != 0) {
                detail::writeField<u8>(this, 0x99, 1u);
            }
            const u8 flags = detail::readField<u8>(this, 0xb);
            detail::writeField<u8>(this, 0xb, static_cast<u8>(flags | 4u));
            botw::abi::call<void>(0x0241b6f0u, this);
            if (detail::vcallAt<u32>(this, 0xc, 0x2c) != 0) {
                return;
            }
            handled_event_finish = true;
        } else {
            const u8 flags = detail::readField<u8>(this, 0xb);
            detail::writeField<u8>(this, 0xb, static_cast<u8>(flags & static_cast<u8>(~4u)));
            if (detail::readField<u8>(this, 0x98) != 0 && (has_surface_stop || ground_check == 0)) {
                f32 rate = (ground_check != 0) ? 0.9f : 0.7f;
                if (is_steep) {
                    rate *= 0.2f;
                }
                if (motion_acc != nullptr) {
                    botw::GuestLocal<sead::Vector3f> vel{};
                    botw::abi::call<void>(0x0344a890u, motion_acc, vel.ptr());
                    botw::GuestLocal<sead::Vector3f> clamped_vel{};
                    clamped_vel->x = vel->x;
                    clamped_vel->y = vel->y;
                    clamped_vel->z = vel->z;
                    const f32 vy = static_cast<f32>(clamped_vel->y);
                    if (vy > 0.0f) {
                        clamped_vel->y = (-1.0f - vy >= 0.0f) ? -1.0f : vy;
                        botw::abi::call<void>(0x0344ae90u, motion_acc, clamped_vel.ptr());
                    }
                }
                botw::abi::call<void>(0x02b741a4u, detail::readPtr(this, 0x0), rate);
            }
        }
    }

    if (!handled_event_finish) {
        botw::abi::call<void>(0x0241b6f0u, this);
        if (detail::vcallAt<u32>(this, 0xc, 0x2c) != 0) {
            return;
        }
    }

    if (detail::vcallAt<u32>(this, 0xc, 0x24) != 0) {
        return;
    }
    if (detail::vcallAt<u32>(this, 0xc, 0x34) != 0) {
        return;
    }

    void* cur_actor = detail::readPtr(this, 0x0);
    void* model_list = detail::readPtr(cur_actor, 0x330);
    const s16 idx0 = detail::readField<s16>(this, 0x9c);
    const s16 idx1 = detail::readField<s16>(this, 0x9e);

    botw::GuestLocal<Matrix34Buf> mtx{};
    if (model_list != nullptr && idx0 != -1 && idx1 != -1) {
        const u32 cap = detail::readField<u32>(model_list, 0x1c);
        void* entry = nullptr;
        if (static_cast<u32>(static_cast<s32>(idx0)) < cap) {
            void* buf = detail::readPtr(model_list, 0x24);
            entry = detail::readPtr(buf, static_cast<s32>(idx0) * 4);
        }
        void* model = detail::readPtr(entry, 0x0);
        detail::vcallAt<void>(model, 0x74, 0x74, mtx.ptr(), static_cast<s32>(idx1));
        botw::abi::call<void>(0x03c6fdb4u, mtx.ptr(), detail::readPtr(this, 0x90),
                              target_pos.ptr());
    } else {
        botw::abi::call<void>(0x03c6fe5cu, detail::fieldPtr(cur_actor, 0x1f8), mtx.ptr());
        botw::abi::call<void>(0x03c6fdb4u, mtx.ptr(), detail::readPtr(this, 0x90),
                              target_pos.ptr());
    }

    const f32 eat_radius = detail::readField<f32>(detail::readPtr(this, 0x84), 0x0);
    botw::abi::call<void>(0x02b53744u, detail::fieldPtr(this, 0xbc), target_pos.ptr(), eat_radius);
    const f32 eat_radius2 = detail::readField<f32>(detail::readPtr(this, 0x84), 0x0);
    botw::abi::call<void>(0x02b53964u, detail::fieldPtr(this, 0xbc), detail::readPtr(this, 0x0),
                          target_pos.ptr(), eat_radius2);
}

void SandwormTackleMove::loadParams_() {
    botw::abi::call<void>(0x0241b7c4u, this); // base::loadParams_
    getStaticParam(&mTargetSandOffset_s, "TargetSandOffset");
    getStaticParam(&mSandOffsetSpeed_s, "SandOffsetSpeed");
    getStaticParam(&mEatRadius_s, "EatRadius");
    getStaticParam(&mEatNode_s, "EatNode");
    getStaticParam(&mEatOffset_s, "EatOffset");
}

bool SandwormTackleMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a3f0u, 0x1048a3ecu, 0x10098334u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a3e8u, 0x1048a3e4u, 0x100982c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489c30u, 0x10489c34u, 0x100982b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100982a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10098294u>>(type);
}

bool SandwormTackleMove::isFailed() const { return false; }

bool SandwormTackleMove::init_(sead::Heap* heap) {
    u32 res_1 = botw::abi::call<u32>(0x0241b690u, this, heap);
    if (res_1 == 0) {
        return false;
    }
    u32 res_2 = botw::abi::call<u32>(0x02b534e4u, detail::fieldPtr(this, 0xbc), heap);
    if (res_2 != 0) {
        return true;
    }
    return false;
}

BOTW_EXPORT(0x02397b40, &SandwormTackleMove::init_);
BOTW_EXPORT(0x02397e54, &SandwormTackleMove::calc_);
BOTW_EXPORT(0x023985b0, &SandwormTackleMove::loadParams_);

BOTW_EXPORT(0x02398a08, &SandwormTackleMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02398b48, &SandwormTackleMove::isFailed);

} // namespace uking::action
