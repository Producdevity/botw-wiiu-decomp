#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"

extern "C" int data_1029b28c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0326abec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_1029b28c;
    void* member = (char*)storage + 16;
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

extern "C" unsigned char data_1029b280[];

extern "C" void fn_030e9fac(void*, void*, void*);

extern "C" void fn_0326ac80(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1029b280;
    }
    fn_030e9fac(self, (char*)self + 16, &key);
}

extern "C" bool fn_0326acc0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0326accc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0326acd8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0326ace4(void* p) { return false; }

extern "C" bool fn_0326acec(void* p) { return false; }

extern "C" bool fn_0326acf4(void* p) { return true; }

extern "C" bool fn_0326acfc(void* p) { return true; }

extern "C" bool fn_0326ad04(void* p) { return false; }

extern "C" bool fn_0326ad0c(void* p) { return false; }

extern "C" bool fn_0326ad14(void* p) { return true; }

extern "C" void* fn_0326ad20(void*, void*) { return 0; }

extern "C" int fn_0326ad28(const void*) { return 0; }

extern "C" bool fn_0326ad30(void* p) { return true; }

extern "C" void* fn_0326ad38(const void*) { return 0; }

extern "C" bool fn_0326ad40(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0326ad54(void*) {}

extern "C" void* fn_0326ad58(const void*, unsigned int) { return 0; }

extern "C" bool fn_0326ad60(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fe34, data_1049292c, data_1029b270, Token,
                            data_10485ed4, data_10486d3c, data_1029b260, Token, data_10485ed0,
                            data_10486d38, data_1029b250);

extern "C" bool fn_0326ad68(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0326ae30(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_0326af64(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0326afb8(void* p) { return true; }

extern "C" bool fn_0326be18(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0326be5c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0326be68(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0326be74(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0326be80(void* p) { return false; }

extern "C" bool fn_0326be88(void* p) { return false; }

extern "C" bool fn_0326be90(void* p) { return true; }

extern "C" bool fn_0326be98(void* p) { return false; }

extern "C" bool fn_0326bea0(void* p) { return false; }

extern "C" bool fn_0326bea8(void* p) { return true; }

extern "C" void* fn_0326beb4(void*, void*) { return 0; }

extern "C" int fn_0326bebc(const void*) { return 0; }

extern "C" bool fn_0326bec4(void* p) { return true; }

extern "C" void* fn_0326becc(const void*) { return 0; }

extern "C" bool fn_0326bed4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0326bee8(void*) {}

extern "C" void* fn_0326beec(const void*, unsigned int) { return 0; }

extern "C" bool fn_0326c234(void*, const void*) { return true; }
