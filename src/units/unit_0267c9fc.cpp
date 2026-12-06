#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0267e344(void* object, unsigned flags);

extern "C" void fn_0267c608(void* object, unsigned flags) {
    teardown::destroy<fn_0267e344, 0, 0>(object, flags);
}

extern "C" unsigned char data_10107d7c[];

extern "C" unsigned char data_10107d6c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_026812d0(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_0267c84c(void* self) {
    SafeString key;
    if (true) {
        fn_026812d0(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10107d7c;
        fn_030e9b44(self, (char*)self + 264, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10107d6c;
    }
    fn_030e9b44(self, (char*)self + 268, &key);
}

extern "C" int fn_02681a9c(void* object);

extern "C" int fn_0269d440(void* owner);

namespace {
struct Object {
    void* owner;
    char unknown_4[0x110];
    unsigned char flag;
};
} // namespace

extern "C" int fn_0267c994(void* object) {
    if (fn_0269d440(((Object*)object)->owner) == 0) {
        return 0;
    }
    int result = 1;
    if (((Object*)object)->flag == 0) {
        result = fn_02681a9c(object);
    }
    return result;
}

extern "C" bool fn_0267ca50(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0267ca5c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0267ca68(void* p) { return false; }

extern "C" bool fn_0267ca70(void* p) { return false; }

extern "C" bool fn_0267ca78(void* p) { return true; }

extern "C" bool fn_0267ca80(void* p) { return false; }

extern "C" bool fn_0267ca88(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0267caa0(const void* object) {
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

extern "C" void* fn_0267caa8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0267cac8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0267cad0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0267cadc(void* p) { return true; }

typedef bool (*Query)(void*);

extern "C" bool fn_0267cae4(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[83])(p);
}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048c44c, data_1048c450, data_10107d18, Pointer,
                            data_1048c444, data_1048c448, data_10107d08, Pointer, data_1048b288,
                            data_1048b284, data_10107cf8, Token, data_10485ed8, data_10486e88,
                            data_10107ce8, Token, data_10485ed0, data_10486d38, data_10107cd8);

extern "C" bool fn_0267cbb0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
