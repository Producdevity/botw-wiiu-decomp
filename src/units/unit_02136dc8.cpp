#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10029f64[];

extern "C" void* fn_02136b60(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10029f64;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02136bcc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02136c58(void*, void*) { return true; }

extern "C" unsigned data_104a1190;

extern "C" float data_104a1194;

extern "C" float data_104a1198;

extern "C" unsigned data_104a119c;

extern "C" const float data_10029f5c;

extern "C" const float data_10029f60;

extern "C" void fn_02136dc8() {
    data_104a1190 = 0;
    data_104a1194 = data_10029f5c;
    data_104a1198 = data_10029f60;
    data_104a119c = 0x8004efu;
}

extern "C" bool fn_02136e08(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02136e4c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02136e58(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02136e64(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02136e70(void*) { return false; }

extern "C" bool fn_02136e78(void*) { return false; }

extern "C" void fn_02136e84(void*) {}

extern "C" bool fn_02136e88(void* p) { return false; }

extern "C" bool fn_02136e90(void* p) { return false; }

extern "C" bool fn_02136e98(void*) { return true; }

extern "C" void fn_02136ea0(void*) {}

extern "C" void* fn_02136ea4(void*, void*) { return 0; }

extern "C" int fn_02136eac(const void*) { return 0; }

extern "C" bool fn_02136eb4(void*, void*, void*) { return true; }

extern "C" void* fn_02136ebc(const void*) { return 0; }

extern "C" bool fn_02136ec4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02136ed8(void*) {}

extern "C" void* fn_02136edc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02137078(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487ba4, data_10487ba8, data_10029f40, Token,
                            data_10485ed4, data_10486d3c, data_10029f30, Token, data_10485ed0,
                            data_10486d38, data_10029f20);

extern "C" bool fn_02137080(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
