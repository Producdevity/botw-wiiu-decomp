#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_102a6420;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_032b9698(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_102a6420;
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

extern "C" void fn_032b9738(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_032b97b8(void* p) { return true; }

extern "C" bool fn_032b9a4c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_032b9a90(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032b9a9c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032b9aa8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032b9ab4(void* p) { return false; }

extern "C" bool fn_032b9abc(void* p) { return false; }

extern "C" bool fn_032b9acc(void* p) { return false; }

extern "C" bool fn_032b9ad4(void* p) { return false; }

extern "C" bool fn_032b9adc(void* p) { return true; }

extern "C" void* fn_032b9ae8(void*, void*) { return 0; }

extern "C" int fn_032b9af0(const void*) { return 0; }

extern "C" bool fn_032b9af8(void* p) { return true; }

extern "C" void* fn_032b9b00(const void*) { return 0; }

extern "C" bool fn_032b9b08(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032b9b1c(void*) {}

extern "C" void* fn_032b9b20(const void*, unsigned int) { return 0; }

extern "C" bool fn_032b9e6c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fd9c, data_10492ca8, data_102a63f8, Token,
                            data_10485ed4, data_10486d3c, data_102a63e8, Token, data_10485ed0,
                            data_10486d38, data_102a63d8);

extern "C" bool fn_032b9e74(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_032b9ff4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_032ba0b0(void* p) { return true; }

extern "C" unsigned data_1054d174;

extern "C" float data_1054d178;

extern "C" float data_1054d17c;

extern "C" unsigned data_1054d180;

extern "C" const float data_102a656c;

extern "C" const float data_102a6570;

extern "C" void fn_032ba35c() {
    data_1054d174 = 0;
    data_1054d178 = data_102a656c;
    data_1054d17c = data_102a6570;
    data_1054d180 = 0x8004efu;
}

extern "C" bool fn_032ba39c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032ba3a8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032ba3b4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032ba3c0(void* p) { return false; }

extern "C" bool fn_032ba3c8(void* p) { return false; }

extern "C" bool fn_032ba3d8(void* p) { return false; }

extern "C" bool fn_032ba3e0(void* p) { return false; }

extern "C" bool fn_032ba3e8(void* p) { return true; }

extern "C" void* fn_032ba3f4(void*, void*) { return 0; }

extern "C" int fn_032ba3fc(const void*) { return 0; }

extern "C" bool fn_032ba404(void* p) { return true; }

extern "C" void* fn_032ba40c(const void*) { return 0; }

extern "C" bool fn_032ba414(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032ba428(void*) {}

extern "C" void* fn_032ba42c(const void*, unsigned int) { return 0; }

extern "C" bool fn_032ba5e8(void*, const void*) { return true; }
