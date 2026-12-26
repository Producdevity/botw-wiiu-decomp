// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonAttackWithEmitChemical.h"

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
    char mData[0x30]{};
};
BOTW_CHECK_SIZE(PartNameBuf, 0x30);

struct CreateDataBuf {
    be<u32> mFlag0{};
    u8 mParamPack[0xc4]{};
    be<u32> mVtable{};
};
BOTW_CHECK_SIZE(CreateDataBuf, 0xcc);

} // namespace

GanonAttackWithEmitChemical*
GanonAttackWithEmitChemical::construct(GanonAttackWithEmitChemical* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<GanonAttackWithEmitChemical*>(detail::allocObject(0x108u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0224c5c0u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x1005e8b4u);

    for (s32 off = 0x54; off <= 0x88; off += 4)
        detail::writeField<u32>(self, off, 0u);
    for (s32 off = 0x8c; off <= 0xa4; off += 8) {
        detail::writeGuestPtr(self, off, 0x10263a00u);
        detail::writeGuestPtr(self, off + 4, 0x10263910u);
    }
    detail::writeField<u32>(self, 0xac, 0u);
    detail::writeField<u32>(self, 0xb0, 0u);

    const u32 f_val = detail::readGlobal<u32>(0x1005e6dcu);
    detail::writeField<u32>(self, 0xb4, f_val);
    detail::writeField<u32>(self, 0xb8, f_val);
    detail::writeField<u32>(self, 0xbc, f_val);
    self->mPadC6[0] = 0u;
    self->mIsEmitting = 0u;
    self->mHasPlayedSE = 0u;
    self->mEmitCount = 0;

    botw::abi::call<void>(0x04211384u, detail::fieldPtr(self, 0xf8), 0x10u);
    for (s32 off = 0xf8; off <= 0x104; off += 4)
        detail::writeField<u32>(self, off, 0u);
    return self;
}

void GanonAttackWithEmitChemical::destroy(GanonAttackWithEmitChemical* self, u32 flags) {
    if (!self)
        return;

#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x1005e8b4u);
#endif

    if (detail::readGlobal<u32>(0x104867bcu) == 0u) {
        detail::writeGlobal<u32>(0x104867bcu, 1u);
        detail::writeGlobal<u32>(0x104867b8u, 0x1005e684u);
    }

    void* actor = detail::ptrOf(self->mActor);
    if (actor != nullptr &&
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104867b8u)) != 0u &&
        detail::ptrOf(self->mEmitNum_s) != nullptr) {
        s32 i = 0;
        while (i < static_cast<s32>(static_cast<u32>(static_cast<s32>(*self->mEmitNum_s)) << 1)) {
            self->mEmitPartsName_s.callAssureTermination();
            botw::GuestLocal<PartNameBuf> part_name{};
            botw::abi::call<void>(0x0223a814u, part_name.ptr(), detail::globalPtr(0x1005e6e0u),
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
                if (proc_id != -1) {
                    void* link_obj = detail::readPtr(link_elem2, 0);
                    void* lock = botw::abi::call<void*>(0x0378d87cu, link_obj);
                    const u8 link_flag = detail::readField<u8>(link_elem2, 8);
                    void* child = botw::abi::call<void*>(0x0378d8dcu, link_obj, proc_id,
                                                         static_cast<u32>(link_flag));
                    if (child != nullptr) {
                        if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                            detail::writeGlobal<u32>(0x10485cd8u, 1u);
                            detail::writeGlobal<u32>(0x10485cdcu, 0x1005e634u);
                        }
                        if (detail::vcallAt<u32>(child, 0xe8, 0x0c,
                                                 detail::globalPtr(0x10485cdcu)) == 0u) {
                            child = nullptr;
                        }
                    }
                    botw::abi::call<void>(0x031f9dc0u, proc_link.ptr(), child);
                    if (lock != nullptr)
                        botw::abi::call<void>(0x030bb69cu, lock);
                } else {
                    botw::abi::call<void>(0x031f9dc0u, proc_link.ptr(), nullptr);
                }
                botw::abi::call<void>(0x030e0984u, proc_link.ptr(), 0u);
                botw::abi::call<void>(0x031f9d70u, proc_link.ptr(), 2u);
                botw::abi::call<void>(0x03126cb0u, part_mgr, part_name.ptr());
            }
            ++i;
        }
    }

    botw::abi::call<void>(0x0224c6c0u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
}

