// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/Actor/resResourceRagdollBlendWeight.h"

#include "KingSystem/Resource/Actor/resResourceParserHelpers.h"

namespace ksys::res {

namespace {
#if BOTW_GUEST_LAYOUT
static constexpr u32 kFormatFixedStr32Ctor = 0x035e9a58u;
static constexpr u32 kSafeStringAssign = 0x030b0cb8u;
static constexpr u32 kParamF32Vtable = 0x102f1ec8u;
static constexpr u32 kParamSafeStrVtable = 0x102f1f58u;
static constexpr u32 kParamObjVtable = 0x102f1fe8u;
static constexpr u32 kParamListVtable = 0x102f2030u;

inline void constructSafeStrParam(agl::utl::Parameter<sead::SafeString>* param) {
    param->constructBase(kParamSafeStrVtable);
    detail::initSafeString(&param->mValue, botw::guest_to_host<const char>(0x10263a00u),
                           sead::SafeString::kWiiUVtable);
}
#endif
} // namespace

bool RagdollBlendWeight::parse_(u8* data, u32, void* heap) {
#if BOTW_GUEST_LAYOUT
    if (!data)
        return false;

    botw::GuestLocal<agl::utl::ResParameterArchive> arc;
    botw::abi::call<agl::utl::ResParameterArchive*>(agl::utl::kResParameterArchiveCtor, arc.ptr(),
                                                    data);
    const u8* arc_base = static_cast<const u8*>(arc->mData.get());
    const u32 list_off = static_cast<u32>(*reinterpret_cast<const be<u32>*>(arc_base + 0x14));
    const u8* root = arc_base + list_off + 0x30;

    botw::GuestLocal<agl::utl::ResParameterList> root_wrap;
    root_wrap->mPtr = reinterpret_cast<agl::utl::ResParameterListData*>(const_cast<u8*>(root));

    if (root) {
        const u32 hdr = static_cast<u32>(*reinterpret_cast<const be<u32>*>(root + 0x04));
        const s32 state_count = static_cast<s32>((hdr >> 16) & 0xffffu);
        if (state_count > 0) {
            void* alloc_heap = detail::resolveHeap(heap);
            auto* states = static_cast<State*>(detail::heapAlloc(
                alloc_heap, static_cast<u32>(state_count) * static_cast<u32>(sizeof(State))));
            if (states) {
                for (s32 i = 0; i < state_count; ++i) {
                    State& st = states[i];
                    detail::constructParamListWithVtable(&st.list, kParamListVtable);
                    constructSafeStrParam(&st.state_key);
                    constructSafeStrParam(&st.system_key);
                    detail::constructParamObjWithVtable(&st.setting_obj, kParamObjVtable);
                    detail::constructParamListWithVtable(&st.input_weight_list, kParamListVtable);
                    st.input_weights.mSize = 0;
                    st.input_weights.mBuffer = nullptr;
                }
                mStates.mSize = state_count;
                mStates.mBuffer = states;
            }

            botw::GuestLocal<sead::FixedSafeString<32>> name_buf;
            botw::GuestLocal<sead::SafeString> val_ss;
            botw::GuestLocal<agl::utl::ResParameterList> state_wrap;

            const s32 total_states = static_cast<s32>(mStates.mSize);
            for (s32 i = 0; i < total_states; ++i) {
                State& st = mStates.mBuffer[i];

                botw::abi::call<void>(kFormatFixedStr32Ctor, name_buf.ptr(),
                                      detail::rodataStr<0x102f2088u>("%s%d"),
                                      detail::rodataStr<0x102f2090u>("State_"), i + 1);
                auto* state_list = detail::searchResList(*root_wrap, *name_buf);
                state_wrap->mPtr = state_list;

                if (state_list) {
                    detail::initSafeString(val_ss.ptr(), detail::rodataStr<0x102f2084u>(""),
                                           sead::SafeString::kWiiUVtable);
                    detail::initParamWithMeta(&st.state_key,
                                              detail::rodataStr<0x102f20dcu>("StateKey"),
                                              detail::rodataStr<0x102f20e8u>("ステートキー"),
                                              detail::rodataStr<0x102f2084u>(""), &st.setting_obj);
                    botw::abi::call<void>(kSafeStringAssign, &st.state_key.mValue, val_ss.ptr());

                    detail::initSafeString(val_ss.ptr(), detail::rodataStr<0x102f2084u>(""),
                                           sead::SafeString::kWiiUVtable);
                    detail::initParamWithMeta(&st.system_key,
                                              detail::rodataStr<0x102f20b8u>("SystemKey"),
                                              detail::rodataStr<0x102f20fcu>("システムキー"),
                                              detail::rodataStr<0x102f2084u>(""), &st.setting_obj);
                    botw::abi::call<void>(kSafeStringAssign, &st.system_key.mValue, val_ss.ptr());

                    if (auto* iw_list = detail::searchResList(
                            *state_wrap, detail::rodataStr<0x102f2098u>("InputWeightList"))) {
                        const u32 iw_hdr = static_cast<u32>(*reinterpret_cast<const be<u32>*>(
                            reinterpret_cast<const u8*>(iw_list) + 0x08));
                        const s32 iw_count = static_cast<s32>((iw_hdr >> 16) & 0xffffu);
                        if (iw_count > 0) {
                            void* iw_heap = detail::resolveHeap(heap);
                            auto* weights = static_cast<InputWeight*>(detail::heapAlloc(
                                iw_heap, static_cast<u32>(iw_count) *
                                             static_cast<u32>(sizeof(InputWeight))));
                            if (weights) {
                                for (s32 j = 0; j < iw_count; ++j) {
                                    InputWeight& iw = weights[j];
                                    constructSafeStrParam(&iw.rigid_name);
                                    iw.blend_rate.constructBase(kParamF32Vtable);
                                    detail::constructParamObjWithVtable(&iw.obj, kParamObjVtable);
                                }
                                st.input_weights.mBuffer = weights;
                                st.input_weights.mSize = iw_count;
                            }

                            const s32 num_iw = static_cast<s32>(st.input_weights.mSize);
                            for (s32 j = 0; j < num_iw; ++j) {
                                InputWeight& iw = st.input_weights.mBuffer[j];
                                detail::initSafeString(val_ss.ptr(),
                                                       detail::rodataStr<0x102f2084u>(""),
                                                       sead::SafeString::kWiiUVtable);
                                detail::initParamWithMeta(
                                    &iw.rigid_name, detail::rodataStr<0x102f20c4u>("RigidName"),
                                    detail::rodataStr<0x102f2110u>("ボーン名"),
                                    detail::rodataStr<0x102f2084u>(""), &iw.obj);
                                botw::abi::call<void>(kSafeStringAssign, &iw.rigid_name.mValue,
                                                      val_ss.ptr());

                                detail::initParamWithMeta(
                                    &iw.blend_rate, detail::rodataStr<0x102f20d0u>("BlendRate"),
                                    detail::rodataStr<0x102f20a8u>("ブレンド率"),
                                    detail::rodataStr<0x102f2084u>(""), &iw.obj);
                                iw.blend_rate.mValue = 1.0f;

                                botw::abi::call<void>(
                                    kFormatFixedStr32Ctor, name_buf.ptr(),
                                    detail::rodataStr<0x102f2088u>("%s%d"),
                                    detail::rodataStr<0x102f2120u>("InputWeight_"), j + 1);
                                st.input_weight_list.addObj(&iw.obj, *name_buf);
                            }
                        }
                    }
                }

                botw::abi::call<void>(kFormatFixedStr32Ctor, name_buf.ptr(),
                                      detail::rodataStr<0x102f207cu>("Setting"));
                st.list.addObj(&st.setting_obj, *name_buf);

                botw::abi::call<void>(kFormatFixedStr32Ctor, name_buf.ptr(),
                                      detail::rodataStr<0x102f2098u>("InputWeightList"));
                st.list.addList(&st.input_weight_list, *name_buf);

                botw::abi::call<void>(kFormatFixedStr32Ctor, name_buf.ptr(),
                                      detail::rodataStr<0x102f2088u>("%s%d"),
                                      detail::rodataStr<0x102f2090u>("State_"), i + 1);
                addList(&st.list, *name_buf);
            }
        }
    }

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

BOTW_EXPORT(0x035e8fbc, &RagdollBlendWeight::parse_);

} // namespace ksys::res
