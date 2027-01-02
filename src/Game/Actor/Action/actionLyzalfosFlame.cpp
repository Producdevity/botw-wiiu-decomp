// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLyzalfosFlame.h"

#include <cmath>

#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

constexpr u32 kChemicalAttackEnterAddr = 0x0213ee8cu;
constexpr u32 kGetBaseProcLinkActorAddr = 0x0378de50u;
constexpr u32 kAcquireBaseProcLinkAddr = 0x0378dce8u;
constexpr u32 kGetGrabNodeNameAddr = 0x033943e0u;
constexpr u32 kSetMatrixRotPosAddr = 0x02000afcu;
constexpr u32 kAttachNodeBindAddr = 0x03798804u;
constexpr u32 kGetActorPosAddr = 0x0294ecd8u;
constexpr u32 kGetEmitterMtxAddr = 0x022efb40u;
constexpr u32 kPostEnterAddr = 0x022efcc8u;

constexpr u32 kActorTypeInitFlagAddr = 0x10485cd8u;
constexpr u32 kActorTypeInfoAddr = 0x10485cdcu;
constexpr u32 kActorTypeNameAddr = 0x1007b6d4u;
constexpr u32 kSafeStringVtableAddr = 0x10263910u;
constexpr u32 kVec3ZeroAddr = 0x10549dd0u;

constexpr f32 kTimerResetSeconds = 5.0f;
constexpr f32 kTimerStep = -1.0f;

inline void ensureTypeInfo(u32 flag_addr, u32 info_addr, u32 name_addr) {
    if (detail::readGlobal<u32>(flag_addr) == 0u) {
        detail::writeGlobal<u32>(flag_addr, 1u);
        detail::writeGlobal<u32>(info_addr, name_addr);
    }
}

inline bool isActorOfType(const void* actor, u32 info_addr) {
    if (actor == nullptr)
        return false;
    return detail::vcallAt<u32>(actor, 0xe8, 0xc, detail::globalPtr(info_addr)) != 0u;
}

inline f32 computeFlameTargetRate(s32 length_frame) {
    f32 frame = static_cast<f32>(length_frame);
    if (frame < 1.0f)
        frame = 1.0f;
    return 1.0f / frame;
}

inline void normalizeVec3(f32& x, f32& y, f32& z) {
    const f32 len_sq = std::fmaf(z, z, std::fmaf(x, x, y * y));
    if (len_sq > 0.0f) {
        const f32 inv = detail::invSqrt(len_sq);
        z *= inv;
        x *= inv;
        y *= inv;
    }
}

inline void setTimer(LyzalfosFlame::FlameTimer& timer, f32 current, f32 max, f32 step) {
    timer.current = current;
    timer.max = max;
    timer.step = step;
}

} // namespace

LyzalfosFlame* LyzalfosFlame::construct(LyzalfosFlame* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<LyzalfosFlame*>(detail::allocObject(0x150u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0213edc4u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1007b7f4u);

    for (s32 off = 0x58; off < 0x74; off += 4)
        detail::writeField<u32>(self, off, 0u);
    botw::abi::call<void>(0x0312534cu, detail::addOffset(self, 0x74));

    const u32 val_b73c = detail::readGlobal<u32>(0x1007b73cu);
    const u32 val_b740 = detail::readGlobal<u32>(0x1007b740u);
    for (s32 off = 0xe4; off < 0x120; off += 4)
        detail::writeField<u32>(self, off, val_b73c);
    for (s32 off = 0x120; off < 0x144; off += 12) {
        detail::writeField<u32>(self, off, val_b73c);
        detail::writeField<u32>(self, off + 4, val_b73c);
        detail::writeField<u32>(self, off + 8, val_b740);
    }

    detail::writeField<u32>(self, 0x144, 0u);
    detail::writeField<u32>(self, 0x148, 0u);
    detail::writeField<u8>(self, 0x14c, 0u);
    return self;
}

void LyzalfosFlame::loadParams_() {
    botw::abi::call<void>(0x0213efc0u, this); // uking::action::ChemicalAttack::loadParams_
    getStaticParam(&mLengthFrame_s, "LengthFrame");
    getStaticParam(&mAtResetTime_s, "AtResetTime");
    getStaticParam(&mAtChaseFrame_s, "AtChaseFrame");
    getStaticParam(&mBindGrabNodeIdx_s, "BindGrabNodeIdx");
    getStaticParam(&mChaseMax_s, "ChaseMax");
    getStaticParam(&mChaseRate_s, "ChaseRate");
    getStaticParam(&mOffsetRot_s, "OffsetRot");
}

bool LyzalfosFlame::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489a24u, 0x10489a20u, 0x1007b6e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c40u, 0x10487c44u, 0x1007b6b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c38u, 0x10487c3cu, 0x1007b6a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007b694u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007b684u>>(type);
}

