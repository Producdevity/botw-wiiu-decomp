// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossLswordAtkWithChemical.h"

#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct EmitProcLinkBuf {
    be<u8> mFlag0{};
    u8 mPad1[3]{};
    be<u32> mPtr4{};
    be<u8> mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(EmitProcLinkBuf, 0x0c);

struct PartNameBuf {
    char mData[0x2c]{};
};
BOTW_CHECK_SIZE(PartNameBuf, 0x2c);

void initEmptySafeString(sead::SafeString& str) {
#if BOTW_GUEST_LAYOUT
    str.mStringTop = gptr<const char>::from_raw(0x10263a00u);
    str.mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
#else
    str.mStringTop = "";
#endif
}

} // namespace

SiteBossLswordAtkWithChemical*
SiteBossLswordAtkWithChemical::construct(SiteBossLswordAtkWithChemical* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<SiteBossLswordAtkWithChemical*>(
            detail::allocObject(static_cast<u32>(sizeof(SiteBossLswordAtkWithChemical))));
        if (!self)
            return nullptr;
    }

    botw::abi::call<void>(0x023c6918u, self, arg);
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x100a1984u);
#endif

    self->mEmitNum_s = nullptr;
    self->mEmitInterval_s = nullptr;
    self->mEmitAttackDamage_s = nullptr;
    self->mEmitActorMinDamage_s = nullptr;
    self->mEmitOffsetFromParent_s = nullptr;
    self->mEmitIntervalDist_s = nullptr;
    self->mEmitIntervalRotate_s = nullptr;
    self->mEmitScale_s = nullptr;
    self->mEmitMaxScale_s = nullptr;
    self->mScaleTime_s = nullptr;
    self->mEmitStartFrame_s = nullptr;
    self->mEmitAngleFromParent_s = nullptr;
    self->mEmitActorSpeedRotate_s = nullptr;
    initEmptySafeString(self->mEmitActorName_s);
    initEmptySafeString(self->mEmitPartsName_s);
    initEmptySafeString(self->mCallSEKeyAtAtOn_s);
    self->mEmitActorSpeed_s = nullptr;

    self->mIsEmitting = 0u;
    self->mHasPlayedSE = 0u;
    self->mFlagDE = 0u;

    const f32 init_val = detail::readGlobal<f32>(0x100a17c4u);
    self->mEmitTimerCurrent = init_val;
    self->mEmitTimerDuration = init_val;
    self->mEmitTimerRate = init_val;

    self->mEmitCount = 0;
    self->mBoneHandle = nullptr;
    self->mEmitActiveFlags.mSize = 0;
    self->mEmitActiveFlags.mBuffer = nullptr;
    self->mEmitPositions.mSize = 0;
    self->mEmitPositions.mBuffer = nullptr;

    botw::abi::call<void>(0x04211384u, self->mSub104, 0x10u);
    std::memset(self->mSub104, 0, sizeof(self->mSub104));
    return self;
}

void SiteBossLswordAtkWithChemical::destroy(SiteBossLswordAtkWithChemical* self, u32 flags) {
    if (!self)
        return;

#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x100a1984u);
#endif

    if (detail::readGlobal<u32>(0x104867bcu) == 0u) {
        detail::writeGlobal<u32>(0x104867bcu, 1u);
        detail::writeGlobal<u32>(0x104867b8u, 0x100a176cu);
    }

    void* actor = detail::ptrOf(self->mActor);
    if (actor != nullptr &&
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104867b8u)) != 0u &&
        detail::ptrOf(self->mEmitNum_s) != nullptr) {
        const s32 count =
            static_cast<s32>(static_cast<u32>(static_cast<s32>(*self->mEmitNum_s)) << 1);
        for (s32 i = 0; i < count; ++i) {
            self->mEmitPartsName_s.callAssureTermination();
            botw::GuestLocal<PartNameBuf> part_name{};
            botw::abi::call<void>(0x023c6418u, part_name.ptr(), detail::globalPtr(0x100a17c8u),
                                  self->mEmitPartsName_s.cstr(), i);
            void* part_mgr = detail::fieldPtr(actor, 0xbf0);
            void* link_elem = botw::abi::call<void*>(0x031271f0u, part_mgr, part_name.ptr());
            if (botw::abi::call<u32>(0x0378da88u, link_elem) != 0u) {
                botw::GuestLocal<EmitProcLinkBuf> proc_link{};
                proc_link->mFlag0 = 0u;
                proc_link->mPtr4 = 0u;
                proc_link->mFlag8 = 0u;
                void* link_elem2 = botw::abi::call<void*>(0x031271f0u, part_mgr, part_name.ptr());
                const s32 proc_id = detail::readField<s32>(link_elem2, 4);
                if (proc_id == -1) {
                    botw::abi::call<void>(0x031f9dc0u, proc_link.ptr(), nullptr);
                } else {
                    void* link_obj = detail::readPtr(link_elem2, 0);
                    void* lock = botw::abi::call<void*>(0x0378d87cu, link_obj);
                    const u8 link_flag = detail::readField<u8>(link_elem2, 8);
                    void* child = botw::abi::call<void*>(0x0378d8dcu, link_obj, proc_id,
                                                         static_cast<u32>(link_flag));
                    if (child != nullptr) {
                        if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                            detail::writeGlobal<u32>(0x10485cd8u, 1u);
                            detail::writeGlobal<u32>(0x10485cdcu, 0x100a171cu);
                        }
                        if (detail::vcallAt<u32>(child, 0xe8, 0x0c,
                                                 detail::globalPtr(0x10485cdcu)) == 0u) {
                            child = nullptr;
                        }
                        botw::abi::call<void>(0x031f9dc0u, proc_link.ptr(), child);
                    }
                    if (lock != nullptr)
                        botw::abi::call<void>(0x030bb69cu, lock);
                }
                botw::abi::call<void>(0x030e0984u, proc_link.ptr(), 0u);
                botw::abi::call<void>(0x031f9d70u, proc_link.ptr(), 2u);
            }
            botw::abi::call<void>(0x03126cb0u, part_mgr, part_name.ptr());
        }
    }

    self->mBoneHandle = nullptr;
    if (void* flags_buf = detail::ptrOf(self->mEmitActiveFlags.mBuffer); flags_buf != nullptr) {
        void* heap =
            botw::abi::call<void*>(0x030a9eb8u, detail::readGlobalPtr(0x1046c8b0u), flags_buf);
        detail::vcallAt<void>(heap, 0x0c, 0x3c, flags_buf);
        self->mEmitActiveFlags.mSize = 0;
        self->mEmitActiveFlags.mBuffer = nullptr;
    }
    if (void* pos_buf = detail::ptrOf(self->mEmitPositions.mBuffer); pos_buf != nullptr) {
        void* heap =
            botw::abi::call<void*>(0x030a9eb8u, detail::readGlobalPtr(0x1046c8b0u), pos_buf);
        detail::vcallAt<void>(heap, 0x0c, 0x3c, pos_buf);
        self->mEmitPositions.mSize = 0;
        self->mEmitPositions.mBuffer = nullptr;
    }

    botw::abi::call<void>(0x023c6a2cu, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
}

