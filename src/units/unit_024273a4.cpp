#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0236aa4c(void*, const void*);

extern "C" unsigned char data_100b1b44[];

extern "C" void* fn_02426fcc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(176);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0236aa4c(storage, a);
    *(const void**)((char*)storage + 12) = data_100b1b44;
    *(unsigned*)((char*)storage + 172) = 0;
    return storage;
}

extern "C" void fn_0236ac44(void* object, unsigned flags);

extern "C" void fn_02427038(void* object, unsigned flags) {
    teardown::destroy<fn_0236ac44, 0, 0>(object, flags);
}

extern "C" bool fn_024273f8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0242743c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02427448(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02427454(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02427460(void*) { return false; }

extern "C" bool fn_02427468(void*) { return false; }

extern "C" bool fn_02427470(void* p) { return true; }

extern "C" bool fn_02427478(void* p) { return false; }

extern "C" bool fn_02427480(void* p) { return false; }

extern "C" bool fn_02427488(void*) { return true; }

extern "C" void fn_02427490(void*) {}

extern "C" void* fn_02427494(void*, void*) { return 0; }

extern "C" int fn_0242749c(const void*) { return 0; }

extern "C" bool fn_024274a4(void*, void*, void*) { return true; }

extern "C" void* fn_024274ac(const void*) { return 0; }

extern "C" bool fn_024274b4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_024274c8(void*) {}

extern "C" void* fn_024274cc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02427664(void*, const void*) { return true; }

extern "C" unsigned fn_0242766c(void* p) { return *(unsigned*)(*(char**)((char*)p + 24) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048ac5c, data_1048ac60, data_100b1b04, Pointer,
                            data_10487104, data_10487108, data_100b1af4, Pointer, data_10485ed4,
                            data_10486d3c, data_100b1ad4, Pointer, data_10485ed0, data_10486d38,
                            data_100b1ac4);

extern "C" bool fn_02427678(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
