// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiStalPartNormal.h"

#include <bit>
#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using StalActorNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1015ebdcu>;

void copyActorPosBits(sead::Vector3f& out, const void* actor) {
    u32 x = static_cast<u32>(fieldAt<be<u32>>(actor, 0x204u));
    u32 y = static_cast<u32>(fieldAt<be<u32>>(actor, 0x214u));
    u32 z = static_cast<u32>(fieldAt<be<u32>>(actor, 0x224u));
    out.x = std::bit_cast<f32>(x);
    out.y = std::bit_cast<f32>(y);
    out.z = std::bit_cast<f32>(z);
}

void copyMatrixTransBits(sead::Vector3f& out, const void* mtx) {
    u32 x = static_cast<u32>(fieldAt<be<u32>>(mtx, 0x0cu));
    u32 y = static_cast<u32>(fieldAt<be<u32>>(mtx, 0x1cu));
    u32 z = static_cast<u32>(fieldAt<be<u32>>(mtx, 0x2cu));
    out.x = std::bit_cast<f32>(x);
    out.y = std::bit_cast<f32>(y);
    out.z = std::bit_cast<f32>(z);
}

void clearStalPendingLink(u8* base) {
    fieldAt<u8>(base, 0x58u) = 0u;
    botw::abi::call<void>(0x0378da14u, base + 0x3cu);
    virtualCallThis<void>(base, 0x5cu, 2u, base + 0x3cu);
}

void resolveStalActorLink(void* access_out, const void* link_ptr) {
    fieldAt<u8>(access_out, 0x0u) = 0u;
    fieldAt<be<u32>>(access_out, 0x4u) = 0u;
    fieldAt<u8>(access_out, 0x8u) = 0u;
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(link_ptr, 0x4u))) == -1) {
        botw::abi::call<void>(0x031f9dc0u, access_out, 0u);
        return;
    }
    const u32 link_id = static_cast<u32>(fieldAt<be<u32>>(link_ptr, 0x0u));
    void* mgr = botw::abi::call<void*>(0x0378d87cu, link_id);
    void* proc = botw::abi::call<void*>(0x0378d8dcu, link_id,
                                        static_cast<u32>(fieldAt<be<u32>>(link_ptr, 0x4u)),
                                        static_cast<u32>(fieldAt<u8>(link_ptr, 0x8u)));
    if (proc != nullptr) {
        void* actor = dynamicCast<StalActorNode>(proc, 0xe8u);
        botw::abi::call<void>(0x031f9dc0u, access_out, actor);
    }
    if (mgr != nullptr)
        botw::abi::call<void>(0x030bb69cu, mgr);
}

void acquireStalSpinLock(void* lock_addr) {
#if BOTW_GUEST_LAYOUT
    auto* atomic_word = reinterpret_cast<u32*>(lock_addr);
    constexpr u32 kBeOne = std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
    u32 expected = 0u;
    while (!__atomic_compare_exchange_n(atomic_word, &expected, kBeOne, false, __ATOMIC_ACQUIRE,
                                        __ATOMIC_RELAXED)) {
        expected = 0u;
    }
#else
    (void)lock_addr;
#endif
}

void releaseStalSpinLock(void* lock_addr) {
#if BOTW_GUEST_LAYOUT
    auto* atomic_word = reinterpret_cast<u32*>(lock_addr);
    constexpr u32 kBeOne = std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
    u32 expected = kBeOne;
    while (!__atomic_compare_exchange_n(atomic_word, &expected, 0u, false, __ATOMIC_RELEASE,
                                        __ATOMIC_RELAXED)) {
        expected = kBeOne;
    }
#else
    (void)lock_addr;
#endif
}

} // namespace

