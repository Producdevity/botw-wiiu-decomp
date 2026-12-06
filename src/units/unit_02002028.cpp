namespace {
struct InferredTable {
    unsigned char unknown_0[576];
    unsigned count;
    char** entries;
};
struct InferredOwner {
    unsigned char unknown_0[120];
    InferredTable* table;
};
struct InferredActor {
    unsigned char unknown_0[924];
    InferredOwner* owner;
};
struct InferredObject {
    InferredActor* actor;
};
} // namespace

extern "C" char* fn_02001d60(void* context) {
    const InferredObject* object = static_cast<const InferredObject*>(context);
    InferredTable* table = object->actor->owner->table;
    char** entry = table->entries;
    if (table->count > 5)
        entry += 5;
    return *entry;
}

extern "C" unsigned data_104990ac;

extern "C" float data_104990b0;

extern "C" float data_104990b4;

extern "C" unsigned data_104990b8;

extern "C" const float data_10000bb8;

extern "C" const float data_10000bbc;

extern "C" void fn_02002028() {
    data_104990ac = 0;
    data_104990b0 = data_10000bb8;
    data_104990b4 = data_10000bbc;
    data_104990b8 = 0x8004efu;
}
