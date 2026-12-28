// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/Actor/resResourceRagdollConfigList.h"

#include "KingSystem/Resource/Actor/resResourceParserHelpers.h"

namespace ksys::res {

namespace {

static constexpr ParamIOResourceVtables kRagdollConfigListVtables = {
    0x1033df58u, 0x1033dcc8u, 0x1033dcd8u, 0x1033dd08u,
    0x1033e148u, 0x1033e1f0u, 0x1033e210u, 0x1033e200u,
};

#if BOTW_GUEST_LAYOUT
static constexpr u32 kFormatFixedStr32Ctor = 0x0393c8fcu;
static constexpr u32 kSafeStringAssign = 0x030b0cb8u;
static constexpr u32 kNumImpulseParamsAddr = 0x102b3d48u;
static constexpr u32 kImpulseParamNamesAddr = 0x102b3d4cu;
static constexpr u32 kEmptyBssStrAddr = 0x10549fecu;

inline void constructSafeStrParam(agl::utl::Parameter<sead::SafeString>* param) {
    param->constructBase(RagdollConfigList::kParamSafeStrVtable);
    detail::initSafeString(&param->mValue, botw::guest_to_host<const char>(0x10263a00u),
                           sead::SafeString::kWiiUVtable);
}
#endif

} // namespace

RagdollConfigList::RagdollConfigList()
    : ParamIOResource("rgconfiglist", 0u, kRagdollConfigListVtables),
      mImpulseParamList(kListVtable), mCommonData(kObjVtable),
      mUpperLimitHeight(0.0f, "UpperLimitHight", "", "", &mCommonData, kParamF32Vtable),
      mLowerLimitHeight(0.0f, "LowerLimitHight", "", "", &mCommonData, kParamF32Vtable),
      mBodyParamList(kListVtable) {}

bool RagdollConfigList::parse_(u8* data, u32, void* heap) {
#if BOTW_GUEST_LAYOUT
    if (!data)
        return false;

    const s32 num_impulse = *botw::guest_to_host<be<s32>>(kNumImpulseParamsAddr);
    botw::GuestLocal<sead::SafeString> key_ss;
    botw::GuestLocal<sead::SafeString> val_ss;
    botw::GuestLocal<sead::FixedSafeString<32>> name_buf;

    if (num_impulse > 0) {
        void* alloc_heap = detail::resolveHeap(heap);
        auto* params = static_cast<ImpulseParam*>(detail::heapAlloc(
            alloc_heap, static_cast<u32>(num_impulse) * static_cast<u32>(sizeof(ImpulseParam))));
        if (params) {
            for (s32 i = 0; i < num_impulse; ++i) {
                ImpulseParam& ip = params[i];
                constructSafeStrParam(&ip.file_name);
                detail::constructParamObjWithVtable(&ip.obj, kObjVtable);
            }
            mImpulseParams.mSize = num_impulse;
            mImpulseParams.mBuffer = params;
        }
        if (!mImpulseParams.mBuffer)
            return false;

        for (s32 i = 0; i < num_impulse; ++i) {
            ImpulseParam& ip = mImpulseParams[static_cast<u32>(i)];
            ip.config = nullptr;
            detail::initSafeString(val_ss.ptr(), detail::rodataStr<0x1033e014u>(""),
                                   sead::SafeString::kWiiUVtable);
            detail::initParamWithMeta(&ip.file_name, detail::rodataStr<0x1033e06cu>("FileName"),
                                      detail::rodataStr<0x1033e078u>("データファイル名"),
                                      detail::rodataStr<0x1033e014u>(""), &ip.obj);
            botw::abi::call<void>(kSafeStringAssign, &ip.file_name.mValue, val_ss.ptr());

            const char* entry_name =
                botw::guest_to_host<const char>(kImpulseParamNamesAddr + static_cast<u32>(i) * 64u);
            botw::abi::call<void>(kFormatFixedStr32Ctor, name_buf.ptr(),
                                  detail::rodataStr<0x1033e018u>("%s%s"),
                                  detail::rodataStr<0x1033e020u>("ImpulseParam_"), entry_name);
            mImpulseParamList.addObj(&ip.obj, *name_buf);
        }
    }

    detail::initSafeString(key_ss.ptr(), detail::rodataStr<0x1033e094u>("ImpulseParamList"),
                           sead::SafeString::kWiiUVtable);
    addList(&mImpulseParamList, *key_ss);

    detail::initSafeString(key_ss.ptr(), detail::rodataStr<0x1033e0a8u>("CommonData"),
                           sead::SafeString::kWiiUVtable);
    addObj(&mCommonData, *key_ss);

    botw::GuestLocal<agl::utl::ResParameterArchive> arc;
    botw::abi::call<agl::utl::ResParameterArchive*>(agl::utl::kResParameterArchiveCtor, arc.ptr(),
                                                    data);
    const u8* arc_base = static_cast<const u8*>(arc->mData.get());
    const u32 list_off = static_cast<u32>(*reinterpret_cast<const be<u32>*>(arc_base + 0x14));
    const u8* root = arc_base + list_off + 0x30;

    botw::GuestLocal<agl::utl::ResParameterList> root_wrap;
    root_wrap->mPtr = reinterpret_cast<agl::utl::ResParameterListData*>(const_cast<u8*>(root));

    if (auto* bp_list =
            detail::searchResList(*root_wrap, detail::rodataStr<0x1033e030u>("BodyParamList"))) {
        const u32 bp_hdr = static_cast<u32>(
            *reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(bp_list) + 0x08));
        const s32 body_count = static_cast<s32>((bp_hdr >> 16) & 0xffffu);
        if (body_count > 0) {
            void* bp_heap = detail::resolveHeap(heap);
            auto* bodies = static_cast<BodyParam*>(detail::heapAlloc(
                bp_heap, static_cast<u32>(body_count) * static_cast<u32>(sizeof(BodyParam))));
            if (bodies) {
                for (s32 i = 0; i < body_count; ++i) {
                    BodyParam& bp = bodies[i];
                    detail::constructParamObjWithVtable(&bp, kBodyObjVtable);
                    constructSafeStrParam(&bp.rigid_name);
                    bp.friction_scale.constructBase(kParamF32Vtable);
                    bp.buoyancy_scale.constructBase(kParamF32Vtable);
                }
                mBodyParams.mSize = body_count;
                mBodyParams.mBuffer = bodies;
            }

            for (s32 i = 0; i < body_count; ++i) {
                BodyParam& bp = mBodyParams[static_cast<u32>(i)];
                detail::initParamWithMeta(&bp.rigid_name,
                                          detail::rodataStr<0x1033e040u>("RigidName"),
                                          detail::rodataStr<0x1033e040u>("RigidName"),
                                          detail::rodataStr<0x1033e040u>("RigidName"), &bp);
                botw::abi::call<void>(
                    kSafeStringAssign, &bp.rigid_name.mValue,
                    botw::guest_to_host<const sead::SafeString>(kEmptyBssStrAddr));

                detail::initParamWithMeta(&bp.friction_scale,
                                          detail::rodataStr<0x1033e04cu>("FrictionScale"),
                                          detail::rodataStr<0x1033e04cu>("FrictionScale"),
                                          detail::rodataStr<0x1033e04cu>("FrictionScale"), &bp);
                bp.friction_scale.mValue = 1.0f;

                detail::initParamWithMeta(&bp.buoyancy_scale,
                                          detail::rodataStr<0x1033e05cu>("BuoyancyScale"),
                                          detail::rodataStr<0x1033e05cu>("BuoyancyScale"),
                                          detail::rodataStr<0x1033e05cu>("BuoyancyScale"), &bp);
                bp.buoyancy_scale.mValue = 1.0f;

                botw::abi::call<void>(kFormatFixedStr32Ctor, name_buf.ptr(),
                                      detail::rodataStr<0x1033e0b4u>("BodyParam_%d"), i);
                mBodyParamList.addObj(&bp, *name_buf);
            }
        }
    }

    detail::initSafeString(key_ss.ptr(), detail::rodataStr<0x1033e030u>("BodyParamList"),
                           sead::SafeString::kWiiUVtable);
    addList(&mBodyParamList, *key_ss);

    {
        struct ArchiveArg {
            agl::utl::ResParameterArchive arc;
            be<u32> pad;
        };
        botw::GuestLocal<ArchiveArg> arc_arg;
        arc_arg->arc.mData = arc->mData;
        arc_arg->pad = 0;
        applyResParameterArchiveVirtual(arc_arg->arc);
    }

    return true;
#else
    (void)data;
    (void)heap;
    return false;
#endif
}

BOTW_EXPORT(0x0393bcf0, &RagdollConfigList::parse_);
BOTW_EXPORT(0x0393c4cc, &constructParamIOResource<RagdollConfigList>);

} // namespace ksys::res
