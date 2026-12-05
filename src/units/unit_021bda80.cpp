#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/safe_string.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1004258c[];

extern "C" void* fn_021bcbfc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1004258c;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021bcc6c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021bccc0(void*, void*) { return true; }

extern "C" void fn_021bcd58(void*) {}

extern "C" bool fn_021bcfc0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_021bd004(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021bd010(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021bd01c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021bd028(void*) { return false; }

extern "C" bool fn_021bd030(void*) { return false; }

extern "C" bool fn_021bd038(void* p) { return true; }

extern "C" bool fn_021bd040(void* p) { return false; }

extern "C" bool fn_021bd048(void* p) { return false; }

extern "C" bool fn_021bd050(void*) { return true; }

extern "C" void fn_021bd058(void*) {}

extern "C" void* fn_021bd05c(void*, void*) { return 0; }

extern "C" int fn_021bd064(const void*) { return 0; }

extern "C" bool fn_021bd06c(void*, void*, void*) { return true; }

extern "C" void* fn_021bd074(const void*) { return 0; }

extern "C" bool fn_021bd07c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021bd090(void*) {}

extern "C" void* fn_021bd094(const void*, unsigned int) { return 0; }

extern "C" bool fn_021bd22c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488508, data_1048850c, data_1004256c, Token,
                            data_10485ed4, data_10486d3c, data_1004255c, Token, data_10485ed0,
                            data_10486d38, data_1004254c);

extern "C" bool fn_021bd234(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned char data_100426c4[];

extern "C" void* fn_021bd2f0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100426c4;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_021bd35c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021bd3b0(void*, void*) { return true; }

extern "C" void fn_021bd440(void*) {}

extern "C" bool fn_021bd5ac(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_021bd5f0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021bd5fc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021bd608(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021bd614(void*) { return false; }

extern "C" bool fn_021bd61c(void*) { return false; }

extern "C" bool fn_021bd624(void* p) { return true; }

extern "C" bool fn_021bd62c(void* p) { return false; }

extern "C" bool fn_021bd634(void* p) { return false; }

extern "C" bool fn_021bd63c(void*) { return true; }

extern "C" void fn_021bd644(void*) {}

extern "C" void* fn_021bd648(void*, void*) { return 0; }

extern "C" int fn_021bd650(const void*) { return 0; }

extern "C" bool fn_021bd658(void*, void*, void*) { return true; }

extern "C" void* fn_021bd660(const void*) { return 0; }

extern "C" bool fn_021bd668(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021bd67c(void*) {}

extern "C" void* fn_021bd680(const void*, unsigned int) { return 0; }

extern "C" bool fn_021bd818(void*, const void*) { return true; }

extern "C" unsigned char data_10042814[];

extern "C" void* fn_021bd8dc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10042814;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_021bd948(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021bda38(void*, void*) { return true; }

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" unsigned char data_100427f4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_021bda40(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100427f4;
    }
    fn_030ea23c(self, (char*)self + 16, &key);
}

extern "C" unsigned data_104a9684;

extern "C" float data_104a9688;

extern "C" float data_104a968c;

extern "C" unsigned data_104a9690;

extern "C" const float data_1004280c;

extern "C" const float data_10042810;

extern "C" void fn_021bda80() {
    data_104a9684 = 0;
    data_104a9688 = data_1004280c;
    data_104a968c = data_10042810;
    data_104a9690 = 0x8004efu;
}

extern "C" bool fn_021bdac0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021bdacc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021bdad8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021bdae4(void*) { return false; }

extern "C" bool fn_021bdaec(void*) { return false; }

extern "C" void fn_021bdaf8(void*) {}

extern "C" bool fn_021bdafc(void* p) { return false; }

extern "C" bool fn_021bdb04(void* p) { return false; }

extern "C" bool fn_021bdb0c(void*) { return true; }

extern "C" void fn_021bdb14(void*) {}

extern "C" void* fn_021bdb18(void*, void*) { return 0; }

extern "C" int fn_021bdb20(const void*) { return 0; }

extern "C" bool fn_021bdb28(void*, void*, void*) { return true; }

extern "C" void* fn_021bdb30(const void*) { return 0; }

extern "C" bool fn_021bdb38(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021bdb4c(void*) {}

extern "C" void* fn_021bdb50(const void*, unsigned int) { return 0; }

extern "C" bool fn_021bdb5c(void*, const void*) { return true; }
