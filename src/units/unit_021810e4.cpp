#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0217fa9c(void*, const void*);

extern "C" unsigned char data_10038158[];

extern "C" void* fn_02180fbc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(260);
        if (!storage)
            return storage;
    }
    fn_0217fa9c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10038158;
    return storage;
}

extern "C" void fn_0217fca0(void* object, unsigned flags);

extern "C" void fn_02181020(void* object, unsigned flags) {
    teardown::destroy<fn_0217fca0, 0, 0>(object, flags);
}

extern "C" bool fn_02181138(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02181144(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02181150(void*) { return false; }

extern "C" bool fn_02181158(void*) { return false; }

extern "C" bool fn_02181160(void* p) { return true; }

extern "C" bool fn_02181168(void* p) { return false; }

extern "C" bool fn_02181170(void* p) { return false; }

extern "C" bool fn_02181178(void*) { return true; }

extern "C" void fn_02181180(void*) {}

extern "C" void* fn_02181184(void*, void*) { return 0; }

extern "C" int fn_0218118c(const void*) { return 0; }

extern "C" bool fn_02181194(void*, void*, void*) { return true; }

extern "C" void* fn_0218119c(const void*) { return 0; }

extern "C" bool fn_021811a4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021811b8(void*) {}

extern "C" void* fn_021811bc(const void*, unsigned int) { return 0; }

extern "C" bool fn_021811c4(void*, const void*) { return true; }

extern "C" unsigned fn_021811cc(void* p) { return *(unsigned*)(*(char**)((char*)p + 24) + 0); }

extern "C" bool fn_021811d8(void* p) { return *(int*)((char*)p + 140) == 1; }
