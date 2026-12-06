#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e5a0(unsigned int, void*, int);

namespace {
struct ListHead {
    int first;
    int last;
};

struct ListSlotOwner {
    char unknown_0[0xDC];
    ListHead* list;
};
} // namespace

extern "C" int fn_021781ac(void* object, void* heap) {
    ListHead* list = (ListHead*)fn_0308e5a0(8, heap, 4);
    if (list != 0) {
        list->first = 0;
        list->last = 0;
    }
    static_cast<ListSlotOwner*>(object)->list = list;
    return 1;
}

extern "C" unsigned char data_10036670[];

extern "C" unsigned char data_1003667c[];

extern "C" unsigned char data_10036660[];

extern "C" unsigned char data_10036698[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_030ea03c(void*, void*, void*);

struct DungeonRotateGyro {
    unsigned char unknown_0[16];
    void* params[4];
};

extern "C" void fn_02179114(DungeonRotateGyro* self) {
    SafeString key;
    SafeString* k = &key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_10036670;
    if (true) {
        fn_030e9be0(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1003667c;
    }
    if (true) {
        fn_030e9d18(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10036660;
    }
    if (true) {
        fn_030e9ff4(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10036698;
    }
    fn_030ea03c(self, &self->params[3], k);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021793f0(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" bool fn_0217941c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02179428(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02179434(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02179440(void* p) { return false; }

extern "C" bool fn_02179448(void* p) { return false; }

extern "C" bool fn_02179450(void* p) { return true; }

extern "C" bool fn_02179458(void* p) { return false; }

extern "C" bool fn_02179460(void* p) { return false; }

extern "C" bool fn_02179468(void* p) { return true; }

extern "C" void* fn_02179474(void*, void*) { return 0; }

extern "C" int fn_0217947c(const void*) { return 0; }

extern "C" bool fn_02179484(void* p) { return true; }

extern "C" void* fn_0217948c(const void*) { return 0; }

extern "C" bool fn_02179494(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021794a8(void*) {}

extern "C" void* fn_021794ac(const void*, unsigned int) { return 0; }

extern "C" bool fn_021794b4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048809c, data_10488098, data_10036614, Token,
                            data_10485ed4, data_10486d3c, data_10036604, Token, data_10485ed0,
                            data_10486d38, data_100365f4);

extern "C" bool fn_021794bc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
