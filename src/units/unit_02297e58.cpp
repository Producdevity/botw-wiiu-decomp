#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void* fn_02297c00(void* p) { return (char*)p + 16; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0229a1e8(void*, const void*);

extern "C" unsigned char data_1006e0d0[];

extern "C" void* fn_02297c08(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0229a1e8(storage, a);
    *(const void**)((char*)storage + 12) = data_1006e0d0;
    *(unsigned*)((char*)storage + 40) = 0;
    return storage;
}

extern "C" void fn_0229a24c(void* object, unsigned flags);

extern "C" void fn_02297c74(void* object, unsigned flags) {
    teardown::destroy<fn_0229a24c, 0, 0>(object, flags);
}

typedef int s32;

extern "C" int fn_02296aa0(void*);

extern "C" void fn_02297ccc(void*);

extern "C" void fn_0229a2dc(void*);

namespace {
struct FlagPointerOwner {
    char unknown_0[0x28];
    s32* flag;
};
} // namespace

extern "C" void fn_02297dac(void* object) {
    fn_0229a2dc(object);
    if (*static_cast<FlagPointerOwner*>(object)->flag == 0 && fn_02296aa0(object) != 0) {
        fn_02297ccc(object);
    }
}

extern "C" bool fn_02297eac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02297eb8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02297ec4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02297ed0(void* p) { return false; }

extern "C" bool fn_02297ed8(void* p) { return false; }

extern "C" bool fn_02297ee0(void* p) { return true; }

extern "C" bool fn_02297ee8(void* p) { return false; }

extern "C" bool fn_02297ef0(void* p) { return false; }

extern "C" bool fn_02297ef8(void* p) { return true; }

extern "C" void* fn_02297f04(void*, void*) { return 0; }

extern "C" int fn_02297f0c(const void*) { return 0; }

extern "C" bool fn_02297f14(void* p) { return true; }

extern "C" void* fn_02297f1c(const void*) { return 0; }

extern "C" bool fn_02297f24(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02297f38(void*) {}

extern "C" void* fn_02297f3c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02297f44(void*, const void*) { return true; }
