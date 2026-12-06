#include "botw/ghs_intrinsics.h"
#include "botw/pointer_array_accessors.h"

extern "C" bool fn_02800c30(void* p) { return false; }

extern "C" bool fn_02800c38(void* p) { return false; }

extern "C" bool fn_02800c40(void* p) { return true; }

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_0280195c(void* object, unsigned flags);

extern "C" void fn_02800dd4(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0xd4);
        fn_0280195c(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_0280158c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02801598(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028015a4(void* p) { return false; }

extern "C" bool fn_028015ac(void* p) { return false; }

extern "C" bool fn_028015b4(void* p) { return true; }

extern "C" bool fn_028015bc(void* p) { return false; }

extern "C" bool fn_028015c4(void* p) { return true; }

extern "C" int fn_028015dc(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_028015e4(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02801604(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0280160c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_02801618(void* p) { return (char*)p + 16; }

extern "C" void fn_0308e6d0(void*);

namespace {
inline void destroy(void* object, int flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 0x14);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02801620(void* object, unsigned flags) { destroy(object, flags); }

extern "C" const float data_1013a634;

extern "C" float fn_02801670(void* p) { return data_1013a634; }
