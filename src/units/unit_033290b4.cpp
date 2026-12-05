#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_03328dc4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" int data_102b13ac;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_03328e18(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_102b13ac;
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

extern "C" void fn_030ea2e0(void*);

extern "C" void fn_0344afc8(void*, void*);

extern "C" void* fn_037966a8(void*);

extern "C" const unsigned char data_10549dd0[];

extern "C" void fn_03328fa4(void** slot) {
    void* target;

    target = fn_037966a8(*slot);
    if (target == 0) {
        fn_030ea2e0(slot);
        return;
    }
    fn_0344afc8(target, (void*)data_10549dd0);
}

extern "C" unsigned char data_102b1394[];

extern "C" unsigned char data_102b138c[];

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_03329040(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_102b1394;
        fn_030e9d18(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_102b138c;
    }
    fn_030e9aa8(self, (char*)self + 20, &key);
}

extern "C" bool fn_03329108(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03329114(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03329120(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0332912c(void* p) { return false; }

extern "C" bool fn_03329134(void* p) { return false; }

extern "C" bool fn_0332913c(void* p) { return true; }

extern "C" bool fn_03329144(void* p) { return true; }

extern "C" bool fn_0332914c(void* p) { return false; }

extern "C" bool fn_03329154(void* p) { return false; }

extern "C" bool fn_0332915c(void* p) { return true; }

extern "C" void* fn_03329168(void*, void*) { return 0; }

extern "C" int fn_03329170(const void*) { return 0; }

extern "C" bool fn_03329178(void* p) { return true; }

extern "C" void* fn_03329180(const void*) { return 0; }

extern "C" bool fn_03329188(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0332919c(void*) {}

extern "C" void* fn_033291a0(const void*, unsigned int) { return 0; }

extern "C" bool fn_033291a8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489dc0, data_10489dc4, data_102b1374, Token,
                            data_10485ed4, data_10486d3c, data_102b1364, Token, data_10485ed0,
                            data_10486d38, data_102b1354);

extern "C" bool fn_033291b0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
