#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c98520(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c98574(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d0b14[];

extern "C" const float data_101d0b00;

extern "C" void* fn_02c9857c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101d0b14;
    *(float*)((char*)storage + 20) = data_101d0b00;
    return storage;
}

extern "C" bool fn_02c99118(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c99124(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c99130(void* p) { return false; }

extern "C" bool fn_02c99138(void* p) { return false; }

extern "C" bool fn_02c99140(void* p) { return true; }

extern "C" bool fn_02c99148(void* p) { return true; }

extern "C" bool fn_02c99154(void* p) { return false; }

extern "C" bool fn_02c9915c(void* p) { return false; }

extern "C" bool fn_02c99164(void* p) { return true; }

extern "C" void* fn_02c99170(void*, void*) { return 0; }

extern "C" int fn_02c99178(const void*) { return 0; }

extern "C" bool fn_02c99180(void* p) { return true; }

extern "C" void* fn_02c99188(const void*) { return 0; }

extern "C" bool fn_02c99190(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c991a4(void*) {}

extern "C" void* fn_02c991a8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c991b0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff44, data_10490fe4, data_101d0904, Pointer,
                            data_1048999c, data_104899a0, data_101d08f4, Pointer, data_10487130,
                            data_10487158, data_101d08e4, Token, data_10485ed4, data_10486d3c,
                            data_101d08d4, Token, data_10485ed0, data_10486d38, data_101d08c4);

extern "C" bool fn_02c991b8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