bool GanonAttackWithEmitChemical::init_(sead::Heap* heap) {
    if (botw::abi::call<u32>(0x0224c714u, this, heap) == 0u)
        return false;
    if (botw::abi::call<u32>(0x0294ba8cu) != 0u)
        return true;

    botw::GuestLocal<CreateDataBuf> create_data{};
    create_data->mFlag0 = 0u;
    create_data->mVtable = 0x1005e654u;
    void* param_pack = create_data->mParamPack;
    botw::abi::call<void>(0x031f9818u, param_pack);

    {
        botw::GuestLocal<be<s32>> val(*mEmitAttackPower_s);
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x1005e6f0u));
        botw::abi::call<void>(0x031f9870u, param_pack, val.ptr(), key.ptr(), 4u, 0u);
    }
    {
        botw::GuestLocal<be<f32>> val(*mScaleTime_s);
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x1005e714u));
        botw::abi::call<void>(0x031f9870u, param_pack, val.ptr(), key.ptr(), 4u, 2u);
    }
    {
        botw::GuestLocal<be<s32>> val(*mEmitMinDamage_s);
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x1005e6fcu));
        botw::abi::call<void>(0x031f9870u, param_pack, val.ptr(), key.ptr(), 4u, 0u);
    }
    {
        botw::GuestLocal<be<s32>> val(*mChildCreateLimit_s);
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x1005e708u));
        botw::abi::call<void>(0x031f9870u, param_pack, val.ptr(), key.ptr(), 4u, 0u);
    }

    if (detail::readGlobal<u32>(0x104867bcu) == 0u) {
        detail::writeGlobal<u32>(0x104867bcu, 1u);
        detail::writeGlobal<u32>(0x104867b8u, 0x1005e684u);
    }

    void* actor = detail::ptrOf(mActor);
    if (actor != nullptr &&
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104867b8u)) != 0u) {
        s32 i = 0;
        while (i < static_cast<s32>(static_cast<u32>(static_cast<s32>(*mEmitNum_s)) << 1)) {
            mEmitPartsName_s.callAssureTermination();
            botw::GuestLocal<PartNameBuf> part_name{};
            botw::abi::call<void>(0x0223a814u, part_name.ptr(), detail::globalPtr(0x1005e6e8u),
                                  mEmitPartsName_s.cstr(), i);
            mEmitActorName_s.callAssureTermination();
            void* factory = detail::readGlobalPtr(0x1047c2b8u);
            void* heap_arg = detail::readPtr(detail::readGlobalPtr(0x10463f6cu), 0x10);
            void* spawned = botw::abi::call<void*>(0x037b5cb8u, factory, mEmitActorName_s.cstr(),
                                                   heap_arg, create_data.ptr(), 1u, 0u);
            if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                detail::writeGlobal<u32>(0x10485cd8u, 1u);
                detail::writeGlobal<u32>(0x10485cdcu, 0x1005e634u);
            }
            if (spawned != nullptr &&
                detail::vcallAt<u32>(spawned, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) != 0u) {
                void* part_mgr = detail::fieldPtr(actor, 0xbf0);
                botw::abi::call<void>(0x03126af4u, part_mgr, part_name.ptr(), heap);
                botw::abi::call<void>(0x03126e5cu, part_mgr, part_name.ptr(), spawned);
            }
            ++i;
        }
    }

    return true;
}

void GanonAttackWithEmitChemical::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0224c71cu, this, params);
    detail::writeField<u32>(this, 0xbc, detail::readGlobal<u32>(0x1005e6dcu));
    mEmitCount = 0;
    const f32 start_frame = static_cast<f32>(*detail::ptrOf(mEmitStartFrame_s));
    mEmitTimerDuration = start_frame;
    mEmitTimerCurrent = start_frame;
    mIsEmitting = 0u;
    mPadC6[0] = 0u;
    mHasPlayedSE = 0u;

    const u32 c0_lo = detail::readGlobal<u32>(0x1005e584u);
    const u32 c0_hi = detail::readGlobal<u32>(0x1005e588u);
    const u32 c1_lo = detail::readGlobal<u32>(0x1005e58cu);
    const u32 c1_hi = detail::readGlobal<u32>(0x1005e590u);
    const u32 c2_lo = detail::readGlobal<u32>(0x1005e594u);
    const u32 c2_hi = detail::readGlobal<u32>(0x1005e598u);

    detail::writeField<u32>(this, 0xc8, c1_lo);
    detail::writeField<u32>(this, 0xcc, c1_hi);
    detail::writeField<u32>(this, 0xd0, c0_lo);
    detail::writeField<u32>(this, 0xd4, c0_hi);
    detail::writeField<u32>(this, 0xf0, c1_lo);
    detail::writeField<u32>(this, 0xf4, c1_hi);
    detail::writeField<u32>(this, 0xd8, c2_lo);
    detail::writeField<u32>(this, 0xdc, c2_hi);
    detail::writeField<u32>(this, 0xe0, c0_lo);
    detail::writeField<u32>(this, 0xe4, c0_hi);
    detail::writeField<u32>(this, 0xe8, c0_lo);
    detail::writeField<u32>(this, 0xec, c0_hi);
}

