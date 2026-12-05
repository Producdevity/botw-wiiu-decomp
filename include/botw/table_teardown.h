#ifndef BOTW_TABLE_TEARDOWN_H
#define BOTW_TABLE_TEARDOWN_H

#include "botw/teardown.h"

namespace table_teardown {

typedef void (*BaseDestroy)(void*, unsigned);

// Restores the dispatch tables at +16, +168 and +164, destroys the base and frees the object when
// bit 0 of flags is set.
template <BaseDestroy Destroy, const unsigned char* Table16, const unsigned char* Table168,
          const unsigned char* Table164>
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        unsigned char* bytes = static_cast<unsigned char*>(object);
        const unsigned char* const dispatch_table_1 = Table16;
        *reinterpret_cast<const unsigned char**>(bytes + 16) = dispatch_table_1;
        const unsigned char* const dispatch_table_2 = Table168;
        *reinterpret_cast<const unsigned char**>(bytes + 168) = dispatch_table_2;
        const unsigned char* const dispatch_table_3 = Table164;
        *reinterpret_cast<const unsigned char**>(bytes + 164) = dispatch_table_3;
        Destroy(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

} // namespace table_teardown

#endif
