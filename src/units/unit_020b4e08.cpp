#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10015228[];

extern "C" void* fn_020b4bf0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10015228;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020b4c5c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_020b4cb0(void*, void*) { return true; }

extern "C" void fn_020b4dc4(void*) {}

extern "C" unsigned char data_10015214[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_020b4dc8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10015214;
    }
    fn_030e9d18(self, (char*)self + 16, &key);
}

extern "C" unsigned data_1049d13c;

extern "C" float data_1049d140;

extern "C" float data_1049d144;

extern "C" unsigned data_1049d148;

extern "C" const float data_10015220;

extern "C" const float data_10015224;

extern "C" void fn_020b4e08() {
    data_1049d13c = 0;
    data_1049d140 = data_10015220;
    data_1049d144 = data_10015224;
    data_1049d148 = 0x8004efu;
}

extern "C" bool fn_020b4e48(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020b4e54(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020b4e60(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020b4e6c(void*) { return false; }

extern "C" bool fn_020b4e74(void*) { return false; }

extern "C" bool fn_020b4e7c(void* p) { return true; }

extern "C" bool fn_020b4e84(void* p) { return false; }

extern "C" bool fn_020b4e8c(void* p) { return false; }

extern "C" bool fn_020b4e94(void*) { return true; }

extern "C" void fn_020b4e9c(void*) {}

extern "C" void* fn_020b4ea0(void*, void*) { return 0; }

extern "C" int fn_020b4ea8(const void*) { return 0; }

extern "C" bool fn_020b4eb0(void*, void*, void*) { return true; }

extern "C" void* fn_020b4eb8(const void*) { return 0; }

extern "C" bool fn_020b4ec0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020b4ed4(void*) {}

extern "C" void* fn_020b4ed8(const void*, unsigned int) { return 0; }

extern "C" bool fn_020b4ee0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048728c, data_10487290, data_10015204, Token,
                            data_10485ed4, data_10486d3c, data_100151f4, Token, data_10485ed0,
                            data_10486d38, data_100151e4);

extern "C" bool fn_020b4ee8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
