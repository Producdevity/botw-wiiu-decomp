// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "codec/seadBase64.h"

#include "botw/abi.h"

namespace sead {

namespace {

constexpr char kBase64Table[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
constexpr char kBase64UrlTable[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";

} // namespace

void Base64::encode(char* dst, const void* src, u32 length, bool url_safe) {
    const char* table = url_safe ? kBase64UrlTable : kBase64Table;
    const auto* in = static_cast<const u8*>(src);

    const u32 main_len = (length / 3u) * 3u;
    for (u32 i = 0; i < main_len; i += 3u) {
        dst[0] = table[in[0] >> 2];
        dst[1] = table[((in[0] & 0x03u) << 4) | (in[1] >> 4)];
        dst[2] = table[((in[1] & 0x0Fu) << 2) | (in[2] >> 6)];
        dst[3] = table[in[2] & 0x3Fu];
        in += 3;
        dst += 4;
    }

    const u32 rem = length - main_len;
    if (rem == 1u) {
        dst[0] = table[in[0] >> 2];
        dst[1] = table[(in[0] & 0x03u) << 4];
        dst[2] = '=';
        dst[3] = '=';
    } else if (rem == 2u) {
        dst[0] = table[in[0] >> 2];
        dst[1] = table[((in[0] & 0x03u) << 4) | (in[1] >> 4)];
        dst[2] = table[(in[1] & 0x0Fu) << 2];
        dst[3] = '=';
    }
}

BOTW_EXPORT(0x030c5648, &Base64::encode);

} // namespace sead
