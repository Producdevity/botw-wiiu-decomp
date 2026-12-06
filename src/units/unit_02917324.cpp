#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e5a0(unsigned int, void*, int);

namespace {
struct ListHead {
    int first;
    int last;
};

struct Object {
    char unknown_0[0x5C];
    ListHead* list;
};
} // namespace

extern "C" int fn_02916bb0(void* object, void* heap) {
    ListHead* list = (ListHead*)fn_0308e5a0(8, heap, 4);
    if (list != 0) {
        list->first = 0;
        list->last = 0;
    }
    ((Object*)object)->list = list;
    return 1;
}

extern "C" unsigned char data_10164020[];

extern "C" unsigned char data_10164030[];

extern "C" unsigned char data_10164010[];

extern "C" unsigned char data_10163ff0[];

extern "C" unsigned char data_10164000[];

extern "C" unsigned char data_10163fe8[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

struct SwitchWheel {
    unsigned char unknown_0[32];
    void* params[6];
};

extern "C" void fn_02917194(SwitchWheel* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_10164020;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10164030;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10164010;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10163ff0;
    }
    if (true) {
        fn_030e9be0(self, &self->params[3], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10164000;
    }
    if (true) {
        fn_030e9d18(self, &self->params[4], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10163fe8;
    }
    fn_030e9ff4(self, &self->params[5], &key);
}

extern "C" unsigned data_104f0f68;

extern "C" float data_104f0f6c;

extern "C" float data_104f0f70;

extern "C" unsigned data_104f0f74;

extern "C" const float data_10164048;

extern "C" const float data_1016404c;

extern "C" void fn_02917324() {
    data_104f0f68 = 0;
    data_104f0f6c = data_10164048;
    data_104f0f70 = data_1016404c;
    data_104f0f74 = 0x8004efu;
}

extern "C" bool fn_02917364(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02917370(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0291737c(void* p) { return false; }

extern "C" bool fn_02917384(void* p) { return false; }

extern "C" bool fn_0291738c(void* p) { return true; }

extern "C" bool fn_02917394(void* p) { return false; }

extern "C" bool fn_0291739c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_029173b4(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

namespace {
struct PointerArray {
    unsigned int count;
    void* const* entries;
    bool contains(unsigned int index) const {
        return static_cast<unsigned int>(index) < static_cast<unsigned int>(count);
    }
};

struct ObjectFields {
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_029173bc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_029173dc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029173e4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dddc, data_1048dde0, data_10163f80, Token,
                            data_10485ed8, data_10486e88, data_10163f70, Token, data_10485ed0,
                            data_10486d38, data_10163f60);

extern "C" bool fn_029173f0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
