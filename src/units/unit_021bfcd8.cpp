#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_10042ea0;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_021bf924(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_10042ea0;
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

extern "C" void fn_021bf9c4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021bfa44(void* p) { return true; }

extern "C" unsigned data_104a96c4;

extern "C" float data_104a96c8;

extern "C" float data_104a96cc;

extern "C" unsigned data_104a96d0;

extern "C" const float data_10042e98;

extern "C" const float data_10042e9c;

extern "C" void fn_021bfcd8() {
    data_104a96c4 = 0;
    data_104a96c8 = data_10042e98;
    data_104a96cc = data_10042e9c;
    data_104a96d0 = 0x8004efu;
}

extern "C" bool fn_021bfd18(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_021bfd5c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021bfd68(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021bfd74(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021bfd80(void* p) { return false; }

extern "C" bool fn_021bfd88(void* p) { return false; }

extern "C" bool fn_021bfd98(void* p) { return false; }

extern "C" bool fn_021bfda0(void* p) { return false; }

extern "C" bool fn_021bfda8(void* p) { return true; }

extern "C" void* fn_021bfdb4(void*, void*) { return 0; }

extern "C" int fn_021bfdbc(const void*) { return 0; }

extern "C" bool fn_021bfdc4(void* p) { return true; }

extern "C" void* fn_021bfdcc(const void*) { return 0; }

extern "C" bool fn_021bfdd4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021bfde8(void*) {}

extern "C" void* fn_021bfdec(const void*, unsigned int) { return 0; }

extern "C" bool fn_021c0138(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488540, data_10488544, data_10042e6c, Token,
                            data_10485ed4, data_10486d3c, data_10042e5c, Token, data_10485ed0,
                            data_10486d38, data_10042e4c);

extern "C" bool fn_021c0140(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
