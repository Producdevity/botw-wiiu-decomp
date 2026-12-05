extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0356d948(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void fn_0356d988() {}

extern "C" void fn_0356fe7c(void* p, unsigned char v) { *((unsigned char*)p + 596) = v; }

extern "C" void fn_035705a4(void* object, void* other) {
    *(unsigned char*)((char*)object + 516) = *(unsigned char*)other;
}

extern "C" unsigned data_10556444;

extern "C" float data_10556448;

extern "C" float data_1055644c;

extern "C" unsigned data_10556450;

extern "C" const float data_102e38a0;

extern "C" const float data_102e3820;

extern "C" void fn_03570778() {
    data_10556444 = 0;
    data_10556448 = data_102e38a0;
    data_1055644c = data_102e3820;
    data_10556450 = 0x8004efu;
}
