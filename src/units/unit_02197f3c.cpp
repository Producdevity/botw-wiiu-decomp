#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1003bb24;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02197230(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_1003bb24;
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

extern "C" void fn_021972d0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02197324(void* p) { return true; }

extern "C" bool fn_021976a0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_021976e4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021976f0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021976fc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02197708(void* p) { return false; }

extern "C" bool fn_02197710(void* p) { return false; }

extern "C" bool fn_02197718(void* p) { return true; }

extern "C" bool fn_02197720(void* p) { return false; }

extern "C" bool fn_02197728(void* p) { return false; }

extern "C" bool fn_02197730(void* p) { return true; }

extern "C" void* fn_0219773c(void*, void*) { return 0; }

extern "C" int fn_02197744(const void*) { return 0; }

extern "C" bool fn_0219774c(void* p) { return true; }

extern "C" void* fn_02197754(const void*) { return 0; }

extern "C" bool fn_0219775c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02197770(void*) {}

extern "C" void* fn_02197774(const void*, unsigned int) { return 0; }

extern "C" bool fn_02197abc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104882bc, data_104882c0, data_1003badc, Token,
                            data_10485ed4, data_10486d3c, data_1003bacc, Token, data_10485ed0,
                            data_10486d38, data_1003babc);

extern "C" bool fn_02197ac4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" int data_1003bc90;

extern "C" void* fn_02197b80(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_1003bc90;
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

extern "C" void fn_02197c20(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02197ca8(void* p) { return true; }

extern "C" bool fn_02198150(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02198194(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021981a0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021981ac(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021981b8(void* p) { return false; }

extern "C" bool fn_021981c0(void* p) { return false; }

extern "C" bool fn_021981d0(void* p) { return false; }

extern "C" bool fn_021981d8(void* p) { return false; }

extern "C" bool fn_021981e0(void* p) { return true; }

extern "C" void* fn_021981ec(void*, void*) { return 0; }

extern "C" int fn_021981f4(const void*) { return 0; }

extern "C" bool fn_021981fc(void* p) { return true; }

extern "C" void* fn_02198204(const void*) { return 0; }

extern "C" bool fn_0219820c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02198220(void*) {}

extern "C" void* fn_02198224(const void*, unsigned int) { return 0; }

extern "C" bool fn_02198570(void*, const void*) { return true; }
