#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10042308[];

extern "C" void* fn_021bbf38(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10042308;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021bbfa8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021bbffc(void*, void*) { return true; }

extern "C" void fn_021bc040(void*) {}

extern "C" unsigned data_104a9664;

extern "C" float data_104a9668;

extern "C" float data_104a966c;

extern "C" unsigned data_104a9670;

extern "C" const float data_10042300;

extern "C" const float data_10042304;

extern "C" void fn_021bc2a8() {
    data_104a9664 = 0;
    data_104a9668 = data_10042300;
    data_104a966c = data_10042304;
    data_104a9670 = 0x8004efu;
}

extern "C" bool fn_021bc2e8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_021bc32c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021bc338(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021bc344(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021bc350(void*) { return false; }

extern "C" bool fn_021bc358(void*) { return false; }

extern "C" bool fn_021bc360(void* p) { return true; }

extern "C" bool fn_021bc368(void* p) { return false; }

extern "C" bool fn_021bc370(void* p) { return false; }

extern "C" bool fn_021bc378(void*) { return true; }

extern "C" void fn_021bc380(void*) {}

extern "C" void* fn_021bc384(void*, void*) { return 0; }

extern "C" int fn_021bc38c(const void*) { return 0; }

extern "C" bool fn_021bc394(void*, void*, void*) { return true; }

extern "C" void* fn_021bc39c(const void*) { return 0; }

extern "C" bool fn_021bc3a4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021bc3b8(void*) {}

extern "C" void* fn_021bc3bc(const void*, unsigned int) { return 0; }

extern "C" bool fn_021bc554(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104884f8, data_104884fc, data_100422d8, Token,
                            data_10485ed4, data_10486d3c, data_100422c8, Token, data_10485ed0,
                            data_10486d38, data_100422b8);

extern "C" bool fn_021bc55c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
