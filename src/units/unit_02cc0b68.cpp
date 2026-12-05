#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cc054c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cc05a0(const unsigned char*) { return false; }

extern "C" int data_101d6070;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02c7f3ac(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_033a5e34(void*);

extern "C" void* fn_02cc05a8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(144);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c7f3ac(storage, a);
    *(const void**)((char*)storage + 12) = &data_101d6070;
    void* member = (char*)storage + 64;
    if (!member)
        member = fn_0308e578(8);
    if (member) {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    fn_033a5e34((char*)storage + 72);
    return storage;
}

extern "C" bool fn_02cc0db0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cc0dbc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cc0dc8(void* p) { return false; }

extern "C" bool fn_02cc0dd0(void* p) { return false; }

extern "C" bool fn_02cc0dd8(void* p) { return true; }

extern "C" bool fn_02cc0de0(void* p) { return true; }

extern "C" bool fn_02cc0de8(void* p) { return false; }

extern "C" bool fn_02cc0df0(void* p) { return false; }

extern "C" bool fn_02cc0df8(void* p) { return true; }

extern "C" void* fn_02cc0e04(void*, void*) { return 0; }

extern "C" int fn_02cc0e0c(const void*) { return 0; }

extern "C" bool fn_02cc0e14(void* p) { return true; }

extern "C" void* fn_02cc0e1c(const void*) { return 0; }

extern "C" bool fn_02cc0e24(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cc0e38(void*) {}

extern "C" void* fn_02cc0e3c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cc0ff4(void*, const void*) { return true; }
