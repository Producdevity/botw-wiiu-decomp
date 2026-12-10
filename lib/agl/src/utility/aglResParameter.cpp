// Adapted from open-ead/agl (see CREDITS.md) and verified against Wii U v208.
#include "utility/aglResParameter.h"

#include "botw/abi.h"
#include "prim/seadSafeString.h"
#include "utility/aglParameter.h"

namespace agl::utl {

u32 ResParameter::getDataSize() const {
    ResParameterData* data = mPtr;
    const auto type = static_cast<ParameterType>(data->getType());
    switch (type) {
    case ParameterType::Bool:
    case ParameterType::F32:
    case ParameterType::Int:
    case ParameterType::U32:
        return 4u;
    case ParameterType::Vec2:
        return 8u;
    case ParameterType::Vec3:
        return 12u;
    case ParameterType::Vec4:
    case ParameterType::Color:
    case ParameterType::Quat:
        return 16u;
    case ParameterType::String32:
    case ParameterType::String64:
    case ParameterType::String256:
    case ParameterType::StringRef: {
        const char* str =
            reinterpret_cast<const char*>(reinterpret_cast<const u8*>(data) + data->getOffset());
#if BOTW_GUEST_LAYOUT
        botw::GuestLocal<sead::SafeString> ss(str);
        const u32 assure_fn = *botw::guest_to_host<be<u32>>(sead::SafeString::kWiiUVtable + 0x1Cu);
        botw::abi::call<void>(assure_fn, ss.ptr());
        const char* s = ss->cstr();
        const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
        u32 len = 0u;
        if (static_cast<u8>(*s) != nul) {
            while (true) {
                ++len;
                if (static_cast<s32>(len) > 0x80000) {
                    len = 0u;
                    break;
                }
                ++s;
                if (static_cast<u8>(*s) == nul)
                    break;
            }
        }
        return len + 1u;
#else
        u32 len = 0u;
        while (str[len] != '\0')
            ++len;
        return len + 1u;
#endif
    }
    case ParameterType::Curve1:
        return 1u * 0x80u;
    case ParameterType::Curve2:
        return 2u * 0x80u;
    case ParameterType::Curve3:
        return 3u * 0x80u;
    case ParameterType::Curve4:
        return 4u * 0x80u;
    case ParameterType::BufferInt:
    case ParameterType::BufferF32:
    case ParameterType::BufferU32: {
        const auto* count_ptr = reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(data) +
                                                                 data->getOffset() - 4u);
        return 4u * static_cast<u32>(*count_ptr);
    }
    case ParameterType::BufferBinary: {
        const auto* count_ptr = reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(data) +
                                                                 data->getOffset() - 4u);
        return static_cast<u32>(*count_ptr);
    }
    default:
        return 0u;
    }
}

s32 ResParameterObj::searchIndex(u32 param_hash) const {
    ResParameterObjData* data = mPtr;
    const s32 num = static_cast<s32>(data->getNumParameters());
    if (num <= 0)
        return -1;

    const auto* params = reinterpret_cast<const ResParameterData*>(
        reinterpret_cast<const u8*>(data) + data->getParametersOffset());
    for (s32 i = 0; i < num; ++i) {
        if (params[i].getParameterNameHash() == param_hash)
            return i;
    }
    return -1;
}

BOTW_EXPORT(0x03adea7c, &ResParameterObj::searchIndex);

} // namespace agl::utl