StalPartNormal* StalPartNormal::construct(StalPartNormal* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<StalPartNormal*>(kOperatorNew, 0xa0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1015edc4u);

    auto* base = reinterpret_cast<u8*>(self);
    for (u32 off = 0x20u; off <= 0x2cu; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    botw::abi::call<void>(0x0378dca0u, base + 0x30u);

    botw::abi::call<void>(0x0378dca0u, base + 0x3cu);
    fieldAt<be<u32>>(self, 0x48u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x4cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x50u) = 0u;
    fieldAt<be<u32>>(self, 0x54u) = 0u;
    fieldAt<u8>(self, 0x58u) = 0u;
    fieldAt<be<u32>>(self, 0x5cu) = 0x101acf38u;
    botw::abi::call<void>(0x0378dca0u, base + 0x60u);
    fieldAt<be<u32>>(self, 0x6cu) = 0u;

    const u32 actor_raw = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0x70u) = actor_raw + 0x3d4u;
    fieldAt<be<u32>>(self, 0x74u) = 0x0800001fu;
    fieldAt<u8>(self, 0x78u) = 0u;
    fieldAt<be<u32>>(self, 0x7cu) = 0x1015ec24u;
    botw::abi::call<void>(0x0378dca0u, base + 0x80u);
    fieldAt<be<u32>>(self, 0x8cu) = 0u;

    const u32 f_val = static_cast<u32>(botw::global_at<be<u32>, 0x1015ec6cu>());
    fieldAt<be<u32>>(self, 0x90u) = f_val;
    fieldAt<be<u32>>(self, 0x94u) = f_val;
    fieldAt<be<u32>>(self, 0x98u) = f_val;
    fieldAt<u8>(self, 0x9cu) = 1u;
    fieldAt<u8>(self, 0x9du) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool StalPartNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dc84u, 0x1048dc88u, 0x1015ebccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015ebbcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015ebacu>>(type);
}

bool StalPartNormal::init_(sead::Heap* heap) { return true; }

