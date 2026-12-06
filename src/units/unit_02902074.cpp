#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_029016b4(void* p) { return true; }

extern "C" void fn_029016bc(void*, int);

extern "C" void fn_037b8284(void* receiver, const void* key, void* value);

extern "C" unsigned char data_1015fa4c[];

extern "C" void fn_0290175c(void* self, void* value) {
    fn_029016bc(self, 1);
    const void* key = data_1015fa4c;
    fn_037b8284(self, key, value);
}

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" unsigned char data_1015fa68[];

extern "C" void fn_02901870(void* self, void* value) {
    fn_029016bc(self, 1);
    const void* key = data_1015fa68;
    fn_037b8284(self, key, value);
}

extern "C" unsigned char data_1015fa88[];

extern "C" void fn_02901a44(void* self, void* value) {
    fn_029016bc(self, 0);
    const void* key = data_1015fa88;
    fn_037b8284(self, key, value);
}

extern "C" const float data_1015fa48;

extern "C" bool fn_02901a94(void* p) { return !(*(float*)((char*)p + 64) > data_1015fa48); }

extern "C" unsigned char data_1015fb00[];

extern "C" unsigned char data_1015faec[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_02901e94(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1015fb00;
        fn_030e9b44(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1015faec;
    }
    fn_030e9b44(self, (char*)self + 36, &key);
}

extern "C" bool fn_029020c8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_029020d4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_029020e0(void* p) { return false; }

extern "C" bool fn_029020e8(void* p) { return false; }

extern "C" bool fn_029020f0(void* p) { return true; }

extern "C" bool fn_029020f8(void* p) { return false; }

extern "C" bool fn_02902100(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02902118(const void* object) {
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

extern "C" void* fn_02902120(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02902140(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02902148(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dcc4, data_1048dcc8, data_1015fa38, Token,
                            data_10485ed8, data_10486e88, data_1015fa00, Token, data_10485ed0,
                            data_10486d38, data_1015f9f0);

extern "C" bool fn_02902154(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
