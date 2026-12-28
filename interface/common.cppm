export module SQLiteWrapper:common;

export namespace SQLite {

template<typename T>
struct Status {
    /** The current value. */
    T value;

    /** The highest instantaneous value. */
    T highwater;
};

}

