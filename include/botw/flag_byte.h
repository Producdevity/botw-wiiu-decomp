#ifndef BOTW_FLAG_BYTE_H
#define BOTW_FLAG_BYTE_H

namespace flag_byte {

// Tests bits of the flag byte at offset 11 of a callback object.
template <unsigned Mask> inline bool is_set(const unsigned char* object) {
    return (object[11] & Mask) != 0;
}

} // namespace flag_byte

#endif
