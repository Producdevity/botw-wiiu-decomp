#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" int data_10009d0c;

extern "C" unsigned char data_10067c08[];

extern "C" void* fn_0226c7b4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 16) = &data_10009d0c;
    *(const void**)((char*)storage + 12) = data_10067c08;
    return storage;
}

typedef int s32;

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

extern "C" s32 data_10009d0c;

namespace {
struct Layout {
    char unknown_0[0x10];
    s32* vtable;
};
} // namespace

extern "C" void fn_0226c824(void* object, void* flags) {
    if (object != 0) {
        ((Layout*)object)->vtable = &data_10009d0c;
        fn_030eb73c((char*)object + 4, 2U);
        if ((s32)flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_0226c884(void* p) { return true; }

extern "C" void fn_0226ca30() {}

extern "C" void fn_0226ca64(void*) {}

extern "C" bool fn_0226cd38(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0226cd44(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0226cd50(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0226cd5c(void* p) { return false; }

extern "C" bool fn_0226cd64(void* p) { return false; }

extern "C" bool fn_0226cd6c(void* p) { return true; }

extern "C" bool fn_0226cd74(void* p) { return false; }

extern "C" bool fn_0226cd7c(void* p) { return false; }

extern "C" bool fn_0226cd84(void* p) { return true; }

extern "C" void* fn_0226cd90(void*, void*) { return 0; }

extern "C" int fn_0226cd98(const void*) { return 0; }

extern "C" bool fn_0226cda0(void* p) { return true; }

extern "C" void* fn_0226cda8(const void*) { return 0; }

extern "C" bool fn_0226cdb0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0226cdc4(void*) {}

extern "C" void* fn_0226cdc8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0226cdd0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048926c, data_10489270, data_10067b94, Token,
                            data_10485ed4, data_10486d3c, data_10067b84, Token, data_10485ed0,
                            data_10486d38, data_10067b74);

extern "C" bool fn_0226cdd8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
