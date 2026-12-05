#ifndef BOTW_BOUNDED_RECORD_LOOKUP_H
#define BOTW_BOUNDED_RECORD_LOOKUP_H

namespace bounded_record_lookup {

struct KeyRecord {
    unsigned char prefix[8];
    const unsigned char* key;
};

struct ValueRecord {
    unsigned char prefix[4];
    const void* value;
    unsigned char suffix[4];
};

template <typename Record>
struct RecordArray {
    unsigned int count;
    const Record* records;
};

struct RecordTables {
    unsigned char prefix[12];
    RecordArray<KeyRecord> keys;
    RecordArray<ValueRecord> values;
};

// An index past the count reads the record at the array start.
template <typename Record>
inline const Record* record_at(const RecordArray<Record>& array, unsigned int index) {
    unsigned int offset = array.count;
    unsigned long records = reinterpret_cast<unsigned long>(array.records);
    if (index < offset) {
        offset = index * sizeof(Record);
        records += offset;
    }
    return reinterpret_cast<const Record*>(records);
}

typedef char KeyRecordSize[sizeof(KeyRecord) == 12 ? 1 : -1];
typedef char ValueRecordSize[sizeof(ValueRecord) == 12 ? 1 : -1];
typedef char RecordTablesSize[sizeof(RecordTables) == 28 ? 1 : -1];

inline unsigned int key_count(const void* owner) {
    return static_cast<const RecordTables*>(owner)->keys.count;
}

inline const unsigned char* key_at(const void* owner, unsigned int index) {
    return record_at(static_cast<const RecordTables*>(owner)->keys, index)->key;
}

inline const void* value_at(const void* owner, unsigned int index) {
    return record_at(static_cast<const RecordTables*>(owner)->values, index)->value;
}

}

#endif
