#include "botw/ghs_intrinsics.h"

extern "C" void* data_104637d8;

extern "C" void* data_104637d4;

extern "C" void fn_02a35368() {
    if (data_104637d8) {
        void* p = data_104637d8;
        data_104637d8 = 0;
        __schedule_barrier();
        (*(void (**)(void*, int))(*(char**)((char*)p + 12) + 12))(p, 2);
        if (data_104637d4) {
            void* q = data_104637d4;
            (*(void (**)(void*, int))(*(char**)q + 12))(q, 3);
        }
        data_104637d4 = 0;
    }
}

namespace {
struct Object {
    unsigned char unknown_0[40];
    unsigned char first;
    unsigned char unknown_29[4];
    unsigned char second;
};
} // namespace

extern "C" bool fn_02a353e8(const Object* object) {
    return object->first != 0 && object->second != 0;
}

extern "C" bool fn_02a35648(void* object) { return (*(int*)((char*)object + 52)) > 0; }

extern "C" void fn_02a35754(char* self) {
    *(int*)(self + 120) = 0;
    *(signed char*)(self + 43) = -1;
    *(signed char*)(self + 44) = -1;
}

extern "C" void fn_03c6fcc8(int, int);

extern "C" void fn_02a3576c(int value, int index) { fn_03c6fcc8(index, value + 56); }
