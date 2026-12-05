#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1002ccc8[];

extern "C" void* fn_02146e94(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1002ccc8;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02146f04(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02146f58(void*, void*) { return true; }

extern "C" void fn_02146f68(void*) {}

extern "C" unsigned char data_1002cc84[];

extern "C" unsigned char data_1002cca4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_02146f6c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1002cc84;
        fn_030e9ff4(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1002cca4;
    }
    fn_030e9ff4(self, (char*)self + 20, &key);
}

extern "C" unsigned data_104a1fa0;

extern "C" float data_104a1fa4;

extern "C" float data_104a1fa8;

extern "C" unsigned data_104a1fac;

extern "C" const float data_1002ccc0;

extern "C" const float data_1002ccc4;

extern "C" void fn_02146fe0() {
    data_104a1fa0 = 0;
    data_104a1fa4 = data_1002ccc0;
    data_104a1fa8 = data_1002ccc4;
    data_104a1fac = 0x8004efu;
}

extern "C" bool fn_02147020(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0214702c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02147038(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02147044(void*) { return false; }

extern "C" bool fn_0214704c(void*) { return false; }

extern "C" bool fn_02147054(void* p) { return true; }

extern "C" bool fn_0214705c(void* p) { return false; }

extern "C" bool fn_02147064(void* p) { return false; }

extern "C" bool fn_0214706c(void*) { return true; }

extern "C" void fn_02147074(void*) {}

extern "C" void* fn_02147078(void*, void*) { return 0; }

extern "C" int fn_02147080(const void*) { return 0; }

extern "C" bool fn_02147088(void*, void*, void*) { return true; }

extern "C" void* fn_02147090(const void*) { return 0; }

extern "C" bool fn_02147098(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021470ac(void*) {}

extern "C" void* fn_021470b0(const void*, unsigned int) { return 0; }

extern "C" bool fn_021470b8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487ce0, data_10487ce4, data_1002cc74, Token,
                            data_10485ed4, data_10486d3c, data_1002cc64, Token, data_10485ed0,
                            data_10486d38, data_1002cc54);

extern "C" bool fn_021470c0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
