#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1002f0a8[];

extern "C" void* fn_02151810(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1002f0a8;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" unsigned char data_1002f094[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_021519bc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1002f094;
    }
    fn_030e9b44(self, (char*)self + 16, &key);
}

extern "C" bool fn_02151a50(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02151a5c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02151a68(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02151a74(void*) { return false; }

extern "C" bool fn_02151a7c(void*) { return false; }

extern "C" bool fn_02151a84(void* p) { return true; }

extern "C" bool fn_02151a8c(void*, void*) { return true; }

extern "C" bool fn_02151a94(void* p) { return false; }

extern "C" bool fn_02151a9c(void* p) { return false; }

extern "C" bool fn_02151aa4(void*) { return true; }

extern "C" void fn_02151aac(void*) {}

extern "C" void* fn_02151ab0(void*, void*) { return 0; }

extern "C" int fn_02151ab8(const void*) { return 0; }

extern "C" bool fn_02151ac0(void*, void*, void*) { return true; }

extern "C" void* fn_02151ac8(const void*) { return 0; }

extern "C" bool fn_02151ad0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02151ae4(void*) {}

extern "C" void* fn_02151ae8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02151af0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487dc8, data_10487dcc, data_1002f084, Token,
                            data_10485ed4, data_10486d3c, data_1002f074, Token, data_10485ed0,
                            data_10486d38, data_1002f064);

extern "C" bool fn_02151af8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
