#ifndef BOTW_POINTER_ARRAY_ACCESSORS_H
#define BOTW_POINTER_ARRAY_ACCESSORS_H

#include "botw/check_size.h"

namespace pointer_array_accessors {

struct PointerArray {
    unsigned int count;
    void* const* entries;

    bool contains(unsigned int index) const { return index < count; }
};

// An object with a pointer array at offset 24. An index past the count reads entry 0.
struct Holder {
    unsigned char unknown_00[24];
    PointerArray array;
};

BOTW_CHECK_SIZE(Holder, 32);

inline int count(const void* object) {
    return static_cast<const Holder*>(object)->array.count;
}

inline void* at(const void* object, unsigned int index) {
    const Holder* holder = static_cast<const Holder*>(object);
    const PointerArray& array = holder->array;
    void* const* entry = array.entries;
    if (array.contains(index))
        entry = array.entries + index;
    return *entry;
}

} // namespace pointer_array_accessors

#endif
