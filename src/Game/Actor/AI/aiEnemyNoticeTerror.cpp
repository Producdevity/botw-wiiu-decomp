// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/AI/aiEnemyNoticeTerror.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

using EnemyNoticeActorTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x100eef60u>;

bool isEnemyNoticeCurrentChild(const ksys::act::ai::Ai* self, u32 guest_str_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(guest_str_addr));
    return botw::abi::call<u32>(0x037b82e8u, self, key.ptr()) != 0u;
}

f32 invSqrtEnemyNotice(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    return std::fmaf(-est * est, x, three) * (est * half);
}

void extractEnemyNoticeTerrorPos(const void* info, sead::Vector3f* out_pos) {
    if (botw::abi::call<s32>(0x0378db34u, info) == 0) {
        detail::writeField<u32>(out_pos, 0x00, detail::readField<u32>(info, 0x0c));
        detail::writeField<u32>(out_pos, 0x04, detail::readField<u32>(info, 0x10));
        detail::writeField<u32>(out_pos, 0x08, detail::readField<u32>(info, 0x14));
        return;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> actor_access{};
    detail::writeField<u8>(actor_access.ptr(), 0x00, 0u);
    detail::writeField<u32>(actor_access.ptr(), 0x04, 0u);
    detail::writeField<u8>(actor_access.ptr(), 0x08, 0u);

    if (detail::readField<s32>(info, 0x04) == -1) {
        botw::abi::call<void>(0x031f9dc0u, actor_access.ptr(), 0u);
    } else {
        const u32 mgr_key = detail::readField<u32>(info, 0x00);
        void* handle_mgr = botw::abi::call<void*>(0x0378d87cu, mgr_key);
        void* proc =
            botw::abi::call<void*>(0x0378d8dcu, mgr_key, detail::readField<u32>(info, 0x04),
                                   detail::readField<u8>(info, 0x08));
        if (proc != nullptr) {
            const auto* actor_type = EnemyNoticeActorTypeNode::get();
            if (!detail::vcallAt<bool>(proc, 0xe8, 0x0c, actor_type))
                proc = nullptr;
            botw::abi::call<void>(0x031f9dc0u, actor_access.ptr(), proc);
        }
        if (handle_mgr != nullptr)
            botw::abi::call<void>(0x030bb69cu, handle_mgr);
    }

    const void* mtx = botw::abi::call<const void*>(0x030e3a9cu, actor_access.ptr());
    detail::writeField<u32>(out_pos, 0x00, detail::readField<u32>(mtx, 0x0c));
    detail::writeField<u32>(out_pos, 0x04, detail::readField<u32>(mtx, 0x1c));
    detail::writeField<u32>(out_pos, 0x08, detail::readField<u32>(mtx, 0x2c));
    botw::abi::call<void>(0x031f9d70u, actor_access.ptr(), 2u);
}

} // namespace

EnemyNoticeTerror* EnemyNoticeTerror::construct(EnemyNoticeTerror* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<EnemyNoticeTerror*>(detail::allocObject(0x78u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x100ef050u);

    for (s32 off = 0x20; off <= 0x30; off += 4)
        detail::writeField<u32>(self, off, 0u);

    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x34));
    detail::writeField<u8>(self, 0x4c, 0u);

    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x50));
    detail::writeField<u8>(self, 0x68, 0u);

    const u32 f_val = detail::readGlobal<u32>(0x100eef70u);
    detail::writeField<u32>(self, 0x70, 0u);
    detail::writeField<u32>(self, 0x6c, f_val);
    detail::writeField<u32>(self, 0x74, 0u);
    return self;
}

void EnemyNoticeTerror::loadParams_() {
    getStaticParam(&mWaitTime_s, "WaitTime");
    getStaticParam(&mNoWarnDist_s, "NoWarnDist");
    getStaticParam(&mNoWarnHeightMin_s, "NoWarnHeightMin");
    getStaticParam(&mNoWarnHeightMax_s, "NoWarnHeightMax");
    getStaticParam(&mNoTerrorDist_s, "NoTerrorDist");
}

bool EnemyNoticeTerror::init_(sead::Heap* heap) { return true; }

void EnemyNoticeTerror::leave_() {}

