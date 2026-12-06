extern "C" int fn_0326ff08(void*);

struct StateRecordRef;

extern "C" bool fn_0378c788(const StateRecordRef*);

extern "C" int fn_0378c7b0(void*);

namespace {
struct StateRecordPairTarget {
    char unknown_0[8];
    char first[8];
    char second[1];
};
} // namespace

extern "C" int fn_0326ff48(void* object) {
    if (fn_0326ff08(object) != 0 &&
        (fn_0378c788(reinterpret_cast<const StateRecordRef*>(
             static_cast<StateRecordPairTarget*>(object)->first)) != 0 ||
         fn_0378c7b0(static_cast<StateRecordPairTarget*>(object)->first) != 0) &&
        (fn_0378c788(reinterpret_cast<const StateRecordRef*>(
             static_cast<StateRecordPairTarget*>(object)->second)) != 0 ||
         fn_0378c7b0(static_cast<StateRecordPairTarget*>(object)->second) != 0)) {
        return 1;
    }
    return 0;
}

extern "C" unsigned data_1054c9f0;

extern "C" float data_1054c9f4;

extern "C" float data_1054c9f8;

extern "C" unsigned data_1054c9fc;

extern "C" const float data_1029c164;

extern "C" const float data_1029c168;

extern "C" void fn_03270dac() {
    data_1054c9f0 = 0;
    data_1054c9f4 = data_1029c164;
    data_1054c9f8 = data_1029c168;
    data_1054c9fc = 0x8004efu;
}
