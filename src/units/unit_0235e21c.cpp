#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02caeff8(void*, const void*);

extern "C" unsigned char data_1008ec48[];

extern "C" void* fn_0235e100(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(128);
        if (!storage)
            return storage;
    }
    fn_02caeff8(storage, arg);
    *(const void**)((char*)storage + 12) = data_1008ec48;
    return storage;
}

extern "C" void fn_02caf05c(void* object, unsigned flags);

extern "C" void fn_0235e164(void* object, unsigned flags) {
    teardown::destroy<fn_02caf05c, 0, 0>(object, flags);
}

extern "C" bool fn_0235e444(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0235e450(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0235e45c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0235e468(void*) { return false; }

extern "C" bool fn_0235e470(void*) { return false; }

extern "C" bool fn_0235e478(void* p) { return false; }

extern "C" bool fn_0235e480(void* p) { return false; }

extern "C" bool fn_0235e488(void*) { return true; }

extern "C" void fn_0235e490(void*) {}

extern "C" void* fn_0235e494(void*, void*) { return 0; }

extern "C" int fn_0235e49c(const void*) { return 0; }

extern "C" bool fn_0235e4a4(void*, void*, void*) { return true; }

extern "C" void* fn_0235e4ac(const void*) { return 0; }

extern "C" bool fn_0235e4b4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0235e4c8(void*) {}

extern "C" void* fn_0235e4cc(const void*, unsigned int) { return 0; }

extern "C" bool fn_0235e4d4(void*, const void*) { return true; }

extern "C" unsigned fn_0235e4dc(void* p) { return *(unsigned*)((char*)p + 124); }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_0235e4e4, Token, data_1048a0cc, data_1048a0d0,
                            data_1008ec24, Token, data_1048a0c4, data_1048a0c8, data_1008ec14,
                            Pointer, data_104899a4, data_104899a8, data_1008ec04, Token,
                            data_1048999c, data_104899a0, data_1008ebf4, Token, data_10487130,
                            data_10487158, data_1008ebe4, Pointer, data_10485ed4, data_10486d3c,
                            data_1008ebd4, Token, data_10485ed0, data_10486d38, data_1008ebc4);

extern "C" bool fn_0235e4e4(const void*, const RuntimeTag* other) {
    return RuntimeType_0235e4e4::isDerivedFrom(other);
}
