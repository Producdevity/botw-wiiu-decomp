#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_10029c28;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_021359fc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_10029c28;
    *(int*)((char*)storage + 16) = 0;
    void* field = (char*)storage + 16;
    void* member = (char*)field + 4;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02135a9c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0370ee34(void*, void*, void*, void*);

extern "C" int fn_02135af0(void* self) {
    char* object = (char*)self;
    if (**(unsigned char**)(object + 0x10) == 0) {
        fn_0370ee34(*(void**)(*(char**)object + 0x394), (void*)0x37, object + 0x14, 0);
    }
    char* args = object + 0x14;
    fn_0370ee34(*(void**)(*(char**)object + 0x394), (void*)0x38, args, 0);
    return 1;
}

extern "C" bool fn_02135b5c(void* p) { return true; }

extern "C" unsigned data_104a116c;

extern "C" float data_104a1170;

extern "C" float data_104a1174;

extern "C" unsigned data_104a1178;

extern "C" const float data_10029c20;

extern "C" const float data_10029c24;

extern "C" void fn_02135df0() {
    data_104a116c = 0;
    data_104a1170 = data_10029c20;
    data_104a1174 = data_10029c24;
    data_104a1178 = 0x8004efu;
}

extern "C" bool fn_02135e30(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02135e74(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02135e80(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02135e8c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02135e98(void* p) { return false; }

extern "C" bool fn_02135ea0(void* p) { return false; }

extern "C" bool fn_02135eb0(void* p) { return false; }

extern "C" bool fn_02135eb8(void* p) { return false; }

extern "C" bool fn_02135ec0(void* p) { return true; }

extern "C" void* fn_02135ecc(void*, void*) { return 0; }

extern "C" int fn_02135ed4(const void*) { return 0; }

extern "C" bool fn_02135edc(void* p) { return true; }

extern "C" void* fn_02135ee4(const void*) { return 0; }

extern "C" bool fn_02135eec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02135f00(void*) {}

extern "C" void* fn_02135f04(const void*, unsigned int) { return 0; }

extern "C" bool fn_02136250(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487b90, data_10487b94, data_10029bf8, Token,
                            data_10485ed4, data_10486d3c, data_10029be8, Token, data_10485ed0,
                            data_10486d38, data_10029bd8);

extern "C" bool fn_02136258(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
