#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009cad8[];

extern "C" void* fn_023aab54(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1009cad8;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023aabc4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023aac18(void*, void*) { return true; }

extern "C" void fn_030ea2cc(void*);

extern "C" int fn_03794838(void*, void*, void*);

extern "C" void fn_023aad1c(void* object) {
    if (fn_03794838(object, 0, 0) != 0) {
        fn_030ea2cc(object);
    }
}

extern "C" void fn_023aad60(void*) {}

extern "C" unsigned data_104bfd60;

extern "C" float data_104bfd64;

extern "C" float data_104bfd68;

extern "C" unsigned data_104bfd6c;

extern "C" const float data_1009cad0;

extern "C" const float data_1009cad4;

extern "C" void fn_023aaed4() {
    data_104bfd60 = 0;
    data_104bfd64 = data_1009cad0;
    data_104bfd68 = data_1009cad4;
    data_104bfd6c = 0x8004efu;
}

extern "C" bool fn_023aaf14(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_023aaf58(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023aaf64(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023aaf70(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023aaf7c(void*) { return false; }

extern "C" bool fn_023aaf84(void*) { return false; }

extern "C" bool fn_023aaf8c(void* p) { return true; }

extern "C" bool fn_023aaf94(void* p) { return false; }

extern "C" bool fn_023aaf9c(void* p) { return false; }

extern "C" bool fn_023aafa4(void*) { return true; }

extern "C" void fn_023aafac(void*) {}

extern "C" void* fn_023aafb0(void*, void*) { return 0; }

extern "C" int fn_023aafb8(const void*) { return 0; }

extern "C" bool fn_023aafc0(void*, void*, void*) { return true; }

extern "C" void* fn_023aafc8(const void*) { return 0; }

extern "C" bool fn_023aafd0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023aafe4(void*) {}

extern "C" void* fn_023aafe8(const void*, unsigned int) { return 0; }

extern "C" bool fn_023ab180(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a57c, data_1048a580, data_1009ca8c, Token,
                            data_10485ed4, data_10486d3c, data_1009ca7c, Token, data_10485ed0,
                            data_10486d38, data_1009ca6c);

extern "C" bool fn_023ab188(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
