#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned fn_031195fc(void* p) { return *(unsigned*)(*(char**)((char*)p + 20) + 0); }

extern "C" unsigned fn_03119608(void* p) { return *(unsigned*)(*(char**)((char*)p + 24) + 0); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10282748[];

extern "C" void* fn_03119614(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10282748;
    *(unsigned char*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_03119680(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_031196d4(void* p) { return true; }

extern "C" void fn_03119b20() {}

extern "C" unsigned data_1054b1ac;

extern "C" float data_1054b1b0;

extern "C" float data_1054b1b4;

extern "C" unsigned data_1054b1b8;

extern "C" const float data_10282740;

extern "C" const float data_10282744;

extern "C" void fn_03119b24() {
    data_1054b1ac = 0;
    data_1054b1b0 = data_10282740;
    data_1054b1b4 = data_10282744;
    data_1054b1b8 = 0x8004efu;
}

extern "C" bool fn_03119b64(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03119b70(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03119b7c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03119b88(void* p) { return false; }

extern "C" bool fn_03119b90(void* p) { return false; }

extern "C" bool fn_03119b98(void* p) { return true; }

extern "C" bool fn_03119ba0(void* p) { return false; }

extern "C" bool fn_03119ba8(void* p) { return false; }

extern "C" bool fn_03119bb0(void* p) { return true; }

extern "C" void* fn_03119bbc(void*, void*) { return 0; }

extern "C" int fn_03119bc4(const void*) { return 0; }

extern "C" bool fn_03119bcc(void* p) { return true; }

extern "C" void* fn_03119bd4(const void*) { return 0; }

extern "C" bool fn_03119bdc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03119bf0(void*) {}

extern "C" void* fn_03119bf4(const void*, unsigned int) { return 0; }

extern "C" bool fn_03119bfc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487e78, data_10487e74, data_10282724, Token,
                            data_10485ed4, data_10486d3c, data_10282714, Token, data_10485ed0,
                            data_10486d38, data_10282704);

extern "C" bool fn_03119c04(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" bool fn_03119d90(void* p) { return true; }

extern "C" void fn_03119d98(void* p) { *((unsigned char*)p + 32) = 0; }