void StalPartNormal::calc_() {
    auto* base = reinterpret_cast<u8*>(this);
    auto* child = vcallGetCurrentChild();
    const f32 zero = botw::global_at<be<f32>, 0x1015ed10u>();

    sead::Vector3f actor_pos{};
    copyActorPosBits(actor_pos, rawPtr(mActor));

    if (static_cast<f32>(fieldAt<be<f32>>(base, 0x90u)) > zero)
        botw::abi::call<void>(0x037924b4u, base + 0x90u);

    botw::abi::call<void>(0x028fcb90u, this);

    if (fieldAt<u8>(base, 0x58u) != 0u) {
        if (!aiIsChildChangeable(child) || botw::abi::call<u32>(0x0378da88u, base + 0x60u) == 0u) {
            clearStalPendingLink(base);
        } else {
            if (botw::abi::call<u32>(0x0378da88u, base + 0x30u) == 0u) {
                botw::abi::call<void>(0x0378dc60u, base + 0x30u, base + 0x60u);
                botw::abi::call<void>(0x02b74a10u, rawPtr(mActor), base + 0x30u);
                botw::abi::call<void>(0x028fd264u, this);
            } else if (botw::abi::call<u32>(0x0378daccu, base + 0x30u, base + 0x60u) == 0u) {
                botw::GuestLocal<LocalStorage<0x0cu>> link_copy{};
                botw::abi::call<void>(0x0378dca0u, link_copy.ptr());
                botw::abi::call<void>(0x0378dc60u, link_copy.ptr(), base + 0x60u);

                botw::GuestLocal<LocalStorage<0x0cu>> cand_access{};
                botw::GuestLocal<LocalStorage<0x0cu>> cur_access{};
                resolveStalActorLink(cand_access.ptr(), link_copy.ptr());
                resolveStalActorLink(cur_access.ptr(), base + 0x30u);

                sead::Vector3f self_pos{};
                copyActorPosBits(self_pos, rawPtr(mActor));

                sead::Vector3f cand_pos{};
                copyMatrixTransBits(cand_pos,
                                    botw::abi::call<const void*>(0x030e3a9cu, cand_access.ptr()));

                sead::Vector3f cur_pos{};
                copyMatrixTransBits(cur_pos,
                                    botw::abi::call<const void*>(0x030e3a9cu, cur_access.ptr()));

                const f32 d1x = cand_pos.x - self_pos.x;
                const f32 d1y = cand_pos.y - self_pos.y;
                const f32 d1z = cand_pos.z - self_pos.z;
                const f32 d1_sq = std::fmaf(d1z, d1z, std::fmaf(d1x, d1x, d1y * d1y));

                const f32 d2x = cur_pos.x - self_pos.x;
                const f32 d2y = cur_pos.y - self_pos.y;
                const f32 d2z = cur_pos.z - self_pos.z;
                const f32 d2_sq = std::fmaf(d2z, d2z, std::fmaf(d2x, d2x, d2y * d2y));

                if (d1_sq < d2_sq) {
                    botw::abi::call<void>(0x0378dc60u, base + 0x30u, link_copy.ptr());
                    botw::abi::call<void>(0x02b74a10u, rawPtr(mActor), base + 0x30u);
                }
                botw::abi::call<void>(0x031f9d70u, cur_access.ptr(), 2u);
                botw::abi::call<void>(0x031f9d70u, cand_access.ptr(), 2u);
                botw::abi::call<void>(0x0378da14u, link_copy.ptr());
            }

            if (aiIsCurrentChildRaw(this, botw::global_ptr_at<const char, 0x1015ed28u>())) {
                clearStalPendingLink(base);
                botw::abi::call<void>(0x028fd2e4u, this);
                return;
            }
            clearStalPendingLink(base);
        }
    }

    if (botw::abi::call<u32>(0x0378da88u, base + 0x30u) == 0u)
        botw::abi::call<void>(0x028fd050u, this, 1u);

    const bool child_finished = aiIsChildFinished(child);
    const bool child_failed = child_finished ? false : aiIsChildFailed(child);
    if (child_finished || child_failed) {
        if (aiIsCurrentChildRaw(this, botw::global_ptr_at<const char, 0x1015ed38u>())) {
            if (botw::abi::call<u32>(0x0378da88u, base + 0x30u) != 0u) {
                botw::abi::call<void>(0x028fd2e4u, this);
                return;
            }
            botw::abi::call<void>(0x028fcfc0u, this);
            return;
        }
        if (aiIsCurrentChildRaw(this, botw::global_ptr_at<const char, 0x1015ed50u>())) {
            botw::abi::call<void>(0x028fcfc0u, this);
            return;
        }
        const bool should_hold =
            aiIsCurrentChildRaw(this, botw::global_ptr_at<const char, 0x1015ed30u>()) &&
            aiIsChildFailed(child) && botw::abi::call<u32>(0x0378da88u, base + 0x30u) != 0u;
        if (should_hold) {
            botw::abi::call<void>(0x028fd50cu, this);
        } else if (botw::abi::call<u32>(0x0378da88u, base + 0x30u) != 0u) {
            botw::abi::call<void>(0x028fd2e4u, this);
        } else {
            botw::abi::call<void>(0x028fcfc0u, this);
        }
    }

    const bool update_dest =
        aiIsCurrentChildRaw(this, botw::global_ptr_at<const char, 0x1015ed30u>()) ||
        aiIsCurrentChildRaw(this, botw::global_ptr_at<const char, 0x1015ed38u>()) ||
        aiIsCurrentChildRaw(this, botw::global_ptr_at<const char, 0x1015ed60u>());
    if (!update_dest)
        return;

    if (botw::abi::call<u32>(0x0378da88u, base + 0x30u) == 0u) {
        botw::abi::call<void>(0x028fcfc0u, this);
        return;
    }

    botw::GuestLocal<LocalStorage<0x0cu>> target_access{};
    resolveStalActorLink(target_access.ptr(), base + 0x30u);

    botw::abi::call<const void*>(0x030e3a9cu, target_access.ptr());
    const void* target_mtx = botw::abi::call<const void*>(0x030e3a9cu, target_access.ptr());
    botw::GuestLocal<LocalStorage<0x34u>> out_vec_buf{};
    botw::abi::call<void>(0x028fcd40u, out_vec_buf.ptr(), this, target_mtx);

    botw::GuestLocal<sead::Vector3f> dest_pos{};
    const u32 dest_x_bits = static_cast<u32>(fieldAt<be<u32>>(out_vec_buf.ptr(), 0x0u));
    const u32 dest_y_bits = static_cast<u32>(fieldAt<be<u32>>(out_vec_buf.ptr(), 0x4u));
    const u32 dest_z_bits = static_cast<u32>(fieldAt<be<u32>>(out_vec_buf.ptr(), 0x8u));
    dest_pos->x = std::bit_cast<f32>(dest_x_bits);
    dest_pos->y = std::bit_cast<f32>(dest_y_bits);
    dest_pos->z = std::bit_cast<f32>(dest_z_bits);

    if (static_cast<f32>(fieldAt<be<f32>>(base, 0x90u)) > zero) {
        botw::abi::call<void>(0x028fd050u, this, 1u);
    } else {
        const f32 dx = std::bit_cast<f32>(dest_x_bits) - actor_pos.x;
        const f32 dz = std::bit_cast<f32>(dest_z_bits) - actor_pos.z;
        const f32 catch_area = static_cast<f32>(*rawPtr(mCatchArea_s));
        const f32 dist_xz_sq = std::fmaf(dx, dx, dz * dz);
        const f32 catch_sq = catch_area * catch_area;
        if (!(dist_xz_sq < catch_sq)) {
            botw::abi::call<void>(0x028fd050u, this, 1u);
        } else {
            f32 hi = catch_area;
            f32 lo = -catch_area;
            botw::GuestLocal<sead::Vector3f> min_v{};
            botw::GuestLocal<sead::Vector3f> max_v{};
            if (botw::abi::call<u32>(0x030e1e64u, target_access.ptr(), min_v.ptr(), max_v.ptr()) !=
                0u) {
                const f32 span_y = static_cast<f32>(max_v->y) - static_cast<f32>(min_v->y);
                const u8 actor_flag = fieldAt<u8>(rawPtr(mActor), 0x437u);
                const u8 self_flag = fieldAt<u8>(base, 0x9du);
                const f32 hi_scale = actor_flag != 0u ? botw::global_at<be<f32>, 0x1015ed14u>()
                                                      : botw::global_at<be<f32>, 0x1015ed18u>();
                const f32 cand_hi = span_y * hi_scale;
                hi = (cand_hi - hi >= 0.0f) ? cand_hi : hi;

                const f32 lo_scale = self_flag != 0u ? botw::global_at<be<f32>, 0x1015ed1cu>()
                                                     : botw::global_at<be<f32>, 0x1015ed20u>();
                const f32 cand_lo = -(span_y * lo_scale);
                lo = (cand_lo - lo >= 0.0f) ? lo : cand_lo;
            }
            const f32 dy = actor_pos.y - std::bit_cast<f32>(dest_y_bits);
            if (lo > dy || dy > hi) {
                botw::abi::call<void>(0x028fd050u, this, 1u);
            } else {
                acquireStalSpinLock(base + 0x8cu);
                botw::abi::call<void>(0x0378dce8u, base + 0x80u, rawPtr(mActor), 0u);
                botw::abi::call<void>(0x04005140u);
                releaseStalSpinLock(base + 0x8cu);

                if (botw::abi::call<u32>(0x030e0facu, target_access.ptr()) != 0u) {
                    void* proc = botw::abi::call<void*>(0x030e0414u, target_access.ptr());
                    botw::abi::call<void>(0x02b38984u, base + 0x70u, proc, 1u);
                    const u32 wait_bits =
                        static_cast<u32>(fieldAt<be<u32>>(rawPtr(mWaitTimer_s), 0x0u));
                    fieldAt<be<u32>>(base, 0x98u) = botw::global_at<be<u32>, 0x1015ed24u>();
                    fieldAt<be<u32>>(base, 0x94u) = wait_bits;
                    fieldAt<be<u32>>(base, 0x90u) = wait_bits;
                    botw::abi::call<void>(0x028fd050u, this, 0u);
                }
            }
        }
    }

    botw::GuestLocal<sead::SafeString> target_key(botw::global_ptr_at<const char, 0x1015ed44u>());
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter{};
    setter->delta = 0;
    setter->index = -1;
    setter->fn_or_vptr_off = 0x028fe698u;
    child->setDynamicParamImpl<0x028fe850u>(dest_pos.ptr(), target_key.ptr(), setter.ptr());
    botw::abi::call<void>(0x031f9d70u, target_access.ptr(), 2u);
}

void StalPartNormal::loadParams_() {
    getStaticParam(&mTerritoryArea_s, "TerritoryArea");
    getStaticParam(&mCatchArea_s, "CatchArea");
    getStaticParam(&mWaitTimer_s, "WaitTimer");
    getStaticParam(&mTgtOffset_s, "TgtOffset");
}

BOTW_EXPORT(0x028fc854, &StalPartNormal::construct);
BOTW_EXPORT(0x028fe9f0, &StalPartNormal::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028fcb88, &StalPartNormal::init_);
BOTW_EXPORT(0x028fd6e4, &StalPartNormal::calc_);
BOTW_EXPORT(0x028fe2ac, &StalPartNormal::loadParams_);

} // namespace uking::ai
