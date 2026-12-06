struct Opaque_03b9b7b4 {
    unsigned char unknown_0[4];
    unsigned int value;
};

struct AssetCallTable {
    unsigned char unknown_00[24];
    unsigned int paramStartPos;
};

struct StringEntryTable;

struct Accessor;

extern "C" int fn_03b97cbc(Accessor* self, const AssetCallTable* assetCallTable, const char* name,
                           ...);

extern "C" const void* fn_03b97c28(Accessor* self, unsigned int paramStartPos, int index);

extern "C" const char* fn_03b97e5c(Accessor* self, const void* param);

extern "C" const char* fn_03b970d4(const StringEntryTable* table, unsigned int index);

extern "C" unsigned int fn_03b9b7b4(const Opaque_03b9b7b4* object);

extern "C" const char data_103c5e50[];

extern "C" const char data_103c5e54[];

struct Accessor {
    unsigned char unknown_00[8];
    const Opaque_03b9b7b4* system;

    const char* getValue(const char* name, const AssetCallTable* assetCallTable, int index,
                         const char* fallback) {
        if (fn_03b97cbc(this, assetCallTable, name) == 0) {
            return fallback;
        }
        const void* param = fn_03b97c28(this, assetCallTable->paramStartPos, index);
        if (param != 0) {
            return fn_03b97e5c(this, param);
        }
        return fn_03b970d4(reinterpret_cast<const StringEntryTable*>(fn_03b9b7b4(system)), index);
    }
};

extern "C" const char* fn_03b8f48c(Accessor* self, const AssetCallTable* assetCallTable) {
    return self->getValue(data_103c5e54, assetCallTable, 1, data_103c5e50);
}

namespace {
struct Vtable {
    unsigned char unknown_0[0x5C];
    unsigned int (*getFlags)();
};

struct FlagsQueryVtableTarget {
    unsigned char unknown_0[0xC];
    Vtable* vtable;
};
} // namespace

extern "C" int fn_03b8f62c(void* owner) {
    FlagsQueryVtableTarget* object = static_cast<FlagsQueryVtableTarget*>(owner);
    return (object->vtable->getFlags() >> 1) & 1;
}

extern "C" void fn_03b99360(int, int, int, int);

extern "C" void fn_03b902c0(int value, int index, int count) {
    fn_03b99360(value, index, 7, count);
}

extern "C" void fn_03b902cc(int value, int index, int count) {
    fn_03b99360(value, index, 8, count);
}

extern "C" void fn_03b902d8(int value, int index, int count) {
    fn_03b99360(value, index, 9, count);
}

extern "C" void fn_03b90318(int value, int index, int count) {
    fn_03b99360(value, index, 13, count);
}
