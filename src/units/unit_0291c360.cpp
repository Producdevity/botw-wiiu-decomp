#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"
#include "botw/safe_string.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0291a900(void*, const void*);

extern "C" unsigned char data_10164f50[];

extern "C" void* fn_0291b478(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0291a900(storage, a);
    *(const void**)((char*)storage + 12) = data_10164f50;
    *(unsigned*)((char*)storage + 44) = 0;
    return storage;
}

extern "C" void fn_0291a998(void* object, unsigned flags);

extern "C" void fn_0291b4e4(void* object, unsigned flags) {
    teardown::destroy<fn_0291a998, 0, 0>(object, flags);
}

extern "C" bool fn_0291b960(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0291b9a4(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0291bb18(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0291bb24(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0291bb30(void*) { return false; }

extern "C" bool fn_0291bb38(void*) { return false; }

extern "C" bool fn_0291bb40(void* p) { return true; }

extern "C" bool fn_0291bb48(void*, void*) { return true; }

extern "C" bool fn_0291bb50(void* p) { return false; }

extern "C" bool fn_0291bb58(void* p) { return false; }

extern "C" bool fn_0291bb60(void*) { return true; }

extern "C" void fn_0291bb68(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0291be54(const void* object) {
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
    unsigned char storage[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_0291be5c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0291be7c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0291be84(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048de44, data_1048de48, data_10164efc, Pointer,
                            data_1048de40, data_1048de3c, data_10164eec, Pointer, data_10485ed8,
                            data_10486e88, data_10164edc, Pointer, data_10485ed0, data_10486d38,
                            data_10164ecc);

extern "C" bool fn_0291be90(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_101650fc[];

extern "C" void* fn_0291bf8c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_101650fc;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0291bff8(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" unsigned char data_101650e0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0291c320(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101650e0;
    }
    fn_030ea284(self, (char*)self + 36, &key);
}

extern "C" unsigned data_104f1410;

extern "C" float data_104f1414;

extern "C" float data_104f1418;

extern "C" unsigned data_104f141c;

extern "C" const float data_101650f4;

extern "C" const float data_101650f8;

extern "C" void fn_0291c360() {
    data_104f1410 = 0;
    data_104f1414 = data_101650f4;
    data_104f1418 = data_101650f8;
    data_104f141c = 0x8004efu;
}

extern "C" bool fn_0291c3a0(void*) { return false; }

extern "C" bool fn_0291c3a8(void*) { return false; }

extern "C" bool fn_0291c3b0(void* p) { return true; }

extern "C" bool fn_0291c3b8(void*, void*) { return true; }

extern "C" void fn_0291c3c0(void*) {}

extern "C" bool fn_0291c3c4(void* p) { return false; }

extern "C" bool fn_0291c3cc(void* p) { return false; }

extern "C" bool fn_0291c3d4(void*) { return true; }

extern "C" void fn_0291c3dc(void*) {}

extern "C" int fn_0291c3ec(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_0291c3f4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0291c414(void*, const void*) { return false; }

extern "C" void fn_0291c41c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }
