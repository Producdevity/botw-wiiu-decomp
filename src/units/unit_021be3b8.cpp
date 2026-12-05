#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/safe_string.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1004294c[];

extern "C" void* fn_021bdc20(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1004294c;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021bdc8c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021bdd38(void*, void*) { return true; }

extern "C" bool fn_021bdea8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_021bdeec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021bdef8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021bdf04(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021bdf10(void*) { return false; }

extern "C" bool fn_021bdf18(void*) { return false; }

extern "C" void fn_021bdf24(void*) {}

extern "C" bool fn_021bdf28(void* p) { return false; }

extern "C" bool fn_021bdf30(void* p) { return false; }

extern "C" bool fn_021bdf38(void*) { return true; }

extern "C" void fn_021bdf40(void*) {}

extern "C" void* fn_021bdf44(void*, void*) { return 0; }

extern "C" int fn_021bdf4c(const void*) { return 0; }

extern "C" bool fn_021bdf54(void*, void*, void*) { return true; }

extern "C" void* fn_021bdf5c(const void*) { return 0; }

extern "C" bool fn_021bdf64(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021bdf78(void*) {}

extern "C" void* fn_021bdf7c(const void*, unsigned int) { return 0; }

extern "C" bool fn_021be118(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488520, data_10488524, data_10042934, Token,
                            data_10485ed4, data_10486d3c, data_10042924, Token, data_10485ed0,
                            data_10486d38, data_10042914);

extern "C" bool fn_021be120(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned char data_10042a9c[];

extern "C" void* fn_021be1dc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10042a9c;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_021be248(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021be370(void*, void*) { return true; }

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" unsigned char data_10042a7c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_021be378(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10042a7c;
    }
    fn_030ea23c(self, (char*)self + 16, &key);
}

extern "C" unsigned data_104a9694;

extern "C" float data_104a9698;

extern "C" float data_104a969c;

extern "C" unsigned data_104a96a0;

extern "C" const float data_10042a94;

extern "C" const float data_10042a98;

extern "C" void fn_021be3b8() {
    data_104a9694 = 0;
    data_104a9698 = data_10042a94;
    data_104a969c = data_10042a98;
    data_104a96a0 = 0x8004efu;
}

extern "C" bool fn_021be3f8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021be404(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021be410(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021be41c(void*) { return false; }

extern "C" bool fn_021be424(void*) { return false; }

extern "C" void fn_021be430(void*) {}

extern "C" bool fn_021be434(void* p) { return false; }

extern "C" bool fn_021be43c(void* p) { return false; }

extern "C" bool fn_021be444(void*) { return true; }

extern "C" void fn_021be44c(void*) {}

extern "C" void* fn_021be450(void*, void*) { return 0; }

extern "C" int fn_021be458(const void*) { return 0; }

extern "C" bool fn_021be460(void*, void*, void*) { return true; }

extern "C" void* fn_021be468(const void*) { return 0; }

extern "C" bool fn_021be470(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021be484(void*) {}

extern "C" void* fn_021be488(const void*, unsigned int) { return 0; }

extern "C" bool fn_021be494(void*, const void*) { return true; }