bool SiteBossLswordAtkWithChemical::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a70cu, 0x1048a710u, 0x100a172cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a704u, 0x1048a708u, 0x100a170cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a1694u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a1684u>>(type);
}

void SiteBossLswordAtkWithChemical::loadParams_() {
    botw::abi::call<void>(0x023c730cu, this); // uking::action::SiteBossLswordAttack::loadParams_
    getStaticParam(&mEmitNum_s, "EmitNum");
    getStaticParam(&mEmitInterval_s, "EmitInterval");
    getStaticParam(&mEmitAttackDamage_s, "EmitAttackDamage");
    getStaticParam(&mEmitActorMinDamage_s, "EmitActorMinDamage");
    getStaticParam(&mEmitOffsetFromParent_s, "EmitOffsetFromParent");
    getStaticParam(&mEmitIntervalDist_s, "EmitIntervalDist");
    getStaticParam(&mEmitIntervalRotate_s, "EmitIntervalRotate");
    getStaticParam(&mEmitScale_s, "EmitScale");
    getStaticParam(&mEmitMaxScale_s, "EmitMaxScale");
    getStaticParam(&mScaleTime_s, "ScaleTime");
    getStaticParam(&mEmitStartFrame_s, "EmitStartFrame");
    getStaticParam(&mEmitAngleFromParent_s, "EmitAngleFromParent");
    getStaticParam(&mEmitActorSpeedRotate_s, "EmitActorSpeedRotate");
    getStaticParam(&mEmitActorName_s, "EmitActorName");
    getStaticParam(&mEmitPartsName_s, "EmitPartsName");
    getStaticParam(&mCallSEKeyAtAtOn_s, "CallSEKeyAtAtOn");
    getStaticParam(&mEmitActorSpeed_s, "EmitActorSpeed");
}

void SiteBossLswordAtkWithChemical::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr u32 kSiteBossLswordAttackEnter = 0x023c6a88u;
    botw::abi::call<void>(kSiteBossLswordAttackEnter, this, params);
    mFlagDE = 0;
    mEmitCount = 0;
    mIsEmitting = 0;
    mHasPlayedSE = 0;
    const f32 start_frame = *mEmitStartFrame_s;
    mEmitTimerDuration = start_frame;
    mEmitTimerRate = 0.0f;
    mEmitTimerCurrent = start_frame;
    const s32 flag_count = mEmitActiveFlags.size();
    for (s32 i = 0; i < flag_count; ++i)
        mEmitActiveFlags.mBuffer[i] = 0;
    const s32 position_count = mEmitPositions.size();
    for (s32 i = 0; i < position_count; ++i)
        mEmitPositions.mBuffer[i] = sead::Vector3f::zero();
}

BOTW_EXPORT(0x023c4520, &SiteBossLswordAtkWithChemical::construct);
BOTW_EXPORT(0x023c46f4, &SiteBossLswordAtkWithChemical::destroy);
BOTW_EXPORT(0x023c6814, &SiteBossLswordAtkWithChemical::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023c5f48, &SiteBossLswordAtkWithChemical::loadParams_);
BOTW_EXPORT(0x023c4e04, &SiteBossLswordAtkWithChemical::enter_);

} // namespace uking::action