void GanonAttackWithEmitChemical::calc_() {
    botw::abi::call<void>(0x0224cc90u, this);

    if (detail::readGlobal<u32>(0x10488f34u) == 0u) {
        detail::writeGlobal<u32>(0x10488f34u, 1u);
        detail::writeGlobal<u32>(0x10488f38u, 0x1005e694u);
    }

    void* actor = detail::ptrOf(mActor);
    if (actor == nullptr ||
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x10488f38u)) == 0u) {
        return;
    }

    if (((detail::readField<u32>(actor, 0xea4) >> 8) & 1u) == 0u)
        return;

    botw::GuestLocal<sead::SafeString> empty_str(sead::SafeString::fromGuestAddr(0x10263a00u));
    if (botw::abi::call<u32>(0x02953430u, detail::ptrOf(mActor), empty_str.ptr(), 0u, 0u) != 0u &&
        static_cast<u8>(mIsEmitting) == 0u) {
        mIsEmitting = 1u;
        const f32 start_frame = static_cast<f32>(*mEmitStartFrame_s);
        mEmitTimerCurrent = start_frame;
        mEmitTimerDuration = start_frame;
        mEmitTimerRate = -1.0f;
        botw::abi::call<void>(0x02239424u, this);
    }

    if (botw::abi::call<u32>(0x02239494u, this) != 0u) {
        mHasPlayedSE = 1u;
        botw::abi::call<void>(0x02239500u, this);
    } else {
        const s32 count = botw::abi::call<s32>(0x02c1998cu, detail::ptrOf(mActor));
        for (s32 idx = 0; idx < count; ++idx) {
            void* hit = botw::abi::call<void*>(0x02c19904u, detail::ptrOf(mActor), idx);
            if (hit != nullptr && ((detail::readField<u32>(hit, 0x18) >> 1) & 1u) != 0u) {
                mHasPlayedSE = 1u;
                botw::abi::call<void>(0x02239500u, this);
                break;
            }
        }
    }

    if (static_cast<u8>(mIsEmitting) == 0u)
        return;

    botw::abi::call<void>(0x037924b4u, &mEmitTimerCurrent);
    if (static_cast<f32>(mEmitTimerCurrent) > 1.1920928955078125e-07f)
        return;
    if (static_cast<s32>(*mEmitNum_s) <= static_cast<s32>(mEmitCount))
        return;

    if (static_cast<s32>(*mEmitInterval_s) > 0) {
        botw::abi::call<void>(0x02239704u, this, static_cast<s32>(mEmitCount));
        const f32 interval = static_cast<f32>(static_cast<s32>(*mEmitInterval_s));
        mEmitCount = static_cast<s32>(mEmitCount) + 1;
        mEmitTimerCurrent = interval;
        mEmitTimerDuration = interval;
        mEmitTimerRate = -1.0f;
    } else {
        botw::abi::call<void>(0x02239f58u, this);
    }
}

void GanonAttackWithEmitChemical::loadParams_() {
    botw::abi::call<void>(0x0224d174u, this); // uking::action::GanonWeaponNearAttack::loadParams_
    getStaticParam(&mEmitNum_s, "EmitNum");
    getStaticParam(&mEmitInterval_s, "EmitInterval");
    getStaticParam(&mEmitAttackPower_s, "EmitAttackPower");
    getStaticParam(&mEmitMinDamage_s, "EmitMinDamage");
    getStaticParam(&mChildCreateLimit_s, "ChildCreateLimit");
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
    getStaticParam(&mEmitBaseBoneName_s, "EmitBaseBoneName");
    getStaticParam(&mEmitPartsName_s, "EmitPartsName");
    getStaticParam(&mCallSEKeyAtAtOn_s, "CallSEKeyAtAtOn");
    getStaticParam(&mEmitActorSpeed_s, "EmitActorSpeed");
    getStaticParam(&mEmitBoneRotateOffset_s, "EmitBoneRotateOffset");
}

bool GanonAttackWithEmitChemical::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488f44u, 0x10488f48u, 0x1005e644u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488f3cu, 0x10488f40u, 0x1005e624u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005e5acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005e59cu>>(type);
}

BOTW_EXPORT(0x02238ccc, &GanonAttackWithEmitChemical::construct);
BOTW_EXPORT(0x02238e94, &GanonAttackWithEmitChemical::destroy);
BOTW_EXPORT(0x022390cc, &GanonAttackWithEmitChemical::init_);
BOTW_EXPORT(0x0223938c, &GanonAttackWithEmitChemical::enter_);
BOTW_EXPORT(0x02239fbc, &GanonAttackWithEmitChemical::calc_);
BOTW_EXPORT(0x0223a304, &GanonAttackWithEmitChemical::loadParams_);

BOTW_EXPORT(0x0223ac58, &GanonAttackWithEmitChemical::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