bool LyzalfosFlame::init_(sead::Heap* heap) {
    u32 res_1 = botw::abi::call<u32>(0x0213ee88u, this, heap);
    if (res_1 == 0) {
        return false;
    }
    auto* gval_2 = detail::readGlobalPtr(0x104864c8u);
    if (gval_2 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return true;
        }
        u32 res_3 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104864ccu));
        if (res_3 == 0) {
            return true;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return true;
        }
        u16 val_4 = detail::readField<u16>(detail::ptrOf(mActor), 0x90c);
        detail::writeField<u16>(detail::ptrOf(mActor), 0x90c, static_cast<u16>((val_4 | 0x200u)));
        return true;
    } else {
        detail::writeGlobal<u32>(0x104864c8u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104864ccu, static_cast<u32>(0x1007b704u));
        if (detail::ptrOf(mActor) == nullptr) {
            return true;
        }
        u32 res_5 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104864ccu));
        if (res_5 == 0) {
            return true;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return true;
        }
        u16 val_6 = detail::readField<u16>(detail::ptrOf(mActor), 0x90c);
        detail::writeField<u16>(detail::ptrOf(mActor), 0x90c, static_cast<u16>((val_6 | 0x200u)));
        return true;
    }
}

void LyzalfosFlame::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(kChemicalAttackEnterAddr, this, params);

    void* actor = detail::ptrOf(mActor);
    void* target =
        botw::abi::call<void*>(kGetBaseProcLinkActorAddr, detail::addOffset(actor, 0x4b4), 0u, 0u);
    ensureTypeInfo(kActorTypeInitFlagAddr, kActorTypeInfoAddr, kActorTypeNameAddr);
    if (!isActorOfType(target, kActorTypeInfoAddr)) {
        target = nullptr;
    } else {
        const s32 node_idx = static_cast<s32>(*detail::ptrOf(mBindGrabNodeIdx_s));
        const void* node_name =
            botw::abi::call<const void*>(kGetGrabNodeNameAddr, target, node_idx);
        botw::GuestLocal<detail::LocalStorage<0x8u>> name_str{};
        detail::writeField<u32>(name_str.ptr(), 0x0, detail::readField<u32>(node_name, 0x0));
        detail::writeGuestPtr(name_str.ptr(), 0x4, kSafeStringVtableAddr);
        botw::abi::call<void>(kAcquireBaseProcLinkAddr, mNodeLink, target, 0u);
        detail::vcallAt<void>(mNodeLink, 0x14, 0x54, mNodeLink);
        detail::vcallAt<void>(name_str.ptr(), 0x4, 0x1c);
        mBindNodeName = detail::readField<u32>(name_str.ptr(), 0x0);
        mBindNodeIdxA = -1;
        mBindNodeIdxB = -1;
        botw::abi::call<void>(kSetMatrixRotPosAddr, mLocalBindMtx, detail::ptrOf(mOffsetRot_s),
                              detail::globalPtr(kVec3ZeroAddr));
        mBindMode = 3u;
        botw::abi::call<void>(kAttachNodeBindAddr, detail::ptrOf(mActor), mNodeLink);
    }

    mLength = 0.0f;
    mLengthRate = computeFlameTargetRate(static_cast<s32>(*detail::ptrOf(mLengthFrame_s)));
    mFieldF4 = 1.0f;
    mFieldF8 = 1.0f;
    mScale = 1.0f;

    botw::GuestLocal<detail::LocalStorage<0x30u>> emitter_mtx{};
    botw::abi::call<void>(kGetEmitterMtxAddr, this, emitter_mtx.ptr());
    mStartPos.x = detail::readField<f32>(emitter_mtx.ptr(), 0x0c);
    mStartPos.y = detail::readField<f32>(emitter_mtx.ptr(), 0x1c);
    mStartPos.z = detail::readField<f32>(emitter_mtx.ptr(), 0x2c);
    if (target != nullptr) {
        const void* target_pos = botw::abi::call<const void*>(kGetActorPosAddr, target);
        mStartPos.y = detail::readField<f32>(target_pos, 0x4);
    }

    actor = detail::ptrOf(mActor);
    f32 dir_x = detail::readField<f32>(actor, 0x200);
    f32 dir_y = detail::readField<f32>(actor, 0x210);
    f32 dir_z = detail::readField<f32>(actor, 0x220);
    mDir.x = dir_x;
    mDir.y = dir_y;
    mDir.z = dir_z;
    normalizeVec3(dir_x, dir_y, dir_z);
    mDir.x = dir_x;
    mDir.y = dir_y;
    mDir.z = dir_z;

    mChase = 1.0f;
    setTimer(mChaseResetTimer, kTimerResetSeconds, kTimerResetSeconds, kTimerStep);
    setTimer(mHitResetTimer, 0.0f, 0.0f, kTimerStep);
    setTimer(mTimer138, 0.0f, 0.0f, kTimerStep);

    void* chem_comp = detail::vcallAt<void*>(actor, 0xe8, 0x30c);
    if (chem_comp != nullptr) {
        const u32 flags = detail::readField<u32>(chem_comp, 0x8);
        detail::writeField<u32>(chem_comp, 0x8, flags & ~0x20u);
    }

    botw::abi::call<void>(kPostEnterAddr, this);
    mIsShieldHit = 0u;
}

BOTW_EXPORT(0x022ef7f0, &LyzalfosFlame::construct);
BOTW_EXPORT(0x022efa88, &LyzalfosFlame::init_);
BOTW_EXPORT(0x022efd2c, &LyzalfosFlame::enter_);
BOTW_EXPORT(0x022f18f8, &LyzalfosFlame::loadParams_);

BOTW_EXPORT(0x022f1d14, &LyzalfosFlame::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
