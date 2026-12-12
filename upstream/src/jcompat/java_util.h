/*
 * Copyright (C) 2014 Alfons Wirtz — C++/Qt port of FreeRouting (GPLv3)
 */
#ifndef FR_JAVA_UTIL_H
#define FR_JAVA_UTIL_H

#include "java_lang.h"
#include "java_math.h"
#include <list>
#include <set>
#include <map>
#include <deque>
#include <vector>
#include <iterator>
#include <algorithm>
#include <functional>
#include <QtCore/QFile>
#include <QtCore/QTextStream>
#include <QtCore/QLocale>
#include <QtCore/QDateTime>
#include <QtCore/QCoreApplication>
#include <QtCore/QMap>

namespace java {
namespace util {

template<typename T>
inline bool java_ptr_same(T a, T b)
{
    if (a == b)
        return true;
    if constexpr (std::is_pointer<T>::value) {
        if (!a || !b)
            return false;
        using P = typename std::remove_pointer<T>::type;
        if constexpr (java::is_polymorphic_safe<P>::value) {
            return static_cast<const void*>(dynamic_cast<const lang::Object*>(a))
                == static_cast<const void*>(dynamic_cast<const lang::Object*>(b));
        }
    }
    return false;
}

template<typename T>
int java_compare(T a, T b);

template<typename T>
int java_compare(T* a, T* b)
{
    if (java_ptr_same(a, b))
        return 0;
    if (a == nullptr)
        return -1;
    if (b == nullptr)
        return 1;
    const int c = a->compareTo(b);
    const int d = b->compareTo(a);
    if (c == 0 || d == 0)
        return 0;
    // Item.compareTo returns 1 for a non-Item. Both directions then have
    // the same sign, which is not a strict weak order and std::map::find
    // can miss keys that are still in the tree (dead traces stay in item_list).
    if ((c > 0) == (d > 0)) {
        const void* pa = dynamic_cast<const lang::Object*>(a);
        const void* pb = dynamic_cast<const lang::Object*>(b);
        if (!pa)
            pa = a;
        if (!pb)
            pb = b;
        return pa < pb ? -1 : 1;
    }
    return c;
}

inline int java_compare(const QString& a, const QString& b) { return a.compare(b); }
inline int java_compare(int32_t a, int32_t b) { return a < b ? -1 : (a > b ? 1 : 0); }
inline int java_compare(int64_t a, int64_t b) { return a < b ? -1 : (a > b ? 1 : 0); }
inline int java_compare(double a, double b) { return a < b ? -1 : (a > b ? 1 : 0); }

template<typename T>
int java_compare(const java::Array<T>& a, const java::Array<T>& b)
{
    if (a.is_null && b.is_null)
        return 0;
    if (a.is_null)
        return -1;
    if (b.is_null)
        return 1;
    int32_t n = a.length < b.length ? a.length : b.length;
    for (int32_t i = 0; i < n; ++i)
    {
        int c = java_compare(a[i], b[i]);
        if (c != 0)
            return c;
    }
    return a.length < b.length ? -1 : (a.length > b.length ? 1 : 0);
}

template<typename T>
struct Less {
    bool operator()(const T& a, const T& b) const { return java_compare(a, b) < 0; }
};

class IteratorImpl {
public:
    virtual ~IteratorImpl() = default;
    virtual bool hasNext() = 0;
    virtual java::lang::ObjRef next() = 0;
    virtual void remove() {}
};
template<typename T = java::lang::Object*>
using Iterator = IteratorImpl;

template<typename T>
class Collection : public virtual java::lang::Object {
public:
    virtual ~Collection() = default;
    virtual bool add(T e) = 0;
    template<typename U>
    bool add(U e) { return add(java::narrow<T>(e)); }
    virtual bool remove(T e) = 0;
    template<typename U, typename = std::enable_if_t<!std::is_same<typename std::decay<U>::type, T>::value>>
    bool remove(U e) { return remove(java::narrow<T>(e)); }
    virtual void clear() = 0;
    virtual bool isEmpty() const = 0;
    virtual int32_t size() const = 0;
    virtual bool contains(T e) const = 0;
    virtual Iterator<T>* iterator() = 0;
    virtual void forEach(const std::function<void(T)>& fn)
    {
        auto* it = iterator();
        if (!it)
            return;
        while (it->hasNext())
            fn(java::narrow<T>(it->next()));
        delete it;
    }
    template<typename C>
    bool addAll(C* c)
    {
        if (!c)
            return false;
        bool ch = false;
        if constexpr (std::is_convertible<C*, Collection<T>*>::value) {
            Collection<T>* col = c;
            col->forEach([&](T e) { ch = add(e) || ch; });
            return ch;
        }
        auto* it = c->iterator();
        while (it->hasNext())
            ch = add(java::narrow<T>(it->next())) || ch;
        delete it;
        return ch;
    }
    template<typename C>
    bool removeAll(C* c)
    {
        if (!c)
            return false;
        bool ch = false;
        if constexpr (std::is_convertible<C*, Collection<T>*>::value) {
            Collection<T>* col = c;
            col->forEach([&](T e) { ch = remove(e) || ch; });
            return ch;
        }
        auto* it = c->iterator();
        while (it->hasNext())
            ch = remove(java::narrow<T>(it->next())) || ch;
        delete it;
        return ch;
    }
};

template<typename T>
class ListIteratorImpl;

template<typename T = java::lang::Object*>
class LinkedList : public Collection<T> {
public:
    std::list<T> data;
    LinkedList() = default;
    explicit LinkedList(Collection<T>* c)
    {
        if (c)
            this->addAll(c);
    }
    template<typename U>
    explicit LinkedList(Collection<U>* c)
    {
        if (c)
            this->addAll(c);
    }
    explicit LinkedList(int32_t) {}
    bool add(T e) override { data.push_back(e); return true; }
    template<typename U>
    bool add(U e)
    {
        if constexpr (std::is_same<U, T>::value)
            data.push_back(e);
        else
            data.push_back(java::narrow<T>(e));
        return true;
    }
    void addFirst(T e) { data.push_front(e); }
    void addLast(T e) { data.push_back(e); }
    T getFirst() { return data.empty() ? T() : data.front(); }
    T getLast() { return data.empty() ? T() : data.back(); }
    T removeFirst() { T v = data.front(); data.pop_front(); return v; }
    T removeLast() { T v = data.back(); data.pop_back(); return v; }
    bool remove(T e) override
    {
        auto it = std::find_if(data.begin(), data.end(), [&](const T& x) {
            return java_ptr_same(x, e);
        });
        if (it == data.end())
            return false;
        data.erase(it);
        return true;
    }
    template<typename U, typename = std::enable_if_t<!std::is_same<typename std::decay<U>::type, T>::value>>
    bool remove(U e) { return remove(java::narrow<T>(e)); }
    void clear() override { data.clear(); }
    bool isEmpty() const override { return data.empty(); }
    int32_t size() const override { return static_cast<int32_t>(data.size()); }
    bool contains(T e) const override
    {
        return std::find_if(data.begin(), data.end(), [&](const T& x) {
            return java_ptr_same(x, e);
        }) != data.end();
    }
    T get(int32_t i) const
    {
        auto it = data.begin();
        std::advance(it, i);
        return *it;
    }
    T remove(int32_t i)
    {
        auto it = data.begin();
        std::advance(it, i);
        T v = *it;
        data.erase(it);
        return v;
    }
    T set(int32_t i, T e)
    {
        auto it = data.begin();
        std::advance(it, i);
        T old = *it;
        *it = e;
        return old;
    }
    int32_t indexOf(T e) const
    {
        int32_t i = 0;
        for (const auto& x : data)
        {
            if (java_ptr_same(x, e))
                return i;
            ++i;
        }
        return -1;
    }
    Iterator<T>* iterator() override;
    void forEach(const std::function<void(T)>& fn) override
    {
        for (auto e : data)
            fn(e);
    }
    auto begin() { return data.begin(); }
    auto end() { return data.end(); }
    auto begin() const { return data.begin(); }
    auto end() const { return data.end(); }
};

template<typename T>
class LinkedListIter : public IteratorImpl {
public:
    std::list<T>& data;
    typename std::list<T>::iterator it, ed, last;
    bool has_last = false;
    LinkedListIter(std::list<T>& d)
        : data(d), it(d.begin()), ed(d.end()), last(d.end())
    {
    }
    bool hasNext() override { return it != ed; }
    java::lang::ObjRef next() override
    {
        last = it;
        has_last = true;
        T v = *it;
        ++it;
        if constexpr (std::is_pointer<T>::value)
            return java::narrow<java::lang::Object*>(v);
        else if constexpr (std::is_same<T, QString>::value)
            return java::lang::ObjRef(v);
        else
            return java::lang::ObjRef();
    }
    void remove() override
    {
        if (!has_last)
            return;
        data.erase(last);
        has_last = false;
    }
};

template<typename T>
Iterator<T>* LinkedList<T>::iterator() { return new LinkedListIter<T>(data); }

template<typename T = java::lang::Object*>
class Vector : public LinkedList<T> {
public:
    Vector() = default;
    explicit Vector(int32_t n) : LinkedList<T>(n) {}
    void addElement(T e) { this->add(e); }
    T firstElement() { return this->getFirst(); }
    T lastElement() { return this->getLast(); }
    T elementAt(int32_t i) const { return this->get(i); }
    void setElementAt(T e, int32_t i) { this->set(i, e); }
};

template<typename T = java::lang::Object*>
class TreeSet : public Collection<T> {
public:
    std::set<T, Less<T>> data;
    TreeSet() = default;
    bool add(T e) override { return data.insert(e).second; }
    template<typename U>
    bool add(U e)
    {
        if constexpr (std::is_same<U, T>::value)
            return data.insert(e).second;
        else
            return data.insert(java::narrow<T>(e)).second;
    }
    bool remove(T e) override
    {
        auto it = data.find(e);
        if (it != data.end()) {
            data.erase(it);
            return true;
        }
        if constexpr (std::is_pointer<T>::value) {
            for (it = data.begin(); it != data.end(); ++it) {
                if (java_ptr_same(*it, e)) {
                    data.erase(it);
                    return true;
                }
            }
        }
        return false;
    }
    template<typename U, typename = std::enable_if_t<!std::is_same<typename std::decay<U>::type, T>::value>>
    bool remove(U e) { return remove(java::narrow<T>(e)); }
    void clear() override { data.clear(); }
    bool isEmpty() const override { return data.empty(); }
    int32_t size() const override { return static_cast<int32_t>(data.size()); }
    bool contains(T e) const override
    {
        if (data.find(e) != data.end())
            return true;
        if constexpr (std::is_pointer<T>::value) {
            for (auto it = data.begin(); it != data.end(); ++it) {
                if (java_ptr_same(*it, e))
                    return true;
            }
        }
        return false;
    }
    template<typename U, typename = std::enable_if_t<!std::is_same<typename std::decay<U>::type, T>::value>>
    bool contains(U e) const { return contains(java::narrow<T>(e)); }
    T first() const { return data.empty() ? T() : *data.begin(); }
    T last() const { return data.empty() ? T() : *data.rbegin(); }
    Iterator<T>* iterator() override;
    void forEach(const std::function<void(T)>& fn) override
    {
        for (auto e : data)
            fn(e);
    }
    auto begin() { return data.begin(); }
    auto end() { return data.end(); }
    auto begin() const { return data.begin(); }
    auto end() const { return data.end(); }
};

template<typename T>
class TreeSetIter : public IteratorImpl {
public:
    std::set<T, Less<T>>& data;
    typename std::set<T, Less<T>>::iterator it, ed, last;
    bool has_last = false;
    TreeSetIter(std::set<T, Less<T>>& d)
        : data(d), it(d.begin()), ed(d.end()), last(d.end())
    {
    }
    bool hasNext() override { return it != ed; }
    java::lang::ObjRef next() override
    {
        last = it;
        has_last = true;
        T v = *it;
        ++it;
        if constexpr (std::is_pointer<T>::value)
            return java::narrow<java::lang::Object*>(v);
        else if constexpr (std::is_same<T, QString>::value)
            return java::lang::ObjRef(v);
        else
            return java::lang::ObjRef();
    }
    void remove() override
    {
        if (!has_last)
            return;
        data.erase(last);
        has_last = false;
    }
};

template<typename T>
Iterator<T>* TreeSet<T>::iterator() { return new TreeSetIter<T>(data); }

template<typename T>
using Set = TreeSet<T>;
template<typename T>
using SortedSet = TreeSet<T>;

template<typename K, typename V>
class TreeMap {
public:
    std::map<K, V, Less<K>> data;
    typename std::map<K, V, Less<K>>::iterator find_it(K k)
    {
        auto it = data.find(k);
        if (it != data.end())
            return it;
        if constexpr (std::is_pointer<K>::value) {
            for (it = data.begin(); it != data.end(); ++it) {
                if (java_ptr_same(it->first, k))
                    return it;
            }
        }
        return data.end();
    }
    typename std::map<K, V, Less<K>>::const_iterator find_it(K k) const
    {
        auto it = data.find(k);
        if (it != data.end())
            return it;
        if constexpr (std::is_pointer<K>::value) {
            for (it = data.begin(); it != data.end(); ++it) {
                if (java_ptr_same(it->first, k))
                    return it;
            }
        }
        return data.end();
    }
    V get(K k)
    {
        auto it = find_it(k);
        return it == data.end() ? V() : it->second;
    }
    V put(K k, V v)
    {
        auto it = find_it(k);
        V old = it == data.end() ? V() : it->second;
        if (it != data.end())
            it->second = v;
        else
            data.insert({k, v});
        return old;
    }
    V remove(K k)
    {
        auto it = find_it(k);
        if (it == data.end())
            return V();
        V old = it->second;
        data.erase(it);
        return old;
    }
    bool containsKey(K k) const { return find_it(k) != data.end(); }
    int32_t size() const { return static_cast<int32_t>(data.size()); }
    bool isEmpty() const { return data.empty(); }
    void clear() { data.clear(); }

