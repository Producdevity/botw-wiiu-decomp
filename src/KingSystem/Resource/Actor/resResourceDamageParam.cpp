// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/Actor/resResourceDamageParam.h"

#include <cstring>

namespace ksys::res {

namespace {

#if BOTW_GUEST_LAYOUT
static constexpr u32 kHeapMgrInstance = 0x1046c8b0u;
static constexpr u32 kHeapMgrGetCurrentHeap = 0x030aa1acu;
static constexpr u32 kFormatFixedStr64Ctor = 0x035e58b8u;
static constexpr u32 kFormatFixedStrFormat = 0x030b0e10u;
static constexpr u32 kGetEnumMutex = 0x030ac724u;
static constexpr u32 kMutexLock = 0x030bb668u;
static constexpr u32 kMutexUnlock = 0x030bb69cu;
static constexpr u32 kEnumParseText = 0x030ac648u;
static constexpr u32 kAtExitRegister = 0x0420ce6cu;
static constexpr u32 kOsBlockMove = 0x04004fd0u;
static constexpr u32 kParamF32Vtable = 0x102ef964u;
static constexpr u32 kParamSafeStrVtable = 0x102ef9f4u;

template <s32 N>
void initEnumFixedString(sead::FixedSafeString<N>* dst, const char* src_cstr, u32 vtbl1, u32 vtbl2,
                         u32 atexit_node) {
    dst->mStringTop = dst->mBuffer;
    dst->mVtable = gptr<const void>::from_raw(0x10263950u);
    dst->mBufferSize = N;
    botw::abi::call<void>(0x030b0fbcu, dst);
    dst->mVtable = gptr<const void>::from_raw(vtbl1);

    botw::GuestLocal<sead::SafeString> src(src_cstr);
    u32 assure_fn = *botw::guest_to_host<be<u32>>(src->mVtable.raw() + 0x1cu);
    botw::abi::call<void>(assure_fn, src.ptr());
    const char* src_top = src->cstr();
    char* dst_top = const_cast<char*>(dst->cstr());
    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
    if (dst_top != src_top) {
        u32 assure_fn2 = *botw::guest_to_host<be<u32>>(src->mVtable.raw() + 0x1cu);
        botw::abi::call<void>(assure_fn2, src.ptr());
        const char* s = src->cstr();
        s32 len = 0;
        if (static_cast<u8>(*s) != nul) {
            while (true) {
                ++len;
                if (len > 0x80000) {
                    len = 0;
                    break;
                }
                ++s;
                if (static_cast<u8>(*s) == nul)
                    break;
            }
        }
        const s32 buf_size = static_cast<s32>(dst->mBufferSize);
        if (len >= buf_size)
            len = buf_size - 1;
        botw::abi::call<void>(kOsBlockMove, dst_top, src_top, static_cast<u32>(len), 0u);
        *botw::guest_to_host<char>(dst->mStringTop.raw() + static_cast<u32>(len)) =
            static_cast<char>(nul);
    }
    dst->mVtable = gptr<const void>::from_raw(vtbl2);
    botw::abi::call<void>(kAtExitRegister, botw::guest_to_host<void>(atexit_node));
}

template <s32 N, s32 Count>
const char* getEnumText(s32 idx, u32 guard_ptr_addr, u32 table_ptr_addr, u32 table_storage_addr,
                        u32 guard_str_addr, u32 str_storage_addr, u32 rodata_text_addr, u32 vtbl1,
                        u32 vtbl2, u32 atexit_node) {
    auto* guard_ptr = botw::guest_to_host<be<u32>>(guard_ptr_addr);
    auto* table_ptr = botw::guest_to_host<gptr<gptr<const char>>>(table_ptr_addr);
    if (static_cast<u32>(*guard_ptr) == 0u) {
        *guard_ptr = 1u;
        *table_ptr = nullptr;
    }
    if (static_cast<u32>(idx) >= static_cast<u32>(Count))
        return nullptr;

    if (!static_cast<gptr<const char>*>(*table_ptr)) {
        void* mutex = botw::abi::call<void*>(kGetEnumMutex);
        botw::abi::call<void>(kMutexLock, mutex);
        if (!static_cast<gptr<const char>*>(*table_ptr)) {
            auto* guard_str = botw::guest_to_host<be<u32>>(guard_str_addr);
            auto* fixed_str = botw::guest_to_host<sead::FixedSafeString<N>>(str_storage_addr);
            if (static_cast<u32>(*guard_str) == 0u) {
                *guard_str = 1u;
                initEnumFixedString<N>(fixed_str, botw::guest_to_host<const char>(rodata_text_addr),
                                       vtbl1, vtbl2, atexit_node);
            }
            u32 assure_fn = *botw::guest_to_host<be<u32>>(fixed_str->mVtable.raw() + 0x1cu);
            botw::abi::call<void>(assure_fn, fixed_str);
            const char* s = fixed_str->cstr();
            const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
            s32 len = 0;
            if (static_cast<u8>(*s) != nul) {
                while (true) {
                    ++len;
                    if (len > 0x80000) {
                        len = 0;
                        break;
                    }
                    ++s;
                    if (static_cast<u8>(*s) == nul)
                        break;
                }
            }
            if (len == N - 1) {
                u32 assure_fn2 = *botw::guest_to_host<be<u32>>(fixed_str->mVtable.raw() + 0x1cu);
                botw::abi::call<void>(assure_fn2, fixed_str);
                botw::abi::call<void>(kEnumParseText, botw::guest_to_host<void>(table_storage_addr),
                                      fixed_str->cstr(), static_cast<u32>(Count));
            }
            *table_ptr = gptr<gptr<const char>>::from_raw(table_storage_addr);
        }
        botw::abi::call<void>(kMutexUnlock, mutex);
    }
    return (*table_ptr)[idx];
}

inline const char* getDamageSourceText(s32 idx) {
    return getEnumText<75, DamageParam::kDamageSourceCount>(
        idx, 0x104868b0u, 0x10495ab0u, 0x10495ab4u, 0x104868b4u, 0x10495a58u, 0x102efa84u,
        0x102ef874u, 0x102ef8a4u, 0x1047afd8u);
}

inline const char* getDamageSizeText(s32 idx) {
    return getEnumText<24, DamageParam::kDamageSizeCount>(
        idx, 0x104868b8u, 0x10495b10u, 0x10495b00u, 0x104868bcu, 0x10495adcu, 0x102ef94cu,
        0x102ef70cu, 0x102ef72cu, 0x1047afe4u);
}
#endif

template <typename T>
void initDamageScalarParam5(agl::utl::Parameter<T>* self, const be<T>* value,
                            const sead::SafeString* name, const sead::SafeString* label,
                            const sead::SafeString* meta, agl::utl::IParameterObj* obj) {
    self->initializeListNode(*name, *label, *meta, obj);
    if constexpr (std::is_same_v<T, bool>) {
        u8 raw{};
        std::memcpy(&raw, value, 1);
        std::memcpy(&self->mValue, &raw, 1);
    } else if constexpr (std::is_same_v<T, f32>) {
        self->mValue = static_cast<f32>(static_cast<f64>(static_cast<f32>(*value)));
    } else {
        self->mValue = static_cast<T>(*value);
    }
}

[[maybe_unused]] void initDamageSafeStringParam4(agl::utl::Parameter<sead::SafeString>* self,
                                                 const sead::SafeString* value,
                                                 const sead::SafeString* name,
                                                 const sead::SafeString* label,
                                                 agl::utl::IParameterObj* obj) {
    botw::GuestLocal<sead::SafeString> meta(botw::guest_rodata_cstr(""));
    self->initializeListNode(*name, *label, *meta, obj);
    self->mValue.mStringTop = value->mStringTop;
}

[[maybe_unused]] void initDamageSafeStringParam5(agl::utl::Parameter<sead::SafeString>* self,
                                                 const sead::SafeString* value,
                                                 const sead::SafeString* name,
                                                 const sead::SafeString* label,
                                                 const sead::SafeString* meta,
                                                 agl::utl::IParameterObj* obj) {
    self->initializeListNode(*name, *label, *meta, obj);
    self->mValue.mStringTop = value->mStringTop;
}

[[maybe_unused]] void
initDamageVec3Param5(agl::utl::Parameter<sead::Vector3f>* self, const sead::Vector3f* value,
                     const sead::SafeString* name, const sead::SafeString* label,
                     const sead::SafeString* meta, agl::utl::IParameterObj* obj) {
    self->initializeListNode(*name, *label, *meta, obj);
    self->mValue.x = static_cast<f32>(static_cast<f64>(static_cast<f32>(value->x)));
    self->mValue.y = static_cast<f32>(static_cast<f64>(static_cast<f32>(value->y)));
    self->mValue.z = static_cast<f32>(static_cast<f64>(static_cast<f32>(value->z)));
}

[[maybe_unused]] sead::Vector3f* constructDamageVec3(sead::Vector3f* self, f32 x, f32 y, f32 z) {
    if (!self) {
        self = botw::abi::call<sead::Vector3f*>(agl::utl::kOperatorNew,
                                                static_cast<u32>(sizeof(sead::Vector3f)));
        if (!self)
            return nullptr;
    }
    self->y = y;
    self->x = x;
    self->z = z;
    return self;
}

[[maybe_unused]] sead::FixedSafeString<64>*
constructFormatFixedStr64(sead::FixedSafeString<64>* self, const char* fmt) {
    if (!self) {
        self = botw::abi::call<sead::FixedSafeString<64>*>(
            agl::utl::kOperatorNew, static_cast<u32>(sizeof(sead::FixedSafeString<64>)));
        if (!self)
            return nullptr;
    }
#if BOTW_GUEST_LAYOUT
    self->mStringTop = self->mBuffer;
    self->mVtable = gptr<const void>::from_raw(0x10263950u);
    self->mBufferSize = 64;
    botw::abi::call<void>(0x030b0fbcu, self);
    self->mVtable = gptr<const void>::from_raw(0x102ef764u);
    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
    *const_cast<char*>(self->cstr()) = static_cast<char>(nul);
    self->mVtable = gptr<const void>::from_raw(0x102ef8dcu);
    struct VaList {
        u8 gpr;
        u8 fpr;
        u8 pad[2];
        be<u32> overflow_arg_area;
        be<u32> reg_save_area;
    };
    botw::GuestLocal<VaList> va_list;
    va_list->gpr = 2;
    va_list->fpr = 0;
    botw::abi::call<void>(0x030b0df8u, self, fmt, va_list.ptr());
#else
    (void)fmt;
#endif
    return self;
}

} // namespace

bool DamageParam::parse_(u8* data, u32, void* heap) {
#if BOTW_GUEST_LAYOUT
    auto alloc_from_heap = [](void* h, u32 size) -> void* {
        if (!h) {
            void* mgr = *botw::guest_to_host<gptr<void>>(kHeapMgrInstance);
            h = botw::abi::call<void*>(kHeapMgrGetCurrentHeap, mgr);
        }
        const u32 vtbl = *botw::guest_to_host<be<u32>>(botw::host_to_guest(h) + 0xcu);
        const u32 alloc_fn = *botw::guest_to_host<be<u32>>(vtbl + 0x34u);
        return botw::abi::call<void*>(alloc_fn, h, size, 4u);
    };

    if (auto* rate_buf = static_cast<agl::utl::Parameter<f32>*>(
            alloc_from_heap(heap, static_cast<u32>(sizeof(agl::utl::Parameter<f32>) * 10)))) {
        for (s32 i = 0; i < 10; ++i)
            rate_buf[i].constructBase(kParamF32Vtable);
        mDamageRateBuffer.mBuffer = rate_buf;
        mDamageRateBuffer.mSize = 10;
    }

    if (auto* type_buf = static_cast<agl::utl::Parameter<sead::SafeString>*>(alloc_from_heap(
            heap, static_cast<u32>(sizeof(agl::utl::Parameter<sead::SafeString>) * 40)))) {
        for (s32 i = 0; i < 40; ++i) {
            type_buf[i].constructBase(kParamSafeStrVtable);
            type_buf[i].mValue.mStringTop = botw::guest_to_host<const char>(0x10263a00u);
            type_buf[i].mValue.mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
        }
        mDamageTypeBuffer.mBuffer = type_buf;
        mDamageTypeBuffer.mSize = 40;
    }

    botw::GuestLocal<sead::FixedSafeString<64>> str;
    botw::abi::call<void>(kFormatFixedStr64Ctor, str.ptr(),
                          botw::guest_to_host<const char>(0x102efb00u));

    for (s32 i = 0; i < kDamageSourceCount; ++i) {
        const char* src_txt = getDamageSourceText(i);
        botw::abi::call<void>(kFormatFixedStrFormat, str.ptr(),
                              botw::guest_to_host<const char>(0x102efb01u), src_txt);
        auto& p = mDamageRateBuffer[static_cast<u32>(i)];
        botw::GuestLocal<sead::SafeString> empty(botw::guest_rodata_cstr(""));
        p.initializeListNode(*str, *empty, *empty, &mDamageRateObj);
        p.mValue = 1.0f;
    }

    for (s32 source = 0; source < kDamageSourceCount; ++source) {
        for (s32 size = 0; size < kDamageSizeCount; ++size) {
            const char* src_txt = getDamageSourceText(source);
            const char* size_txt = getDamageSizeText(size);
            botw::abi::call<void>(kFormatFixedStrFormat, str.ptr(),
                                  botw::guest_to_host<const char>(0x102efaf8u), src_txt, size_txt);
            auto& p = mDamageTypeBuffer[static_cast<u32>(source * 4 + size)];
            botw::GuestLocal<sead::SafeString> empty(botw::guest_rodata_cstr(""));
            p.initializeListNode(*str, *empty, *empty, &mReactionTableObj);
            if (source == 3) {
                p.mValue.mStringTop = botw::guest_to_host<const char>(0x102f0440u);
            } else if (size == 2 || size == 3 || source == 4 || source == 1) {
                p.mValue.mStringTop = botw::guest_to_host<const char>(0x102f0454u);
            } else if (size == 1) {
                p.mValue.mStringTop = botw::guest_to_host<const char>(0x102efb04u);
            } else {
                p.mValue.mStringTop = botw::guest_to_host<const char>(0x102f0440u);
            }
        }
    }
#else
    (void)heap;
#endif

#if BOTW_GUEST_LAYOUT
    const char* empty_str = botw::guest_to_host<const char>(0x102efb00u);
#else
    const char* empty_str = "";
#endif
    auto init_str_param = [&](agl::utl::Parameter<sead::SafeString>& param, const char* name,
                              agl::utl::IParameterObj* obj) {
        botw::GuestLocal<sead::SafeString> ss_name(botw::guest_rodata_cstr(name));
        botw::GuestLocal<sead::SafeString> ss_empty(empty_str);
        param.initializeListNode(*ss_name, *ss_empty, *ss_empty, obj);
        param.mValue.mStringTop = empty_str;
    };

    mBreakable.init(false, "Breakable", "", "", &mParametersObj);
    mHammerAffect.init(false, "HammerAffect", "", "", &mParametersObj);
    mWeakBreakerAffect.init(false, "WeakBreakerAffect", "", "", &mParametersObj);
    mChemicalAttackAffect.init(true, "ChemicalAttackAffect", "", "", &mParametersObj);
    mSpAffectRatio.init(1.0f, "SpAffectRatio", "", "", &mParametersObj);
    mSpAffectDamage.init(0, "SpAffectDamage", "", "", &mParametersObj);
    mVanishAffect.init(false, "VanishAffect", "", "", &mParametersObj);
    mIsCriticalBlowOff.init(true, "IsCriticalBlowOff", "", "", &mParametersObj);
    mIsAcceptAtkImpulse.init(false, "IsAcceptAtkImpulse", "", "", &mParametersObj);
    mIsCommonCalcImpuleDamage.init(true, "IsCommonCalcImpuleDamage", "", "", &mParametersObj);
    mIsHeavyBreak.init(false, "IsHeavyBreak", "", "", &mParametersObj);
    mImpulseThresholdLv0.init(-1.0f, "ImpulseThresholdLv0", "", "", &mParametersObj);
    mImpulseDamageLv0.init(0.0f, "ImpulseDamageLv0", "", "", &mParametersObj);
    mImpulseThresholdLv1.init(-1.0f, "ImpulseThresholdLv1", "", "", &mParametersObj);
    mImpulseDamageLv1.init(0.0f, "ImpulseDamageLv1", "", "", &mParametersObj);
    mImpulseThresholdLv2.init(-1.0f, "ImpulseThresholdLv2", "", "", &mParametersObj);
    mImpulseDamageLv2.init(0.0f, "ImpulseDamageLv2", "", "", &mParametersObj);
    mImpulseThresholdLv3.init(-1.0f, "ImpulseThresholdLv3", "", "", &mParametersObj);
    mImpulseDamageLv3.init(0.0f, "ImpulseDamageLv3", "", "", &mParametersObj);
    mImpulseThresholdLv4.init(-1.0f, "ImpulseThresholdLv4", "", "", &mParametersObj);
    mFallDamageStartHeight.init(10000.0f, "FallDamageStartHeight", "", "", &mParametersObj);
    mFallDamageMin.init(0, "FallDamageMin", "", "", &mParametersObj);
    mFallDamagePerMeter.init(0.0f, "FallDamagePerMeter", "", "", &mParametersObj);
    mFallDamageHighStart.init(-1.0f, "FallDamageHighStart", "", "", &mParametersObj);
    mFallDamageHighPerMeter.init(0, "FallDamageHighPerMeter", "", "", &mParametersObj);
    mFallDamageNoWaterDepth.init(-1.0f, "FallDamageNoWaterDepth", "", "", &mParametersObj);
    init_str_param(mWeakPointBone, "WeakPointBone", &mParametersObj);
    mWeakPointCalcArea.init(0.0f, "WeakPointCalcArea", "", "", &mParametersObj);
    mWeakPointCalcOffset.init(sead::Vector3f::zero(), "WeakPointCalcOffset", "", "",
                              &mParametersObj);
    mWeakPointArea.init(0.0f, "WeakPointArea", "", "", &mParametersObj);
    mWeakPointOffset.init(sead::Vector3f::zero(), "WeakPointOffset", "", "", &mParametersObj);
    mWeakPointRatio.init(4.0f, "WeakPointRatio", "", "", &mParametersObj);
    mWeakPointNoUIFlag.init(false, "WeakPointNoUIFlag", "", "", &mParametersObj);
    init_str_param(mWeakPointBone2, "WeakPointBone2", &mParametersObj);
    mWeakPointCalcArea2.init(0.0f, "WeakPointCalcArea2", "", "", &mParametersObj);
    mWeakPointCalcOffset2.init(sead::Vector3f::zero(), "WeakPointCalcOffset2", "", "",
                               &mParametersObj);
    mWeakPointArea2.init(0.0f, "WeakPointArea2", "", "", &mParametersObj);
    mWeakPointOffset2.init(sead::Vector3f::zero(), "WeakPointOffset2", "", "", &mParametersObj);
    mWeakPointRatio2.init(1.0f, "WeakPointRatio2", "", "", &mParametersObj);
    mWeakPointNoUIFlag2.init(false, "WeakPointNoUIFlag2", "", "", &mParametersObj);
    mSillentKillMultRatio.init(1.0f, "SillentKillMultRatio", "", "", &mParametersObj);
    mSillentKillAddDamage.init(0, "SillentKillAddDamage", "", "", &mParametersObj);
    mIsDeadBurnout.init(false, "IsDeadBurnout", "", "", &mParametersObj);
    mIsMetamorBurnout.init(false, "IsMetamorBurnout", "", "", &mParametersObj);
    mIsMatamorFromTg.init(true, "IsMatamorFromTg", "", "", &mParametersObj);
    mBurnable.init(false, "Burnable", "", "", &mParametersObj);
    mBurnDamage.init(10, "BurnDamage", "", "", &mParametersObj);
    mBurnDamage2.init(-1, "BurnDamage2", "", "", &mParametersObj);
    mBurnDamage3.init(-1, "BurnDamage3", "", "", &mParametersObj);
    mBurnDamage4.init(-1, "BurnDamage4", "", "", &mParametersObj);
    mBurnDamage5.init(-1, "BurnDamage5", "", "", &mParametersObj);
    mBurnTime.init(10, "BurnTime", "", "", &mParametersObj);
    mBurnDamageInterval.init(-1, "BurnDamageInterval", "", "", &mParametersObj);
    mBurnContinuousDamage.init(0, "BurnContinuousDamage", "", "", &mParametersObj);
    mBurnCritical.init(false, "BurnCritical", "", "", &mParametersObj);
    mProofBurnAtSmallDamage.init(false, "ProofBurnAtSmallDamage", "", "", &mParametersObj);
    mIsDeadIce.init(false, "IsDeadIce", "", "", &mParametersObj);
    mIsMetamorIce.init(false, "IsMetamorIce", "", "", &mParametersObj);
    mIceable.init(false, "Iceable", "", "", &mParametersObj);
    mIceDamage.init(10, "IceDamage", "", "", &mParametersObj);
    mIceTime.init(10, "IceTime", "", "", &mParametersObj);
    mIceBreakableByAtk.init(true, "IceBreakableByAtk", "", "", &mParametersObj);
    mIceBreakDamageRatio.init(4.0f, "IceBreakDamageRatio", "", "", &mParametersObj);
    mIceCritical.init(false, "IceCritical", "", "", &mParametersObj);
    mProofIceAtSmallDamage.init(false, "ProofIceAtSmallDamage", "", "", &mParametersObj);
    mIsDeadElectric.init(false, "IsDeadElectric", "", "", &mParametersObj);
    mIsMetamorElectric.init(false, "IsMetamorElectric", "", "", &mParametersObj);
    mElectricable.init(false, "Electricable", "", "", &mParametersObj);
    mElectricDamage.init(0, "ElectricDamage", "", "", &mParametersObj);
    mElectricTime.init(10, "ElectricTime", "", "", &mParametersObj);
    mElecCancelableByAtk.init(false, "ElecCancelableByAtk", "", "", &mParametersObj);
    mProofElecAtSmallDamage.init(false, "ProofElecAtSmallDamage", "", "", &mParametersObj);
    mWetAffect.init(false, "WetAffect", "", "", &mParametersObj);
    mLightningAffect.init(true, "LightningAffect", "", "", &mParametersObj);
    mLightningDamage.init(999999, "LightningDamage", "", "", &mParametersObj);
    mGerudoHeroAffect.init(true, "GerudoHeroAffect", "", "", &mParametersObj);
    mGerudoHeroDamage.init(100, "GerudoHeroDamage", "", "", &mParametersObj);
    mGerudoHeroTime.init(300, "GerudoHeroTime", "", "", &mParametersObj);
    mGustAffect.init(true, "GustAffect", "", "", &mParametersObj);
    mDrownHeight.init(-1.0f, "DrownHeight", "", "", &mParametersObj);
    mDrownDamage.init(0, "DrownDamage", "", "", &mParametersObj);
    mColdWaterFrozenTime.init(-1, "ColdWaterFrozenTime", "", "", &mParametersObj);
    mColdWaterAffect.init(true, "ColdWaterAffect", "", "", &mParametersObj);
    mColdWaterDamage.init(0, "ColdWaterDamage", "", "", &mParametersObj);
    mColdWaterDamageInterval.init(-1, "ColdWaterDamageInterval", "", "", &mParametersObj);
    mColdWaterDamageStartDepth.init(0.0f, "ColdWaterDamageStartDepth", "", "", &mParametersObj);
    mColdWaterDamageIntervalDeep.init(-1, "ColdWaterDamageIntervalDeep", "", "", &mParametersObj);
    mColdWaterDamageDeepDepth.init(-1.0f, "ColdWaterDamageDeepDepth", "", "", &mParametersObj);
    mHotWaterBoiledTime.init(-1, "HotWaterBoiledTime", "", "", &mParametersObj);
    mHotWaterHealAffect.init(false, "HotWaterHealAffect", "", "", &mParametersObj);
    mHotWaterHeal.init(0, "HotWaterHeal", "", "", &mParametersObj);
    mHotWaterHealInterval.init(-1, "HotWaterHealInterval", "", "", &mParametersObj);
    mHotWaterHealStartDepth.init(0.0f, "HotWaterHealStartDepth", "", "", &mParametersObj);
    mHotWaterHealIntervalDeep.init(-1, "HotWaterHealIntervalDeep", "", "", &mParametersObj);
    mHotWaterHealDeepDepth.init(-1.0f, "HotWaterHealDeepDepth", "", "", &mParametersObj);
    mHotWaterChemCrit.init(false, "HotWaterChemCrit", "", "", &mParametersObj);
    mPoisonBogAffect.init(true, "PoisonBogAffect", "", "", &mParametersObj);
    mPoisonBogDamage.init(0, "PoisonBogDamage", "", "", &mParametersObj);
    mPoisonBogDamageInterval.init(-1, "PoisonBogDamageInterval", "", "", &mParametersObj);
    mLavaAffect.init(true, "LavaAffect", "", "", &mParametersObj);
    mLavaDamage.init(999999, "LavaDamage", "", "", &mParametersObj);
    mLavaDamageInterval.init(-1, "LavaDamageInterval", "", "", &mParametersObj);
    mLavaDeepDepth.init(-1.0f, "LavaDeepDepth", "", "", &mParametersObj);
    mLavaDeepDamage.init(999999, "LavaDeepDamage", "", "", &mParametersObj);
    mCurseAffect.init(false, "CurseAffect", "", "", &mParametersObj);
    mCurseDamage.init(30, "CurseDamage", "", "", &mParametersObj);
    mCurseInterval.init(60, "CurseInterval", "", "", &mParametersObj);
    mCurseContinuousDamage.init(5, "CurseContinuousDamage", "", "", &mParametersObj);
    mHeavySnowColdTime.init(-1, "HeavySnowColdTime", "", "", &mParametersObj);

    init_str_param(mKeyString, "Key", &mDamageTypeObj);

    auto add_obj = [](agl::utl::IParameterList& list, agl::utl::IParameterObj* obj,
                      const char* name) {
        botw::GuestLocal<sead::SafeString> ss(botw::guest_rodata_cstr(name));
        list.addObj(obj, *ss);
    };
    add_obj(mParamList, &mDamageRateObj, "DamageRate");
    add_obj(mParamList, &mReactionTableObj, "ReactionTable");
    add_obj(mParamList, &mParametersObj, "Parameters");
    add_obj(mParamList, &mDamageTypeObj, "DamageType");

    {
        botw::GuestLocal<sead::SafeString> ss(botw::guest_rodata_cstr("damage_param"));
        addList(&mParamList, *ss);
    }

    if (data) {
        botw::GuestLocal<agl::utl::ResParameterArchive> archive;
        auto* arc_ret = botw::abi::call<agl::utl::ResParameterArchive*>(
            agl::utl::kResParameterArchiveCtor, archive.ptr(), data);
        struct ArchiveArg {
            agl::utl::ResParameterArchive arc;
            be<u32> pad;
        };
        botw::GuestLocal<ArchiveArg> archive_copy;
        archive_copy->arc.mData = arc_ret->mData;
        archive_copy->pad = 0;
        applyResParameterArchiveVirtual(archive_copy->arc);
    }

    return true;
}

BOTW_EXPORT(0x035e1870, &DamageParam::parse_);
BOTW_EXPORT(0x035e58b8, &constructFormatFixedStr64);
BOTW_EXPORT(0x035e5a28, &initDamageSafeStringParam4);
BOTW_EXPORT(0x035e5a90, &initDamageScalarParam5<bool>);
BOTW_EXPORT(0x035e5ae0, &initDamageScalarParam5<f32>);
BOTW_EXPORT(0x035e5b30, &initDamageScalarParam5<s32>);
BOTW_EXPORT(0x035e5b80, &initDamageSafeStringParam5);
BOTW_EXPORT(0x035e5bd4, &initDamageVec3Param5);
BOTW_EXPORT(0x035e5c34, &constructDamageVec3);

} // namespace ksys::res
