#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cb6454(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cb64a8(const unsigned char*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c7f3ac(void*, const void*);

extern "C" unsigned char data_101d4cd4[];

extern "C" void* fn_02cb64b0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(64);
        if (!storage)
            return storage;
    }
    fn_02c7f3ac(storage, arg);
    *(const void**)((char*)storage + 12) = data_101d4cd4;
    return storage;
}

extern "C" void fn_02c7fab0(void* object);

extern "C" void fn_02c7f47c(void* object, void* other);

extern "C" void fn_02cb6514(void* object, void* other) {
    fn_02c7fab0(object);
    fn_02c7f47c(object, other);
}

extern "C" bool fn_02cb6988(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cb6994(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cb69a0(void*) { return false; }

extern "C" bool fn_02cb69a8(void*) { return false; }

extern "C" bool fn_02cb69b0(void* p) { return true; }

extern "C" bool fn_02cb69b8(void*, void*) { return true; }

extern "C" bool fn_02cb69c0(void* p) { return false; }

extern "C" bool fn_02cb69c8(void* p) { return false; }

extern "C" bool fn_02cb69d0(void*) { return true; }

extern "C" void fn_02cb69d8(void*) {}

extern "C" void* fn_02cb69dc(void*, void*) { return 0; }

extern "C" int fn_02cb69e4(const void*) { return 0; }

extern "C" bool fn_02cb69ec(void*, void*, void*) { return true; }

extern "C" void* fn_02cb69f4(const void*) { return 0; }

extern "C" bool fn_02cb69fc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cb6a10(void*) {}

extern "C" void* fn_02cb6a14(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cb6a1c(void*, const void*) { return true; }
