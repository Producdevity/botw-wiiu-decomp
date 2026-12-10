// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "stream/seadStreamSpan64.h"

namespace sead {

namespace detail {

s64 seekStream64(StreamSpan64* self, s32 offset, u32 origin) {
    const s64 end = static_cast<s64>(self->mBaseOffset) + static_cast<s64>(self->mSize);
    s64 target = 0;
    switch (origin) {
    case 0:
        target = 0;
        break;
    case 1:
        target = static_cast<s64>(offset);
        break;
    case 2:
        target = static_cast<s64>(self->mPosition) + static_cast<s64>(offset);
        break;
    case 3:
        target = end - static_cast<s64>(offset);
        if (target < 0)
            target = 0;
        break;
    default:
        target = 0;
        break;
    }
    if (target > end)
        return -1;
    self->mPosition = target;
    return target;
}

[[maybe_unused]] s32 checkStreamAvailable(void* /*self*/, s32 needed, StreamSpan64* stream) {
    if (stream == nullptr)
        return 0;
    const s64 cur = static_cast<s64>(stream->mPosition);
    const s64 end = seekStream64(stream, 0, 3);
    const s64 avail = end - cur;
    if (static_cast<s64>(needed) > avail) {
        seekStream64(stream, static_cast<s32>(cur), 1);
        return -128;
    }
    seekStream64(stream, static_cast<s32>(cur), 1);
    return 0;
}

[[maybe_unused]] s32 skipStream64(void* /*self*/, s32 offset, StreamSpan64* stream) {
    if (stream == nullptr)
        return 0;
    if (static_cast<s64>(stream->mPosition) >= static_cast<s64>(stream->mSize))
        return 0;
    seekStream64(stream, offset, 2);
    return offset;
}

} // namespace detail

using detail::checkStreamAvailable;
using detail::seekStream64;
using detail::skipStream64;

BOTW_EXPORT(0x03c92e3c, &seekStream64);
BOTW_EXPORT(0x03c9a998, &seekStream64);
BOTW_EXPORT(0x03c9c09c, &seekStream64);
BOTW_EXPORT(0x03c9d7d0, &seekStream64);
BOTW_EXPORT(0x03c9e024, &seekStream64);
BOTW_EXPORT(0x03c9e71c, &seekStream64);
BOTW_EXPORT(0x03c9ef80, &seekStream64);
BOTW_EXPORT(0x03c9fd60, &seekStream64);
BOTW_EXPORT(0x03ca04b0, &seekStream64);
BOTW_EXPORT(0x03ca0ba8, &seekStream64);
BOTW_EXPORT(0x03ca1760, &seekStream64);
BOTW_EXPORT(0x03ca3488, &seekStream64);
BOTW_EXPORT(0x03ca42f4, &seekStream64);
BOTW_EXPORT(0x03ca4b84, &seekStream64);
BOTW_EXPORT(0x03ca53e0, &seekStream64);
BOTW_EXPORT(0x03ca6008, &seekStream64);
BOTW_EXPORT(0x03ca67b4, &seekStream64);
BOTW_EXPORT(0x03ca7218, &seekStream64);
BOTW_EXPORT(0x03ca7a08, &seekStream64);
BOTW_EXPORT(0x03ca8288, &seekStream64);
BOTW_EXPORT(0x03cabf44, &seekStream64);
BOTW_EXPORT(0x03caed94, &seekStream64);
BOTW_EXPORT(0x03caf574, &seekStream64);
BOTW_EXPORT(0x03cb2a88, &seekStream64);
BOTW_EXPORT(0x03cb3e74, &seekStream64);
BOTW_EXPORT(0x03cb44e4, &seekStream64);
BOTW_EXPORT(0x03cb4f34, &seekStream64);
BOTW_EXPORT(0x03cb5838, &seekStream64);
BOTW_EXPORT(0x03cb5d0c, &seekStream64);
BOTW_EXPORT(0x03cb7a50, &seekStream64);
BOTW_EXPORT(0x03cb80c4, &seekStream64);
BOTW_EXPORT(0x03cb8ac8, &seekStream64);
BOTW_EXPORT(0x03cb8fec, &seekStream64);
BOTW_EXPORT(0x03cb93ac, &seekStream64);
BOTW_EXPORT(0x03cba3c4, &seekStream64);
BOTW_EXPORT(0x03cbaa14, &seekStream64);
BOTW_EXPORT(0x03cbb27c, &seekStream64);
BOTW_EXPORT(0x03cbc888, &seekStream64);
BOTW_EXPORT(0x03cbd124, &seekStream64);
BOTW_EXPORT(0x03cbdc44, &seekStream64);
BOTW_EXPORT(0x03cbf160, &seekStream64);
BOTW_EXPORT(0x03cbf9a0, &seekStream64);
BOTW_EXPORT(0x03cc0008, &seekStream64);
BOTW_EXPORT(0x03cc0684, &seekStream64);
BOTW_EXPORT(0x03cc1620, &seekStream64);
BOTW_EXPORT(0x03cc1d90, &seekStream64);
BOTW_EXPORT(0x03cc240c, &seekStream64);
BOTW_EXPORT(0x03cc3738, &seekStream64);
BOTW_EXPORT(0x03cc3d98, &seekStream64);
BOTW_EXPORT(0x03cc44e8, &seekStream64);
BOTW_EXPORT(0x03cc4f5c, &seekStream64);
BOTW_EXPORT(0x03cc571c, &seekStream64);
BOTW_EXPORT(0x03cc5f5c, &seekStream64);
BOTW_EXPORT(0x03cc67e8, &seekStream64);
BOTW_EXPORT(0x03cc73d0, &seekStream64);

BOTW_EXPORT(0x03c92fe4, &checkStreamAvailable);
BOTW_EXPORT(0x03c9aac8, &checkStreamAvailable);
BOTW_EXPORT(0x03c9c1cc, &checkStreamAvailable);
BOTW_EXPORT(0x03c9d900, &checkStreamAvailable);
BOTW_EXPORT(0x03c9e84c, &checkStreamAvailable);
BOTW_EXPORT(0x03c9f0b0, &checkStreamAvailable);
BOTW_EXPORT(0x03c9fe90, &checkStreamAvailable);
BOTW_EXPORT(0x03ca05e0, &checkStreamAvailable);
BOTW_EXPORT(0x03ca0cd8, &checkStreamAvailable);
BOTW_EXPORT(0x03ca1890, &checkStreamAvailable);
BOTW_EXPORT(0x03ca35b8, &checkStreamAvailable);
BOTW_EXPORT(0x03ca4424, &checkStreamAvailable);
BOTW_EXPORT(0x03ca4cb4, &checkStreamAvailable);
BOTW_EXPORT(0x03ca5510, &checkStreamAvailable);
BOTW_EXPORT(0x03ca6138, &checkStreamAvailable);
BOTW_EXPORT(0x03ca68e4, &checkStreamAvailable);
BOTW_EXPORT(0x03ca7348, &checkStreamAvailable);
BOTW_EXPORT(0x03ca7b38, &checkStreamAvailable);
BOTW_EXPORT(0x03ca83b8, &checkStreamAvailable);
BOTW_EXPORT(0x03cac074, &checkStreamAvailable);
BOTW_EXPORT(0x03caeec4, &checkStreamAvailable);
BOTW_EXPORT(0x03caf6a4, &checkStreamAvailable);
BOTW_EXPORT(0x03cb2bb8, &checkStreamAvailable);
BOTW_EXPORT(0x03cb3fa4, &checkStreamAvailable);
BOTW_EXPORT(0x03cb4614, &checkStreamAvailable);
BOTW_EXPORT(0x03cb5064, &checkStreamAvailable);
BOTW_EXPORT(0x03cb5968, &checkStreamAvailable);
BOTW_EXPORT(0x03cb7b80, &checkStreamAvailable);
BOTW_EXPORT(0x03cb81f4, &checkStreamAvailable);
BOTW_EXPORT(0x03cb8bf8, &checkStreamAvailable);
BOTW_EXPORT(0x03cb94dc, &checkStreamAvailable);
BOTW_EXPORT(0x03cba4f4, &checkStreamAvailable);
BOTW_EXPORT(0x03cbab44, &checkStreamAvailable);
BOTW_EXPORT(0x03cbb3ac, &checkStreamAvailable);
BOTW_EXPORT(0x03cbc9b8, &checkStreamAvailable);
BOTW_EXPORT(0x03cbd254, &checkStreamAvailable);
BOTW_EXPORT(0x03cbdd74, &checkStreamAvailable);
BOTW_EXPORT(0x03cbf290, &checkStreamAvailable);
BOTW_EXPORT(0x03cbfad0, &checkStreamAvailable);
BOTW_EXPORT(0x03cc0138, &checkStreamAvailable);
BOTW_EXPORT(0x03cc07b4, &checkStreamAvailable);
BOTW_EXPORT(0x03cc1750, &checkStreamAvailable);
BOTW_EXPORT(0x03cc1ec0, &checkStreamAvailable);
BOTW_EXPORT(0x03cc253c, &checkStreamAvailable);
BOTW_EXPORT(0x03cc3868, &checkStreamAvailable);
BOTW_EXPORT(0x03cc3ec8, &checkStreamAvailable);
BOTW_EXPORT(0x03cc4618, &checkStreamAvailable);
BOTW_EXPORT(0x03cc508c, &checkStreamAvailable);
BOTW_EXPORT(0x03cc584c, &checkStreamAvailable);
BOTW_EXPORT(0x03cc608c, &checkStreamAvailable);
BOTW_EXPORT(0x03cc6918, &checkStreamAvailable);
BOTW_EXPORT(0x03cc7500, &checkStreamAvailable);

BOTW_EXPORT(0x03c93088, &skipStream64);
BOTW_EXPORT(0x03c9ab6c, &skipStream64);
BOTW_EXPORT(0x03c9c270, &skipStream64);
BOTW_EXPORT(0x03c9d9a4, &skipStream64);
BOTW_EXPORT(0x03c9e8f0, &skipStream64);
BOTW_EXPORT(0x03c9f154, &skipStream64);
BOTW_EXPORT(0x03c9ff34, &skipStream64);
BOTW_EXPORT(0x03ca0718, &skipStream64);
BOTW_EXPORT(0x03ca19c8, &skipStream64);
BOTW_EXPORT(0x03ca36f0, &skipStream64);
BOTW_EXPORT(0x03ca455c, &skipStream64);
BOTW_EXPORT(0x03ca4dec, &skipStream64);
BOTW_EXPORT(0x03ca55b4, &skipStream64);
BOTW_EXPORT(0x03ca6270, &skipStream64);
BOTW_EXPORT(0x03ca7480, &skipStream64);
BOTW_EXPORT(0x03ca7bdc, &skipStream64);
BOTW_EXPORT(0x03ca845c, &skipStream64);
BOTW_EXPORT(0x03cac118, &skipStream64);
BOTW_EXPORT(0x03caef68, &skipStream64);
BOTW_EXPORT(0x03cb2c5c, &skipStream64);
BOTW_EXPORT(0x03cb4048, &skipStream64);
BOTW_EXPORT(0x03cb46b8, &skipStream64);
BOTW_EXPORT(0x03cb5108, &skipStream64);
BOTW_EXPORT(0x03cb5aa0, &skipStream64);
BOTW_EXPORT(0x03cb832c, &skipStream64);
BOTW_EXPORT(0x03cb8c9c, &skipStream64);
BOTW_EXPORT(0x03cb9580, &skipStream64);
BOTW_EXPORT(0x03cba598, &skipStream64);
BOTW_EXPORT(0x03cbac7c, &skipStream64);
BOTW_EXPORT(0x03cbb450, &skipStream64);
BOTW_EXPORT(0x03cbca5c, &skipStream64);
BOTW_EXPORT(0x03cbd2f8, &skipStream64);
BOTW_EXPORT(0x03cbde18, &skipStream64);
BOTW_EXPORT(0x03cbf3c8, &skipStream64);
BOTW_EXPORT(0x03cbfb74, &skipStream64);
BOTW_EXPORT(0x03cc01dc, &skipStream64);
BOTW_EXPORT(0x03cc0858, &skipStream64);
BOTW_EXPORT(0x03cc1f64, &skipStream64);
BOTW_EXPORT(0x03cc25e0, &skipStream64);
BOTW_EXPORT(0x03cc390c, &skipStream64);
BOTW_EXPORT(0x03cc4750, &skipStream64);
BOTW_EXPORT(0x03cc51c4, &skipStream64);
BOTW_EXPORT(0x03cc58f0, &skipStream64);
BOTW_EXPORT(0x03cc6130, &skipStream64);
BOTW_EXPORT(0x03cc6a50, &skipStream64);
BOTW_EXPORT(0x03cc7638, &skipStream64);

} // namespace sead