void EnemyNoticeTerror::calc_() {
    void* terror_a = detail::fieldPtr(this, 0x34);
    void* terror_b = detail::fieldPtr(this, 0x50);

    if ((detail::readField<u8>(this, 0x4c) & 1u) != 0u &&
        botw::abi::call<s32>(0x0378dacc, terror_a, terror_b) == 0 &&
        detail::readField<u8>(this, 0x4c) != detail::readField<u8>(this, 0x68)) {
        botw::abi::call<void>(0x0378dc60u, terror_b, terror_a);
        detail::writeField<u32>(this, 0x60, detail::readField<u32>(this, 0x44));
        detail::writeField<u32>(this, 0x5c, detail::readField<u32>(this, 0x40));
        detail::writeField<u8>(this, 0x68, detail::readField<u8>(this, 0x4c));
        detail::writeField<u32>(this, 0x64, detail::readField<u32>(this, 0x48));

        botw::GuestLocal<std::array<u8, 0x1c>> terror_copy{};
        botw::abi::call<void>(0x0378dca0u, terror_copy.ptr());
        detail::writeField<u8>(terror_copy.ptr(), 0x18, 0u);
        botw::abi::call<void>(0x0378dc60u, terror_copy.ptr(), terror_b);
        detail::writeField<u32>(terror_copy.ptr(), 0x0c, detail::readField<u32>(this, 0x5c));
        detail::writeField<u8>(terror_copy.ptr(), 0x18, detail::readField<u8>(this, 0x68));
        detail::writeField<u32>(terror_copy.ptr(), 0x14, detail::readField<u32>(this, 0x64));
        detail::writeField<u32>(terror_copy.ptr(), 0x10, detail::readField<u32>(this, 0x60));
        botw::abi::call<void>(0x0378da14u, terror_copy.ptr());
    }

    vcallSelf<void, 0x114u>(this, terror_a);

    if ((detail::readField<u8>(this, 0x4c) & 1u) == 0u &&
        botw::abi::call<s32>(0x025d1aa8u, this) != 0) {
        botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x6c),
                              detail::readGlobal<f32>(0x100eef9cu));
    } else {
        const u32 min_time = detail::readField<u32>(this, 0x70);
        const u32 max_time = detail::readField<u32>(this, 0x74);
        u32 picked = min_time;
        if (min_time != max_time) {
            const u32 rnd = botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr(0x1046c948u));
            picked = static_cast<u32>(
                         (static_cast<u64>(rnd) * static_cast<u64>(max_time - min_time)) >> 32) +
                     min_time;
        }
        const f64 biased =
            std::bit_cast<f64>((0x43300000ull << 32) | static_cast<u64>(picked ^ 0x80000000u));
        const f32 timer = static_cast<f32>(biased - detail::readGlobal<f64>(0x100eef78u));
        detail::writeField<f32>(this, 0x6c, timer);
    }

    ActionBase* child = vcallGetCurrentChild();
    botw::GuestLocal<sead::Vector3f> target_pos{};
    bool has_target_pos = false;
    if ((detail::readField<u8>(this, 0x4c) & 1u) != 0u) {
        extractEnemyNoticeTerrorPos(terror_a, target_pos.ptr());
        has_target_pos = true;
    } else if ((detail::readField<u8>(this, 0x68) & 1u) != 0u) {
        extractEnemyNoticeTerrorPos(terror_b, target_pos.ptr());
        has_target_pos = true;
    }

    if (has_target_pos) {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x100eefb0u));
        botw::GuestLocal<ksys::act::ai::GhsPmf> setter(ksys::act::ai::GhsPmf{0, -1, 0x025d3120u});
        child->setDynamicParamImpl<0x025d32e0u>(target_pos.ptr(), key.ptr(), setter.ptr());
    }

    const bool child_finished = detail::vcallAt<s32>(child, 0x0c, 0x2c) != 0;
    const f32 zero = detail::readGlobal<f32>(0x100eef70u);

    if (child_finished || detail::vcallAt<s32>(child, 0x0c, 0x24) != 0) {
        if (detail::readField<f32>(this, 0x6c) > zero) {
            if (isEnemyNoticeCurrentChild(this, 0x100eefbcu)) {
                vcallSelf<void, 0x11cu>(this);
                return;
            }
            if (isEnemyNoticeCurrentChild(this, 0x100eefa8u)) {
                botw::abi::call<void>(0x025d1ba0u, this);
                return;
            }
            return;
        }

        void* sub_comp = botw::abi::call<void*>(0x0294f338u, detail::ptrOf(mActor));
        if (sub_comp != nullptr)
            botw::abi::call<void>(0x02498e5cu, sub_comp, terror_a, 2u);
        setFinished();
        return;
    }

    if (detail::vcallAt<s32>(child, 0x0c, 0x34) == 0)
        return;

    if (!(detail::readField<f32>(this, 0x6c) > zero)) {
        void* sub_comp = botw::abi::call<void*>(0x0294f338u, detail::ptrOf(mActor));
        if (sub_comp != nullptr)
            botw::abi::call<void>(0x02498e5cu, sub_comp, terror_a, 2u);
        setFinished();
        return;
    }

    if (!isEnemyNoticeCurrentChild(this, 0x100eefc8u))
        return;

    void* actor = detail::ptrOf(mActor);
    const f32 dx =
        detail::readField<f32>(target_pos.ptr(), 0x00) - detail::readField<f32>(actor, 0x204);
    const f32 dy =
        detail::readField<f32>(target_pos.ptr(), 0x04) - detail::readField<f32>(actor, 0x214);
    const f32 dz =
        detail::readField<f32>(target_pos.ptr(), 0x08) - detail::readField<f32>(actor, 0x224);
    const f32 sq_len = std::fmaf(dx, dx, dz * dz);

    f32 inv = zero;
    if (sq_len > zero) {
        inv = invSqrtEnemyNotice(sq_len, detail::readGlobal<f32>(0x100eefa0u),
                                 detail::readGlobal<f32>(0x100eefa4u));
    }
    const f32 dist = inv * sq_len;
    if (dist < static_cast<f32>(*detail::ptrOf(mNoWarnDist_s)) &&
        static_cast<f32>(*detail::ptrOf(mNoWarnHeightMin_s)) < dy &&
        dy < static_cast<f32>(*detail::ptrOf(mNoWarnHeightMax_s))) {
        vcallSelf<void, 0x11cu>(this);
    }
}

bool EnemyNoticeTerror::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd84u, 0x1048bd88u, 0x100eef50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100eef40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100eef30u>>(type);
}

BOTW_EXPORT(0x025d15e4, &EnemyNoticeTerror::construct);
BOTW_EXPORT(0x025d2818, &EnemyNoticeTerror::loadParams_);

BOTW_EXPORT(0x025d18dc, &EnemyNoticeTerror::init_);
BOTW_EXPORT(0x025d1f08, &EnemyNoticeTerror::calc_);
BOTW_EXPORT(0x025d2814, &EnemyNoticeTerror::leave_);
BOTW_EXPORT(0x025d342c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025d3474, &EnemyNoticeTerror::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