    // Java Map.values() is a live view: Iterator.remove() must delete the map
    // entry. A copied LinkedList made UndoableObjects.disable_redo() a no-op,
    // so cancelled traces stayed in item_list with on_the_board == false.
    class ValuesIter : public IteratorImpl {
    public:
        TreeMap* map = nullptr;
        std::vector<std::pair<K, V>> snap;
        size_t i = 0;
        bool has_last = false;
        K last{};
        explicit ValuesIter(TreeMap* m) : map(m)
        {
            if (!m)
                return;
            snap.reserve(m->data.size());
            for (auto& p : m->data)
                snap.push_back(p);
        }
        bool hasNext() override { return i < snap.size(); }
        java::lang::ObjRef next() override
        {
            last = snap[i].first;
            has_last = true;
            V v = snap[i].second;
            ++i;
            if constexpr (std::is_pointer<V>::value)
                return java::narrow<java::lang::Object*>(v);
            else if constexpr (std::is_same<V, QString>::value)
                return java::lang::ObjRef(v);
            else
                return java::lang::ObjRef();
        }
        void remove() override
        {
            if (!has_last || !map)
                return;
            map->remove(last);
            has_last = false;
        }
    };
    class Values : public Collection<V> {
    public:
        TreeMap* map = nullptr;
        explicit Values(TreeMap* m) : map(m) {}
        bool add(V) override { return false; }
        bool remove(V e) override
        {
            if (!map)
                return false;
            for (auto it = map->data.begin(); it != map->data.end(); ++it) {
                if (java_ptr_same(it->second, e)) {
                    map->data.erase(it);
                    return true;
                }
            }
            return false;
        }
        void clear() override
        {
            if (map)
                map->clear();
        }
        bool isEmpty() const override { return !map || map->isEmpty(); }
        int32_t size() const override { return map ? map->size() : 0; }
        bool contains(V e) const override
        {
            if (!map)
                return false;
            for (auto& p : map->data) {
                if (java_ptr_same(p.second, e))
                    return true;
            }
            return false;
        }
        Iterator<V>* iterator() override { return new ValuesIter(map); }
        void forEach(const std::function<void(V)>& fn) override
        {
            if (!map)
                return;
            for (auto& p : map->data)
                fn(p.second);
        }
    };
    Values* values() { return new Values(this); }
    LinkedList<K>* keySet()
    {
        auto* l = new LinkedList<K>();
        for (auto& p : data)
            l->add(p.first);
        return l;
    }
};

template<typename K, typename V>
using ConcurrentSkipListMap = TreeMap<K, V>;
template<typename K, typename V>
using ConcurrentMap = TreeMap<K, V>;
template<typename K, typename V>
using Map = TreeMap<K, V>;

class ConcurrentModificationException : public java::lang::RuntimeException {
public:
    using java::lang::RuntimeException::RuntimeException;
};

class Random {
public:
    Random() { setSeed(lang::System::nanoTime()); }
    explicit Random(int64_t s) { setSeed(s); }
    void setSeed(int64_t s)
    {
        seed = (s ^ multiplier) & mask;
    }
    int32_t nextInt() { return next(32); }
    int32_t nextInt(int32_t n)
    {
        if (n <= 0)
            return 0;
        if ((n & -n) == n)
            return static_cast<int32_t>((n * static_cast<int64_t>(next(31))) >> 31);
        int32_t bits, val;
        do
        {
            bits = next(31);
            val = bits % n;
        } while (bits - val + (n - 1) < 0);
        return val;
    }
    int64_t nextLong() { return (static_cast<int64_t>(next(32)) << 32) + next(32); }
    double nextDouble()
    {
        return ((static_cast<int64_t>(next(26)) << 27) + next(27)) * (1.0 / 9007199254740992.0);
    }
    float nextFloat() { return next(24) / 16777216.0f; }
    bool nextBoolean() { return next(1) != 0; }

private:
    int32_t next(int32_t bits)
    {
        seed = (seed * multiplier + addend) & mask;
        return static_cast<int32_t>(seed >> (48 - bits));
    }
    int64_t seed = 0;
    static constexpr int64_t multiplier = 0x5DEECE66DLL;
    static constexpr int64_t addend = 0xBLL;
    static constexpr int64_t mask = (1LL << 48) - 1;
};

class Locale {
public:
    QString lang;
    Locale() : lang("en") {}
    explicit Locale(const QString& l) : lang(l) {}
    Locale(java::lang::Object*) : lang("en") {}
    static Locale ENGLISH;
    static Locale GERMAN;
    QString getLanguage() const { return lang; }
    static Locale getDefault() { return default_locale(); }
    static void setDefault(const Locale& l) { default_locale() = l; }

private:
    static Locale& default_locale()
    {
        static Locale l;
        return l;
    }
};
inline Locale Locale::ENGLISH{"en"};
inline Locale Locale::GERMAN{"de"};

class Date {
public:
    int64_t t;
    Date() : t(lang::System::currentTimeMillis()) {}
    int64_t getTime() const { return t; }
};

class ResourceBundle {
public:
    QMap<QString, QString> map;
    static ResourceBundle getBundle(const QString& base, const Locale& loc = Locale::ENGLISH);
    QString getString(const QString& key) const { return map.value(key, key); }
    bool containsKey(const QString& key) const { return map.contains(key); }
    ResourceBundle* operator->() { return this; }
    const ResourceBundle* operator->() const { return this; }
};

class Collections {
public:
    template<typename T>
    static void sort(LinkedList<T>* l)
    {
        l->data.sort([](const T& a, const T& b) { return java_compare(a, b) < 0; });
    }
    template<typename T>
    static void shuffle(LinkedList<T>* l, Random* rnd)
    {
        // java.util.Collections.shuffle(List, Random)
        int32_t size = l->size();
        for (int32_t i = size; i > 1; --i)
        {
            int32_t j = rnd->nextInt(i);
            auto it_i = l->data.begin();
            auto it_j = l->data.begin();
            std::advance(it_i, i - 1);
            std::advance(it_j, j);
            std::iter_swap(it_i, it_j);
        }
    }
};

class Arrays {
public:
    template<typename T>
    static void fill(java::Array<T>& a, const T& v)
    {
        for (int32_t i = 0; i < a.length; ++i)
            a[i] = v;
    }
    template<typename T>
    static void fill(java::Array<T>& a, bool v)
    {
        fill(a, static_cast<T>(v));
    }
    template<typename T>
    static void fill(java::Array<T>& a, int32_t from, int32_t to, const T& v)
    {
        for (int32_t i = from; i < to; ++i)
            a[i] = v;
    }
    template<typename T>
    static void sort(java::Array<T>& a)
    {
        std::sort(a.begin(), a.end(), Less<T>{});
    }
    template<typename T>
    static void sort(java::Array<T>* a)
    {
        if (a)
            sort(*a);
    }
};

} // namespace util

template<typename T>
inline std::vector<T> iterate(util::Collection<T>* c)
{
    std::vector<T> v;
    if (!c)
        return v;
    c->forEach([&](T e) { v.push_back(e); });
    return v;
}

} // namespace java

#endif
