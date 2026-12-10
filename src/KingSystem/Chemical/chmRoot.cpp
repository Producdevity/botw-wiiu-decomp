// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "container/seadBuffer.h"
#include "prim/seadSafeString.h"
#include "utility/aglResParameter.h"

namespace sead {
class Heap;
}

namespace ksys::chm {

class Root {
  public:
    struct Shape {
        u8 data[0x240];
    };
    BOTW_CHECK_SIZE(Shape, 0x240);

    struct Material {
        u8 data[0x10c];
    };
    BOTW_CHECK_SIZE(Material, 0x10c);

    void parse(const agl::utl::ResParameterList& list, sead::Heap* heap);

    BOTW_PAD(0x00, 0x2c);
    u8 mHeaderObj[0x28];
    be<s32> mShapeCount;
    u8 mShapesList[0x24];
    sead::Buffer<Shape> mShapes;
    sead::Buffer<Material> mMaterials;
};
BOTW_CHECK_OFFSET(Root, mHeaderObj, 0x2c);
BOTW_CHECK_OFFSET(Root, mShapeCount, 0x54);
BOTW_CHECK_OFFSET(Root, mShapesList, 0x58);
BOTW_CHECK_OFFSET(Root, mShapes, 0x7c);
BOTW_CHECK_OFFSET(Root, mMaterials, 0x84);

void Root::parse(const agl::utl::ResParameterList& list, sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    constexpr u32 kCalcHash = 0x03acfdbcu;
    constexpr u32 kSearchObjIndex = 0x03adf2c8u;
    constexpr u32 kSearchListIndex = 0x03adf278u;
    constexpr u32 kApplyResParamObj = 0x03ad51fcu;
    constexpr u32 kApplyResParamList = 0x03ad4c78u;
    constexpr u32 kGetCurrentHeap = 0x030aa1acu;
    constexpr u32 kHeapMgrInstance = 0x1046c8b0u;
    constexpr u32 kShapeCtor = 0x0386fe80u;
    constexpr u32 kMaterialCtor = 0x032aa448u;
    constexpr u32 kFormatFixedStr32Ctor = 0x032ab358u;
    constexpr u32 kAddObj = 0x03ad425cu;

    botw::GuestLocal<sead::SafeString> header_key(sead::SafeString::fromGuestAddr(0x102a3dd4u));
    const u32 header_hash = botw::abi::call<u32>(kCalcHash, header_key.ptr());
    const s32 header_idx = botw::abi::call<s32>(kSearchObjIndex, &list, header_hash);

    u32 header_obj_addr = 0u;
    if (header_idx != -1) {
        const u32 list_addr = list.mPtr.raw();
        const u16 obj_off =
            static_cast<u16>(*botw::guest_to_host<const be<u16>>(list_addr + 0x0au));
        header_obj_addr =
            list_addr + (static_cast<u32>(obj_off) << 2) + (static_cast<u32>(header_idx) << 3);
    }

    const f32 blend = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102a3d24u));
    botw::GuestLocal<be<u32>> res_obj(header_obj_addr);
    botw::GuestLocal<be<u32>> zero_flag(0u);
    botw::abi::call<void>(kApplyResParamObj, mHeaderObj, 0u, res_obj.ptr(), zero_flag.ptr(), 0u,
                          blend);

    const auto alloc_from_heap = [heap](u32 size) -> void* {
        sead::Heap* alloc_heap = heap;
        if (!alloc_heap) {
            auto* heap_mgr = botw::guest_to_host<gptr<void>>(kHeapMgrInstance)->get();
            alloc_heap = botw::abi::call<sead::Heap*>(kGetCurrentHeap, heap_mgr);
        }
        const u32 vtbl_addr = static_cast<u32>(
            *reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(alloc_heap) + 0x0c));
        const u32 try_alloc_fn =
            static_cast<u32>(*botw::guest_to_host<const be<u32>>(vtbl_addr + 0x34u));
        return botw::abi::call<void*>(try_alloc_fn, alloc_heap, size, 4u);
    };

    const s32 count = static_cast<s32>(mShapeCount);
    if (count != 0) {
        if (count > 0) {
            auto* shapes = static_cast<Shape*>(
                alloc_from_heap(static_cast<u32>(count) * static_cast<u32>(sizeof(Shape))));
            if (shapes) {
                for (s32 i = 0; i < count; ++i) {
                    Shape* s = shapes + i;
                    if (s)
                        botw::abi::call<void>(kShapeCtor, s);
                }
                mShapes.mBuffer = shapes;
                mShapes.mSize = count;
            }
        }

        const s32 mat_count = static_cast<s32>(mShapeCount);
        if (mat_count > 0) {
            auto* mats = static_cast<Material*>(
                alloc_from_heap(static_cast<u32>(mat_count) * static_cast<u32>(sizeof(Material))));
            if (mats) {
                for (s32 i = 0; i < mat_count; ++i) {
                    Material* m = mats + i;
                    if (m)
                        botw::abi::call<void>(kMaterialCtor, m);
                }
                mMaterials.mBuffer = mats;
                mMaterials.mSize = mat_count;
            }
        }
    }

    botw::GuestLocal<sead::SafeString> shapes_key(sead::SafeString::fromGuestAddr(0x102a3de4u));
    const u32 shapes_hash = botw::abi::call<u32>(kCalcHash, shapes_key.ptr());
    const s32 shapes_idx = botw::abi::call<s32>(kSearchListIndex, &list, shapes_hash);

    u32 shapes_list_addr = 0u;
    if (shapes_idx != -1) {
        const u32 list_addr = list.mPtr.raw();
        const u16 sub_off =
            static_cast<u16>(*botw::guest_to_host<const be<u16>>(list_addr + 0x06u));
        shapes_list_addr =
            list_addr + (static_cast<u32>(sub_off) << 2) + static_cast<u32>(shapes_idx) * 12u;
    }

    const u32 num_shapes = static_cast<u32>(mShapes.mSize);
    const u32 shapes_base = mShapes.mBuffer.raw();
    const u32 shapes_end = shapes_base + num_shapes * static_cast<u32>(sizeof(Shape));
    for (u32 cur = shapes_base; cur != shapes_end; cur += static_cast<u32>(sizeof(Shape))) {
        const u32 idx = (cur - shapes_base) / static_cast<u32>(sizeof(Shape));

        botw::GuestLocal<sead::FixedSafeString<32>> name(sead::SafeString::NoInitTag{});
        auto* shape_name = botw::abi::call<sead::SafeString*>(
            kFormatFixedStr32Ctor, name.ptr(), botw::guest_to_host<const char>(0x102a3df4u), idx);
        botw::abi::call<void>(kAddObj, mShapesList, botw::guest_to_host<void>(cur), shape_name);

        const u32 mat_base = mMaterials.mBuffer.raw();
        const u32 mat_addr = idx < static_cast<u32>(mMaterials.mSize)
                                 ? mat_base + idx * static_cast<u32>(sizeof(Material))
                                 : mat_base;
        auto* mat_name = botw::abi::call<sead::SafeString*>(
            kFormatFixedStr32Ctor, name.ptr(), botw::guest_to_host<const char>(0x102a3e00u), idx);
        botw::abi::call<void>(kAddObj, mShapesList, botw::guest_to_host<void>(mat_addr), mat_name);
    }

    botw::GuestLocal<be<u32>> res_list(shapes_list_addr);
    botw::abi::call<void>(kApplyResParamList, mShapesList, res_list.ptr());
#else
    (void)list;
    (void)heap;
#endif
}

BOTW_EXPORT(0x032aab64, &Root::parse);

} // namespace ksys::chm
