// cl /std:c++17 /O2 /GR- /EHs-c- /GS /Gs1048576 /Zc:threadSafeInit- /utf-8 /I. main4.cpp tinycrt.c lib/*.c lib/wasm3/*.c /link /NODEFAULTLIB /IGNORE:4210 /OPT:REF /OPT:ICF kernel32.lib user32.lib gdi32.lib comctl32.lib shell32.lib winhttp.lib ole32.lib opengl32.lib gdiplus.lib advapi32.lib shlwapi.lib
/*
 * Copyright (C) 2026 mcreatorLoginDanila also known as NotAndrey
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * License along with this program. If not, see <https://www.gnu.org/licenses/>.
 */
#define _WIN32_WINNT 0x0601
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
extern "C" {
    uintptr_t __security_cookie = 0x2B992DDFA232ULL;
    void __fastcall __security_check_cookie(uintptr_t cookie) {
        if (cookie != __security_cookie) {
            TerminateProcess(GetCurrentProcess(), 0xC0000409);
        }
    }
    void __security_init_cookie(void) {
        LARGE_INTEGER perf;
        QueryPerformanceCounter(&perf);
        uintptr_t cookie = (uintptr_t)perf.QuadPart;
        cookie ^= (uintptr_t)GetCurrentProcessId();
        cookie ^= (uintptr_t)GetCurrentThreadId();
        if (cookie == 0) cookie = 0x2B992DDFA232ULL;
        __security_cookie = cookie;
    }
    void __cdecl __report_rangecheckfailure(void) {
        TerminateProcess(GetCurrentProcess(), 0xC0000409);
    }
    EXCEPTION_DISPOSITION __cdecl __GSHandlerCheck(struct _EXCEPTION_RECORD* ExceptionRecord, void* EstablisherFrame, struct _CONTEXT* ContextRecord, struct _DISPATCHER_CONTEXT* DispatcherContext) {
        return ExceptionContinueSearch;
    }
    EXCEPTION_DISPOSITION __cdecl __GSHandlerCheck_SEH(struct _EXCEPTION_RECORD* ExceptionRecord, void* EstablisherFrame, struct _CONTEXT* ContextRecord, struct _DISPATCHER_CONTEXT* DispatcherContext) {
        return ExceptionContinueSearch;
    }
}
void* operator new(size_t size) {
    return HeapAlloc(GetProcessHeap(), 0, size ? size : 1);
}
void operator delete(void* p) noexcept {
    if (p) HeapFree(GetProcessHeap(), 0, p);
}
void* operator new[](size_t size) {
    return HeapAlloc(GetProcessHeap(), 0, size ? size : 1);
}
void operator delete[](void* p) noexcept {
    if (p) HeapFree(GetProcessHeap(), 0, p);
}
void operator delete(void* p, size_t) noexcept {
    if (p) HeapFree(GetProcessHeap(), 0, p);
}
void operator delete[](void* p, size_t) noexcept {
    if (p) HeapFree(GetProcessHeap(), 0, p);
}
#include <windowsx.h>
#include <commctrl.h>
#include <winhttp.h>
#include <shellapi.h>
#include <cmath>
extern "C" {
#include "lib/lua.h"
#include "lib/lauxlib.h"
#include "lib/lualib.h"
#pragma warning(push)
#pragma warning(disable: 4002 4003)
#include "lib/wasm3/wasm3.h"
#include "lib/wasm3/m3_env.h"
#pragma warning(pop)
}
#include "lume_plugin.h"
#include <objidl.h>
#include <wincrypt.h>
namespace Gdiplus {
    template<typename T> inline T min(T a, T b) {return a < b ? a : b;}
    template<typename T> inline T max(T a, T b) {return a > b ? a : b;}
}
#include <gdiplus.h>
#include <shlwapi.h>
#include <GL/gl.h>
template<typename T> inline T lume_abs(T v) {return v < 0 ? -v : v;}
template<typename T>
class LumeVector {
private:
    T* m_data = nullptr;
    size_t m_size = 0;
    size_t m_capacity = 0;
public:
    using iterator = T*;
    using const_iterator = const T*;
    LumeVector() : m_data(nullptr), m_size(0), m_capacity(0) {}
    explicit LumeVector(size_t count) : m_data(nullptr), m_size(0), m_capacity(0) {
        resize(count);
    }
    LumeVector(size_t count, const T& val) : m_data(nullptr), m_size(0), m_capacity(0) {
        reserve(count);
        for (size_t i = 0; i < count; ++i) new (&m_data[i]) T(val);
        m_size = count;
    }
    LumeVector(const LumeVector& other) : m_data(nullptr), m_size(0), m_capacity(0) {
        if (other.m_size > 0) {
            reserve(other.m_size);
            for (size_t i = 0; i < other.m_size; ++i) new (&m_data[i]) T(other.m_data[i]);
            m_size = other.m_size;
        }
    }
    LumeVector(LumeVector&& other) noexcept : m_data(other.m_data), m_size(other.m_size), m_capacity(other.m_capacity) {
        other.m_data = nullptr;
        other.m_size = 0;
        other.m_capacity = 0;
    }
    LumeVector& operator=(const LumeVector& other) {
        if (this != &other) {
            clear();
            if (other.m_size > 0) {
                reserve(other.m_size);
                for (size_t i = 0; i < other.m_size; ++i) new (&m_data[i]) T(other.m_data[i]);
                m_size = other.m_size;
            }
        }
        return *this;
    }
    LumeVector& operator=(LumeVector&& other) noexcept {
        if (this != &other) {
            clear();
            if (m_data) HeapFree(GetProcessHeap(), 0, m_data);
            m_data = other.m_data;
            m_size = other.m_size;
            m_capacity = other.m_capacity;
            other.m_data = nullptr;
            other.m_size = 0;
            other.m_capacity = 0;
        }
        return *this;
    }
    ~LumeVector() {
        clear();
        if (m_data) {
            HeapFree(GetProcessHeap(), 0, m_data);
            m_data = nullptr;
            m_capacity = 0;
        }
    }
    void reserve(size_t newCap) {
        if (newCap <= m_capacity) return;
        HANDLE hHeap = GetProcessHeap();
        T* newData = (T*)HeapAlloc(hHeap, 0, newCap * sizeof(T));
        if (!newData) return;
        if (m_data) {
            for (size_t i = 0; i < m_size; ++i) {
                new (&newData[i]) T(static_cast<T&&>(m_data[i]));
                m_data[i].~T();
            }
            HeapFree(hHeap, 0, m_data);
        }
        m_data = newData;
        m_capacity = newCap;
    }
    void resize(size_t newSize) {
        if (newSize > m_capacity) reserve(newSize);
        if (newSize > m_size) {
            for (size_t i = m_size; i < newSize; ++i) new (&m_data[i]) T();
        }
        else if (newSize < m_size) {
            for (size_t i = newSize; i < m_size; ++i) m_data[i].~T();
        }
        m_size = newSize;
    }
    void push_back(const T& val) {
        if (m_size == m_capacity) {
            bool isInternal = (&val >= m_data && &val < m_data + m_size);
            if (isInternal) {
                T copy = val;
                reserve(m_capacity == 0 ? 8 : m_capacity * 2);
                new (&m_data[m_size]) T(static_cast<T&&>(copy));
            } else {
                reserve(m_capacity == 0 ? 8 : m_capacity * 2);
                new (&m_data[m_size]) T(val);
            }
        }
        else {
            new (&m_data[m_size]) T(val);
        }
        m_size++;
    }
    void push_back(T&& val) {
        if (m_size == m_capacity) reserve(m_capacity == 0 ? 8 : m_capacity * 2);
        new (&m_data[m_size]) T(static_cast<T&&>(val));
        m_size++;
    }
    iterator erase(iterator it) {
        if (it >= begin() && it < end()) {
            size_t idx = it - begin();
            for (size_t i = idx; i < m_size - 1; ++i) {
                m_data[i] = static_cast<T&&>(m_data[i + 1]);
            }
            m_data[m_size - 1].~T();
            m_size--;
            return begin() + idx;
        }
        return end();
    }
    void clear() {
        for (size_t i = 0; i < m_size; ++i) m_data[i].~T();
        m_size = 0;
    }
    size_t size() const {
        return m_size;
    }
    bool empty() const {
        return m_size == 0;
    }
    size_t capacity() const {
        return m_capacity;
    }
    T* data() {
        return m_data;
    }
    const T* data() const {
        return m_data;
    }
    T& operator[](size_t idx) {
        return m_data[idx];
    }
    const T& operator[](size_t idx) const {
        return m_data[idx];
    }
    T& front() {
        return m_data[0];
    }
    T& back() {
        return m_data[m_size - 1];
    }
    iterator begin() {
        return m_data; }
    iterator end() {
        return m_data + m_size;
    }
    const_iterator begin() const {
        return m_data;
    }
    const_iterator end() const {
        return m_data + m_size;
    }
};
template<typename T1, typename T2>
struct LumePair {
    T1 first;
    T2 second;
    LumePair() = default;
    LumePair(const T1& a, const T2& b) : first(a), second(b) {}
    LumePair(T1&& a, T2&& b) : first(static_cast<T1&&>(a)), second(static_cast<T2&&>(b)) {}
};
template<typename T> struct LumeIsScalar {
    static constexpr bool value = false;
};
template<> struct LumeIsScalar<int> {
    static constexpr bool value = true; };
template<> struct LumeIsScalar<unsigned int> {
    static constexpr bool value = true;
};
template<> struct LumeIsScalar<long> {
    static constexpr bool value = true;
};
template<> struct LumeIsScalar<unsigned long> {
    static constexpr bool value = true;
};
template<> struct LumeIsScalar<long long> {
    static constexpr bool value = true;
};
template<> struct LumeIsScalar<unsigned long long> {
    static constexpr bool value = true;
};
template<> struct LumeIsScalar<short> {
    static constexpr bool value = true;
};
template<> struct LumeIsScalar<unsigned short> {
    static constexpr bool value = true;
};
template<> struct LumeIsScalar<char> {
    static constexpr bool value = true;
};
template<> struct LumeIsScalar<unsigned char> {
    static constexpr bool value = true;
};
template<typename U> struct LumeIsScalar<U*> {
    static constexpr bool value = true;
};
template<typename T>
struct LumeHasher {
    uint64_t operator()(const T& val) const {
        if constexpr (LumeIsScalar<T>::value) {
            uint64_t v = (uint64_t)val;
            v ^= v >> 30;
            v *= 0xbf58476d1ce4e5b9ULL;
            v ^= v >> 27;
            v *= 0x94d049bb133111ebULL;
            v ^= v >> 31;
            return v;
        }
        else {
            uint64_t h = 14695981039346656037ULL;
            const auto* p = val.data();
            size_t len = val.size();
            for (size_t i = 0; i < len; ++i) {
                h ^= (uint64_t)(uint8_t)p[i];
                h *= 1099511628211ULL;
            }
            return h;
        }
    }
};
template<typename K, typename V>
class LumeMap {
private:
    struct Node {
        uint8_t state = 0;
        union {
            LumePair<K, V> kv;
        };
        Node() : state(0) {}
        ~Node() {
            if (state == 1) kv.~LumePair();
        }
    };
    Node* m_nodes = nullptr;
    size_t m_capacity = 0;
    size_t m_size = 0;
    size_t m_tombstones = 0;
    void rehash(size_t newCap) {
        if (newCap < 16) newCap = 16;
        Node* oldNodes = m_nodes;
        size_t oldCap = m_capacity;
        m_capacity = newCap;
        m_nodes = new Node[m_capacity];
        m_size = 0;
        m_tombstones = 0;
        if (oldNodes) {
            size_t mask = m_capacity - 1;
            for (size_t i = 0; i < oldCap; ++i) {
                if (oldNodes[i].state == 1) {
                    uint64_t h = LumeHasher<K>{}(oldNodes[i].kv.first);
                    size_t idx = h & mask;
                    while (m_nodes[idx].state != 0) {
                        idx = (idx + 1) & mask;
                    }
                    new (&m_nodes[idx].kv) LumePair<K, V>(
                        static_cast<K&&>(oldNodes[i].kv.first),
                        static_cast<V&&>(oldNodes[i].kv.second)
                    );
                    m_nodes[idx].state = 1;
                    m_size++;
                }
            }
            delete[] oldNodes;
        }
    }
public:
    struct iterator {
        Node* m_ptr = nullptr;
        Node* m_end = nullptr;
        void advance() {
            while (m_ptr < m_end && m_ptr->state != 1) {
                m_ptr++;
            }
        }
        iterator() = default;
        iterator(Node* p, Node* e) : m_ptr(p), m_end(e) {
            advance();
        }
        LumePair<K, V>& operator*() const {
            return m_ptr->kv;
        }
        LumePair<K, V>* operator->() const {
            return &m_ptr->kv;
        }
        iterator& operator++() {
            if (m_ptr < m_end) {
                m_ptr++;
                advance();
            }
            return *this;
        }
        bool operator==(const iterator& o) const {
            return m_ptr == o.m_ptr;
        }
        bool operator!=(const iterator& o) const {
            return m_ptr != o.m_ptr;
        }
    };
    LumeMap() = default;
    LumeMap(const LumeMap& o) {
        if (o.m_size > 0) {
            rehash(o.m_capacity);
            for (size_t i = 0; i < o.m_capacity; ++i) {
                if (o.m_nodes[i].state == 1) {
                    (*this)[o.m_nodes[i].kv.first] = o.m_nodes[i].kv.second;
                }
            }
        }
    }
    LumeMap(LumeMap&& o) noexcept {
        m_nodes = o.m_nodes;
        m_capacity = o.m_capacity;
        m_size = o.m_size;
        m_tombstones = o.m_tombstones;
        o.m_nodes = nullptr;
        o.m_capacity = 0;
        o.m_size = 0;
        o.m_tombstones = 0;
    }
    LumeMap& operator=(const LumeMap& o) {
        if (this != &o) {
            clear();
            if (m_nodes) delete[] m_nodes;
            m_nodes = nullptr;
            m_capacity = 0;
            if (o.m_capacity > 0) {
                m_capacity = o.m_capacity;
                m_nodes = new Node[m_capacity];
                for (size_t i = 0; i < m_capacity; ++i) {
                    if (o.m_nodes[i].state == 1) {
                        new (&m_nodes[i].kv) LumePair<K, V>(o.m_nodes[i].kv);
                        m_nodes[i].state = 1;
                        m_size++;
                    }
                }
            }
        }
        return *this;
    }
    LumeMap& operator=(LumeMap&& o) noexcept {
        if (this != &o) {
            clear();
            if (m_nodes) delete[] m_nodes;
            m_nodes = o.m_nodes;
            m_capacity = o.m_capacity;
            m_size = o.m_size;
            m_tombstones = o.m_tombstones;
            o.m_nodes = nullptr;
            o.m_capacity = 0;
            o.m_size = 0;
            o.m_tombstones = 0;
        }
        return *this;
    }
    ~LumeMap() {
        if (m_nodes) delete[] m_nodes;
    }
    V& operator[](const K& key) {
        if (m_capacity == 0 || (m_size + m_tombstones) * 2 >= m_capacity) {
            rehash(m_capacity == 0 ? 16 : m_capacity * 2);
        }
        size_t mask = m_capacity - 1;
        uint64_t h = LumeHasher<K>{}(key);
        size_t idx = h & mask;
        int64_t firstDel = -1;
        while (true) {
            Node& n = m_nodes[idx];
            if (n.state == 0) {
                size_t ins = (firstDel != -1) ? (size_t)firstDel : idx;
                new (&m_nodes[ins].kv) LumePair<K, V>(key, V());
                if (m_nodes[ins].state == 2) m_tombstones--;
                m_nodes[ins].state = 1;
                m_size++;
                return m_nodes[ins].kv.second;
            }
            if (n.state == 1) {
                if (n.kv.first == key) return n.kv.second;
            }
            else if (n.state == 2 && firstDel == -1) {
                firstDel = (int64_t)idx;
            }
            idx = (idx + 1) & mask;
        }
    }
    iterator find(const K& key) {
        if (m_size == 0 || m_capacity == 0) return end();
        size_t mask = m_capacity - 1;
        uint64_t h = LumeHasher<K>{}(key);
        size_t idx = h & mask;
        for (size_t probe = 0; probe < m_capacity; ++probe) {
            Node& n = m_nodes[idx];
            if (n.state == 0) return end();
            if (n.state == 1 && n.kv.first == key) {
                return iterator(&m_nodes[idx], &m_nodes[m_capacity]);
            }
            idx = (idx + 1) & mask;
        }
        return end();
    }
    void erase(iterator it) {
        if (it != end() && it.m_ptr && it.m_ptr->state == 1) {
            it.m_ptr->kv.~LumePair();
            it.m_ptr->state = 2;
            m_size--;
            m_tombstones++;
        }
    }
    void erase(const K& key) {
        auto it = find(key);
        if (it != end()) erase(it);
    }
    void clear() {
        if (m_nodes) {
            for (size_t i = 0; i < m_capacity; ++i) {
                if (m_nodes[i].state == 1) {
                    m_nodes[i].kv.~LumePair();
                }
                m_nodes[i].state = 0;
            }
        }
        m_size = 0;
        m_tombstones = 0;
    }
    size_t size() const {
        return m_size;
    }
    bool empty() const {
        return m_size == 0;
    }
    iterator begin() {
        if (!m_nodes || m_size == 0) return end();
        return iterator(&m_nodes[0], &m_nodes[m_capacity]);
    }
    iterator end() {
        if (!m_nodes) return iterator(nullptr, nullptr);
        return iterator(&m_nodes[m_capacity], &m_nodes[m_capacity]);
    }

    iterator begin() const {
        if (!m_nodes || m_size == 0) return end();
        return iterator(&m_nodes[0], &m_nodes[m_capacity]);
    }

    iterator end() const {
        if (!m_nodes) return iterator(nullptr, nullptr);
        return iterator(&m_nodes[m_capacity], &m_nodes[m_capacity]);
    }
};
template<typename Iter, typename Compare>
void LumeStableSort(Iter first, Iter last, Compare comp) {
    if (first == last) return;
    for (Iter i = first + 1; i != last; ++i) {
        auto val = *i;
        Iter j = i;
        while (j > first && comp(val, *(j - 1))) {
            *j = *(j - 1);
            --j;
        }
        *j = val;
    }
}
template<typename T>
class LumeBasicString {
private:
    static constexpr size_t SSO_CAP = 15;
    T* m_data = nullptr;
    size_t m_size = 0;
    size_t m_capacity = 0;
    T m_sso[SSO_CAP + 1];
    void grow(size_t minCap) {
        size_t newCap = m_capacity == 0 ? (SSO_CAP * 2) : (m_capacity * 2);
        if (newCap < minCap) newCap = minCap;
        if (newCap <= SSO_CAP) return;
        HANDLE hHeap = GetProcessHeap();
        T* newData = (T*)HeapAlloc(hHeap, 0, (newCap + 1) * sizeof(T));
        if (m_size > 0 && m_data) {
            for (size_t i = 0; i < m_size; ++i) newData[i] = m_data[i];
        }
        newData[m_size] = 0;
        if (m_data && m_data != m_sso) {
            HeapFree(hHeap, 0, m_data);
        }
        m_data = newData;
        m_capacity = newCap;
    }
public:
    static const size_t npos = (size_t)-1;
    using iterator = T*;
    using const_iterator = const T*;
    LumeBasicString() {
        m_data = m_sso;
        m_sso[0] = 0;
        m_size = 0;
        m_capacity = SSO_CAP;
    }
    LumeBasicString(const T* str) {
        m_data = m_sso;
        m_sso[0] = 0;
        m_size = 0;
        m_capacity = SSO_CAP;
        if (str) {
            size_t len = 0;
            while (str[len]) len++;
            if (len > 0) append(str, len);
        }
    }
    LumeBasicString(const T* str, size_t len) {
        m_data = m_sso;
        m_sso[0] = 0;
        m_size = 0;
        m_capacity = SSO_CAP;
        if (str && len > 0) append(str, len);
    }
    LumeBasicString(size_t count, T ch) {
        m_data = m_sso;
        m_sso[0] = 0;
        m_size = 0;
        m_capacity = SSO_CAP;
        if (count > SSO_CAP) grow(count);
        for (size_t i = 0; i < count; ++i) m_data[i] = ch;
        m_size = count;
        m_data[m_size] = 0;
    }
    LumeBasicString(const LumeBasicString& o) {
        m_data = m_sso;
        m_sso[0] = 0;
        m_size = 0;
        m_capacity = SSO_CAP;
        if (o.m_size > 0) append(o.m_data, o.m_size);
    }
    LumeBasicString(LumeBasicString&& o) noexcept {
        if (o.m_data == o.m_sso) {
            m_data = m_sso;
            m_capacity = SSO_CAP;
            m_size = o.m_size;
            for (size_t i = 0; i <= m_size; ++i) m_sso[i] = o.m_sso[i];
        }
        else {
            m_data = o.m_data;
            m_size = o.m_size;
            m_capacity = o.m_capacity;
        }
        o.m_data = o.m_sso;
        o.m_sso[0] = 0;
        o.m_size = 0;
        o.m_capacity = SSO_CAP;
    }
    ~LumeBasicString() {
        if (m_data && m_data != m_sso) {
            HeapFree(GetProcessHeap(), 0, m_data);
        }
    }
    LumeBasicString& operator=(const LumeBasicString& o) {
        if (this != &o) {
            clear();
            append(o.m_data, o.m_size);
        }
        return *this;
    }
    LumeBasicString& operator=(LumeBasicString&& o) noexcept {
        if (this != &o) {
            if (m_data && m_data != m_sso) {
                HeapFree(GetProcessHeap(), 0, m_data);
            }
            if (o.m_data == o.m_sso) {
                m_data = m_sso;
                m_capacity = SSO_CAP;
                m_size = o.m_size;
                for (size_t i = 0; i <= m_size; ++i) m_sso[i] = o.m_sso[i];
            }
            else {
                m_data = o.m_data;
                m_size = o.m_size;
                m_capacity = o.m_capacity;
            }
            o.m_data = o.m_sso;
            o.m_sso[0] = 0;
            o.m_size = 0;
            o.m_capacity = SSO_CAP;
        }
        return *this;
    }
    LumeBasicString& operator=(const T* str) {
        clear();
        if (str) {
            size_t len = 0;
            while (str[len]) len++;
            if (len > 0) append(str, len);
        }
        return *this;
    }
    void append(const T* str, size_t len) {
        if (len == 0 || !str) return;
        if (m_size + len > m_capacity) {
            bool isInternal = (m_data && str >= m_data && str < m_data + m_size);
            size_t offset = isInternal ? (size_t)(str - m_data) : 0;
            grow(m_size + len);
            if (isInternal) {
                str = m_data + offset;
            }
        }
        for (size_t i = 0; i < len; ++i) m_data[m_size + i] = str[i];
        m_size += len;
        m_data[m_size] = 0;
    }
    LumeBasicString& operator+=(const LumeBasicString& o) {
        append(o.m_data, o.size());
        return *this;
    }
    LumeBasicString& operator+=(const T* str) {
        size_t len = 0; while (str && str[len]) len++;
        append(str, len); return *this;
    }
    LumeBasicString& operator+=(T ch) {
        append(&ch, 1);
        return *this;
    }
    friend LumeBasicString operator+(const LumeBasicString& lhs, const LumeBasicString& rhs) {
        LumeBasicString res = lhs;
        res += rhs;
        return res;
    }
    friend LumeBasicString operator+(const LumeBasicString& lhs, const T* rhs) {
        LumeBasicString res = lhs;
        res += rhs;
        return res;
    }
    friend LumeBasicString operator+(const T* lhs, const LumeBasicString& rhs) {
        LumeBasicString res(lhs);
        res += rhs;
        return res;
    }
    friend LumeBasicString operator+(const LumeBasicString& lhs, T rhs) {
        LumeBasicString res = lhs;
        res += rhs;
        return res;
    }
    bool operator==(const LumeBasicString& o) const {
        if (m_size != o.m_size) return false;
        if (!m_data || !o.m_data) return m_size == o.m_size;
        for (size_t i = 0; i < m_size; ++i) if (m_data[i] != o.m_data[i]) return false;
        return true;
    }
    bool operator==(const T* str) const {
        size_t i = 0;
        if (!m_data) return str == nullptr || str[0] == 0;
        while (i < m_size && str[i]) {
            if (m_data[i] != str[i]) return false;
            i++;
        }
        return i == m_size && str[i] == 0;
    }
    bool operator!=(const LumeBasicString& o) const {
        return !(*this == o);
    }
    bool operator!=(const T* str) const {
        return !(*this == str);
    }
    friend bool operator==(const T* lhs, const LumeBasicString& rhs) {
        return rhs == lhs;
    }
    friend bool operator!=(const T* lhs, const LumeBasicString& rhs) {
        return rhs != lhs;
    }
    bool operator<(const LumeBasicString& o) const {
        size_t minLen = m_size < o.m_size ? m_size : o.m_size;
        for (size_t i = 0; i < minLen; ++i) {
            if (m_data[i] < o.m_data[i]) return true;
            if (m_data[i] > o.m_data[i]) return false;
        }
        return m_size < o.m_size;
    }
    const T* c_str() const {
        return m_data ? m_data : (const T*)"\0\0";
    }
    T* data() {
        return m_data;
    }
    const T* data() const {
        return m_data;
    }
    size_t size() const {
        return m_size;
    }
    size_t length() const {
        return m_size;
    }
    bool empty() const {
        return m_size == 0;
    }
    size_t capacity() const {
        return m_capacity;
    }
    iterator begin() {
        return m_data;
    }
    iterator end() {
        return m_data + m_size;
    }
    const_iterator begin() const {
        return m_data;
    }
    const_iterator end() const {
        return m_data + m_size;
    }
    size_t rfind(const T* str, size_t pos = npos) const {
        size_t len = 0; while (str && str[len]) len++;
        if (len == 0) return pos < m_size ? pos : m_size;
        if (m_size < len || !m_data) return npos;
        size_t start = (pos < m_size - len) ? pos : m_size - len;
        for (size_t i = start + 1; i > 0; --i) {
            bool match = true;
            for (size_t j = 0; j < len; ++j) {
                if (m_data[i - 1 + j] != str[j]) {
                    match = false;
                    break;
                }
            }
            if (match) return i - 1;
        }
        return npos;
    }
    size_t find_last_of(T ch) const {
        if (!m_data) return npos;
        for (size_t i = m_size; i > 0; --i) if (m_data[i - 1] == ch) return i - 1;
        return npos;
    }
    iterator erase(iterator it) {
        if (m_data && it >= m_data && it < m_data + m_size) {
            size_t p = it - m_data;
            erase(p, 1);
            return m_data + p;
        }
        return end();
    }
    void clear() {
        m_size = 0;
        if (m_data) m_data[0] = 0;
    }
    void resize(size_t n) {
        if (n > m_capacity) grow(n);
        if (n > m_size && m_data) {
            for (size_t i = m_size; i < n; ++i) m_data[i] = 0;
        }
        m_size = n;
        if (m_data) m_data[m_size] = 0;
    }
    void reserve(size_t n) {
        if (n > m_capacity) grow(n);
    }
    T& operator[](size_t i) {
        return m_data[i];
    }
    const T& operator[](size_t i) const {
        return m_data[i];
    }
    T& front() {
        return m_data[0];
    }
    T& back() {
        return m_data[m_size - 1];
    }
    void push_back(T ch) {
        append(&ch, 1);
    }
    void pop_back() {
        if (m_size > 0 && m_data) {
            m_size--;
            m_data[m_size] = 0;
        }
    }
    LumeBasicString substr(size_t pos = 0, size_t count = npos) const {
        if (pos >= m_size || !m_data) return LumeBasicString();
        size_t len = m_size - pos;
        if (count < len) len = count;
        return LumeBasicString(m_data + pos, len);
    }
    size_t find(T ch, size_t pos = 0) const {
        if (!m_data) return npos;
        for (size_t i = pos; i < m_size; ++i) if (m_data[i] == ch) return i;
        return npos;
    }
    size_t find(const LumeBasicString& str, size_t pos = 0) const {
        return find(str.c_str(), pos);
    }
    size_t find(const T* str, size_t pos = 0) const {
        size_t len = 0; while (str && str[len]) len++;
        if (len == 0) return pos <= m_size ? pos : npos;
        if (pos + len > m_size || !m_data) return npos;
        for (size_t i = pos; i <= m_size - len; ++i) {
            bool match = true;
            for (size_t j = 0; j < len; ++j) {
                if (m_data[i + j] != str[j]) {
                    match = false;
                    break;
                }
            }
            if (match) return i;
        }
        return npos;
    }
    size_t find_last_of(const T* chars) const {
        if (!m_data || !chars) return npos;
        for (size_t i = m_size; i > 0; --i) {
            size_t j = 0;
            while (chars[j]) {
                if (m_data[i - 1] == chars[j]) return i - 1;
                j++;
            }
        }
        return npos;
    }
    void insert(size_t pos, const LumeBasicString& str) {
        if (pos > m_size) pos = m_size;
        size_t len = str.size();
        if (len == 0) return;
        if (m_size + len > m_capacity) grow(m_size + len);
        if (!m_data) return;
        for (size_t i = m_size; i > pos; --i) m_data[i + len - 1] = m_data[i - 1];
        for (size_t i = 0; i < len; ++i) m_data[pos + i] = str[i];
        m_size += len;
        m_data[m_size] = 0;
    }
    void insert(size_t pos, const T* str) {
        size_t len = 0; while (str && str[len]) len++;
        if (len > 0) insert(pos, LumeBasicString(str, len));
    }
    void erase(size_t pos = 0, size_t count = npos) {
        if (pos >= m_size || !m_data) return;
        if (count > m_size - pos) count = m_size - pos;
        for (size_t i = pos + count; i < m_size; ++i) m_data[i - count] = m_data[i];
        m_size -= count;
        m_data[m_size] = 0;
    }
    void remove_char(T ch) {
        if (!m_data) return;
        size_t write_idx = 0;
        for (size_t i = 0; i < m_size; ++i) {
            if (m_data[i] != ch) m_data[write_idx++] = m_data[i];
        }
        m_size = write_idx;
        m_data[m_size] = 0;
    }
};
struct LumeMutex {
    SRWLOCK lock = SRWLOCK_INIT;
    void lock_mutex() {AcquireSRWLockExclusive(&lock);}
    void unlock_mutex() {ReleaseSRWLockExclusive(&lock);}
};
template<typename Mutex>
struct LumeLockGuard {
    Mutex& m;
    LumeLockGuard(Mutex& mut) : m(mut) {m.lock_mutex();}
    ~LumeLockGuard() {m.unlock_mutex();}
};
template<typename T>
class LumeSharedPtr {
private:
    struct ControlBlock {
        T* ptr;
        volatile LONG ref_count;
    };
    ControlBlock* cb;
    void add_ref() {
        if (cb) InterlockedIncrement(&cb->ref_count);
    }
    void release() {
        if (cb) {
            if (InterlockedDecrement(&cb->ref_count) == 0) {
                if (cb->ptr) delete cb->ptr;
                HeapFree(GetProcessHeap(), 0, cb);
            }
        }
    }
public:
    LumeSharedPtr() : cb(nullptr) {}
    LumeSharedPtr(std::nullptr_t) : cb(nullptr) {}
    explicit LumeSharedPtr(T* p) {
        if (p) {
            cb = (ControlBlock*)HeapAlloc(GetProcessHeap(), 0, sizeof(ControlBlock));
            cb->ptr = p;
            cb->ref_count = 1;
        }
        else {
            cb = nullptr;
        }
    }
    LumeSharedPtr(const LumeSharedPtr& o) : cb(o.cb) {add_ref();}
    LumeSharedPtr(LumeSharedPtr&& o) noexcept : cb(o.cb) {o.cb = nullptr;}
    ~LumeSharedPtr() {release();}
    LumeSharedPtr& operator=(const LumeSharedPtr& o) {
        if (this != &o) {
            release();
            cb = o.cb;
            add_ref();
        }
        return *this;
    }
    LumeSharedPtr& operator=(LumeSharedPtr&& o) noexcept {
        if (this != &o) {
            release();
            cb = o.cb;
            o.cb = nullptr;
        }
        return *this;
    }
    LumeSharedPtr& operator=(std::nullptr_t) {
        reset();
        return *this;
    }
    T* get() const {return cb ? cb->ptr : nullptr;}
    T* operator->() const {return get();}
    T& operator*() const {return *get();}
    explicit operator bool() const {return get() != nullptr;}
    void reset() {release(); cb = nullptr;}
};
template<typename T, typename... Args>
LumeSharedPtr<T> lume_make_shared(Args&&... args) {
    T* ptr = new T(static_cast<Args&&>(args)...);
    return LumeSharedPtr<T>(ptr);
}
static volatile LONG g_isShuttingDown = 0;
class LumeThread {
private:
    HANDLE m_handle = nullptr;
    template <typename F>
    struct ThreadData {F func;};
    template <typename F>
    static DWORD WINAPI ThreadProc(LPVOID lpParam) {
        auto* data = static_cast<ThreadData<F>*>(lpParam);
        if (InterlockedCompareExchange(&g_isShuttingDown, 0, 0) == 0) {
            data->func();
        }
        data->~ThreadData();
        HeapFree(GetProcessHeap(), 0, data);
        return 0;
    }
public:
    LumeThread() = default;
    template <typename F>
    explicit LumeThread(F&& f) {
        HANDLE hHeap = GetProcessHeap();
        auto* data = (ThreadData<F>*)HeapAlloc(hHeap, 0, sizeof(ThreadData<F>));
        if (data) {
            new (data) ThreadData<F>{static_cast<F&&>(f)};
            m_handle = CreateThread(nullptr, 0, ThreadProc<F>, data, 0, nullptr);
            if (!m_handle) {
                data->~ThreadData();
                HeapFree(hHeap, 0, data);
            }
        }
    }
    ~LumeThread() {detach();}
    LumeThread(const LumeThread&) = delete;
    LumeThread& operator=(const LumeThread&) = delete;
    LumeThread(LumeThread&& other) noexcept : m_handle(other.m_handle) {
        other.m_handle = nullptr;
    }
    LumeThread& operator=(LumeThread&& other) noexcept {
        if (this != &other) {
            detach();
            m_handle = other.m_handle;
            other.m_handle = nullptr;
        }
        return *this;
    }
    bool joinable() const {return m_handle != nullptr;}
    void join() {
        if (m_handle) {
            WaitForSingleObject(m_handle, INFINITE);
            CloseHandle(m_handle);
            m_handle = nullptr;
        }
    }
    void detach() {
        if (m_handle) {
            CloseHandle(m_handle);
            m_handle = nullptr;
        }
    }
    template <typename F>
    static void RunAsync(F&& f) {
        HANDLE hHeap = GetProcessHeap();
        auto* data = (ThreadData<F>*)HeapAlloc(hHeap, 0, sizeof(ThreadData<F>));
        if (data) {
            new (data) ThreadData<F>{static_cast<F&&>(f)};
            if (!QueueUserWorkItem(ThreadProc<F>, data, WT_EXECUTEDEFAULT)) {
                data->~ThreadData();
                HeapFree(hHeap, 0, data);
            }
        }
    }
};
template<typename T> T lume_min(T a, T b) {return a < b ? a : b;}
template<typename T> T lume_max(T a, T b) {return a > b ? a : b;}
struct LumeAction {
    void (*fn)(void* ctx) = nullptr;
    void* ctx = nullptr;
    LumeAction() = default;
    LumeAction(void (*f)(void*), void* c = nullptr) : fn(f), ctx(c) {}
    void operator()() const {
        if (fn) fn(ctx);
    }
    explicit operator bool() const {
        return fn != nullptr;
    }
};
using LumeString = LumeBasicString<char>;
void consoleLog(const char* text);
void consoleLog(const LumeString& text);
void openConsoleWindow();
using LumeWString = LumeBasicString<wchar_t>;
inline LumeString lume_to_string(int val) {
    char buf[32];
    wsprintfA(buf, "%d", val);
    return LumeString(buf);
}
inline LumeString lume_to_string(unsigned int val) {
    char buf[32];
    wsprintfA(buf, "%u", val);
    return LumeString(buf);
}
inline LumeString lume_to_string(uint64_t val) {
    char buf[64];
    wsprintfA(buf, "%I64u", val);
    return LumeString(buf);
}
LumeWString utf8_to_wstring(const char* str, int len = -1) {
    if (!str || str[0] == '\0' || len == 0) return L"";
    if (len < 0) {
        len = 0;
        while (str[len]) len++;
    }
    int safeSize = (int)(len > 0x7FFFFFFF ? 0x7FFFFFFF : len);
    if (safeSize < 1024) {
        wchar_t buf[1024];
        int wlen = MultiByteToWideChar(CP_UTF8, 0, str, safeSize, buf, 1023);
        buf[wlen] = L'\0';
        return LumeWString(buf, wlen);
    }
    int size_needed = MultiByteToWideChar(CP_UTF8, 0, str, safeSize, NULL, 0);
    LumeWString wstrTo(size_needed, 0);
    MultiByteToWideChar(CP_UTF8, 0, str, safeSize, &wstrTo[0], size_needed);
    return wstrTo;
}
inline LumeWString utf8_to_wstring(const LumeString& str) {
    return utf8_to_wstring(str.data(), (int)str.size());
}
LumeString wstring_to_utf8(const LumeWString& wstr) {
    if (wstr.empty()) return "";
    int size = WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), NULL, 0, NULL, NULL);
    LumeString res(size, 0);
    WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), &res[0], size, NULL, NULL);
    return res;
}
LumeString fastReadFile(const char* path) {
    if (!path || !*path) return "";
    wchar_t wpath[MAX_PATH];
    MultiByteToWideChar(CP_UTF8, 0, path, -1, wpath, MAX_PATH);
    HANDLE hFile = CreateFileW(wpath, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE) return "";
    DWORD size = GetFileSize(hFile, NULL);
    if (size == 0 || size == INVALID_FILE_SIZE) {
        CloseHandle(hFile);
        return "";
    }
    LumeString res;
    res.resize(size);
    DWORD bytesRead = 0;
    ReadFile(hFile, res.data(), size, &bytesRead, NULL);
    CloseHandle(hFile);
    return res;
}
inline LumeString fastReadFile(const LumeString& path) {
    return fastReadFile(path.c_str());
}
int DrawTextU(HDC hdc, const char* str, int len, RECT* lprc, UINT format) {
    wchar_t buf[4096];
    int wlen = MultiByteToWideChar(CP_UTF8, 0, str, len, buf, 4095);
    buf[wlen] = L'\0';
    return DrawTextW(hdc, buf, wlen, lprc, format);
}
BOOL GetTextExtentPoint32U(HDC hdc, const char* str, int len, LPSIZE psizl) {
    wchar_t buf[4096];
    int wlen = MultiByteToWideChar(CP_UTF8, 0, str, len, buf, 4095);
    buf[wlen] = L'\0';
    return GetTextExtentPoint32W(hdc, buf, wlen, psizl);
}
BOOL TextOutU(HDC hdc, int x, int y, const char* str, int len) {
    wchar_t buf[4096];
    int wlen = MultiByteToWideChar(CP_UTF8, 0, str, len, buf, 4095);
    buf[wlen] = L'\0';
    return TextOutW(hdc, x, y, buf, wlen);
}
BOOL SetWindowTextU(HWND hwnd, const char* str) {
    wchar_t buf[4096];
    int wlen = MultiByteToWideChar(CP_UTF8, 0, str, -1, buf, 4095);
    if (wlen == 0) {wlen = 4095;}
    buf[wlen] = L'\0';
    return SetWindowTextW(hwnd, buf);
}
int MessageBoxU(HWND hWnd, const char* text, const char* caption, UINT type) {
    wchar_t wtext[2048]; MultiByteToWideChar(CP_UTF8, 0, text ? text : "", -1, wtext, 2048);
    wchar_t wcap[512]; MultiByteToWideChar(CP_UTF8, 0, caption ? caption : "", -1, wcap, 512);
    return MessageBoxW(hWnd, wtext, wcap, type);
}
typedef HGLRC(WINAPI* PFN_wglCreateContext)(HDC);
typedef BOOL(WINAPI* PFN_wglMakeCurrent)(HDC, HGLRC);
typedef BOOL(WINAPI* PFN_wglDeleteContext)(HGLRC);
static double g_perfFreqInv = 0.0;
static LARGE_INTEGER g_perfStart = {};
void initHighResTimer() {
    LARGE_INTEGER freq;
    QueryPerformanceFrequency(&freq);
    g_perfFreqInv = 1.0 / (double)freq.QuadPart;
    QueryPerformanceCounter(&g_perfStart);
}
double getHighResTime() {
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    return (double)(now.QuadPart - g_perfStart.QuadPart) * g_perfFreqInv;
}
#define GL_ARRAY_BUFFER 0x8892
#define GL_ELEMENT_ARRAY_BUFFER 0x8893
#define GL_STATIC_DRAW 0x88E4
#define GL_DYNAMIC_DRAW 0x88E8
#define GL_FRAGMENT_SHADER 0x8B30
#define GL_VERTEX_SHADER 0x8B31
#define GL_COMPILE_STATUS 0x8B81
#define GL_LINK_STATUS 0x8B82
#define GL_INFO_LOG_LENGTH 0x8B84
#define WGL_CONTEXT_MAJOR_VERSION_ARB 0x2091
#define WGL_CONTEXT_MINOR_VERSION_ARB 0x2092
#define WGL_CONTEXT_PROFILE_MASK_ARB 0x9126
#define WGL_CONTEXT_CORE_PROFILE_BIT_ARB 0x00000001
#define WGL_CONTEXT_COMPATIBILITY_PROFILE_BIT_ARB 0x00000002
typedef char GLchar;
typedef ptrdiff_t GLsizeiptr;
typedef ptrdiff_t GLintptr;
typedef void (APIENTRY* PFNGLGENVERTEXARRAYSPROC)(GLsizei n, GLuint* arrays);
typedef void (APIENTRY* PFNGLBINDVERTEXARRAYPROC)(GLuint array);
typedef void (APIENTRY* PFNGLDELETEVERTEXARRAYSPROC)(GLsizei n, const GLuint* arrays);
typedef void (APIENTRY* PFNGLGENBUFFERSPROC)(GLsizei n, GLuint* buffers);
typedef void (APIENTRY* PFNGLBINDBUFFERPROC)(GLenum target, GLuint buffer);
typedef void (APIENTRY* PFNGLBUFFERDATAPROC)(GLenum target, GLsizeiptr size, const void* data, GLenum usage);
typedef void (APIENTRY* PFNGLBUFFERSUBDATAPROC)(GLenum target, GLintptr offset, GLsizeiptr size, const void* data);
typedef void (APIENTRY* PFNGLDELETEBUFFERSPROC)(GLsizei n, const GLuint* buffers);
typedef void (APIENTRY* PFNGLENABLEVERTEXATTRIBARRAYPROC)(GLuint index);
typedef void (APIENTRY* PFNGLDISABLEVERTEXATTRIBARRAYPROC)(GLuint index);
typedef void (APIENTRY* PFNGLVERTEXATTRIBPOINTERPROC)(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const void* pointer);
typedef GLuint(APIENTRY* PFNGLCREATESHADERPROC)(GLenum type);
typedef void (APIENTRY* PFNGLSHADERSOURCEPROC)(GLuint shader, GLsizei count, const GLchar* const* string, const GLint* length);
typedef void (APIENTRY* PFNGLCOMPILESHADERPROC)(GLuint shader);
typedef void (APIENTRY* PFNGLGETSHADERIVPROC)(GLuint shader, GLenum pname, GLint* params);
typedef void (APIENTRY* PFNGLGETSHADERINFOLOGPROC)(GLuint shader, GLsizei bufSize, GLsizei* length, GLchar* infoLog);
typedef void (APIENTRY* PFNGLDELETESHADERPROC)(GLuint shader);
typedef GLuint(APIENTRY* PFNGLCREATEPROGRAMPROC)(void);
typedef void (APIENTRY* PFNGLATTACHSHADERPROC)(GLuint program, GLuint shader);
typedef void (APIENTRY* PFNGLLINKPROGRAMPROC)(GLuint program);
typedef void (APIENTRY* PFNGLGETPROGRAMIVPROC)(GLuint program, GLenum pname, GLint* params);
typedef void (APIENTRY* PFNGLGETPROGRAMINFOLOGPROC)(GLuint program, GLsizei bufSize, GLsizei* length, GLchar* infoLog);
typedef void (APIENTRY* PFNGLUSEPROGRAMPROC)(GLuint program);
typedef void (APIENTRY* PFNGLDELETEPROGRAMPROC)(GLuint program);
typedef GLint(APIENTRY* PFNGLGETUNIFORMLOCATIONPROC)(GLuint program, const GLchar* name);
typedef void (APIENTRY* PFNGLUNIFORM1FPROC)(GLint location, GLfloat v0);
typedef void (APIENTRY* PFNGLUNIFORM2FPROC)(GLint location, GLfloat v0, GLfloat v1);
typedef void (APIENTRY* PFNGLUNIFORM3FPROC)(GLint location, GLfloat v0, GLfloat v1, GLfloat v2);
typedef void (APIENTRY* PFNGLUNIFORM4FPROC)(GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3);
typedef void (APIENTRY* PFNGLUNIFORM1IPROC)(GLint location, GLint v0);
typedef void (APIENTRY* PFNGLUNIFORMMATRIX4FVPROC)(GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
typedef void (APIENTRY* PFNGLACTIVETEXTUREPROC)(GLenum texture);
typedef void (APIENTRY* PFNGLGENERATEMIPMAPPROC)(GLenum target);
typedef HGLRC(WINAPI* PFNWGLCREATECONTEXTATTRIBSARBPROC)(HDC hDC, HGLRC hShareContext, const int* attribList);
#define DEF_GL_FUNC(type, name) type name = nullptr
DEF_GL_FUNC(PFNGLGENVERTEXARRAYSPROC, glGenVertexArrays);
DEF_GL_FUNC(PFNGLBINDVERTEXARRAYPROC, glBindVertexArray);
DEF_GL_FUNC(PFNGLDELETEVERTEXARRAYSPROC, glDeleteVertexArrays);
DEF_GL_FUNC(PFNGLGENBUFFERSPROC, glGenBuffers);
DEF_GL_FUNC(PFNGLBINDBUFFERPROC, glBindBuffer);
DEF_GL_FUNC(PFNGLBUFFERDATAPROC, glBufferData);
DEF_GL_FUNC(PFNGLBUFFERSUBDATAPROC, glBufferSubData);
DEF_GL_FUNC(PFNGLDELETEBUFFERSPROC, glDeleteBuffers);
DEF_GL_FUNC(PFNGLENABLEVERTEXATTRIBARRAYPROC, glEnableVertexAttribArray);
DEF_GL_FUNC(PFNGLDISABLEVERTEXATTRIBARRAYPROC, glDisableVertexAttribArray);
DEF_GL_FUNC(PFNGLVERTEXATTRIBPOINTERPROC, glVertexAttribPointer);
DEF_GL_FUNC(PFNGLCREATESHADERPROC, glCreateShader);
DEF_GL_FUNC(PFNGLSHADERSOURCEPROC, glShaderSource);
DEF_GL_FUNC(PFNGLCOMPILESHADERPROC, glCompileShader);
DEF_GL_FUNC(PFNGLGETSHADERIVPROC, glGetShaderiv);
DEF_GL_FUNC(PFNGLGETSHADERINFOLOGPROC, glGetShaderInfoLog);
DEF_GL_FUNC(PFNGLDELETESHADERPROC, glDeleteShader);
DEF_GL_FUNC(PFNGLCREATEPROGRAMPROC, glCreateProgram);
DEF_GL_FUNC(PFNGLATTACHSHADERPROC, glAttachShader);
DEF_GL_FUNC(PFNGLLINKPROGRAMPROC, glLinkProgram);
DEF_GL_FUNC(PFNGLGETPROGRAMIVPROC, glGetProgramiv);
DEF_GL_FUNC(PFNGLGETPROGRAMINFOLOGPROC, glGetProgramInfoLog);
DEF_GL_FUNC(PFNGLUSEPROGRAMPROC, glUseProgram);
DEF_GL_FUNC(PFNGLDELETEPROGRAMPROC, glDeleteProgram);
DEF_GL_FUNC(PFNGLGETUNIFORMLOCATIONPROC, glGetUniformLocation);
DEF_GL_FUNC(PFNGLUNIFORM1FPROC, glUniform1f);
DEF_GL_FUNC(PFNGLUNIFORM2FPROC, glUniform2f);
DEF_GL_FUNC(PFNGLUNIFORM3FPROC, glUniform3f);
DEF_GL_FUNC(PFNGLUNIFORM4FPROC, glUniform4f);
DEF_GL_FUNC(PFNGLUNIFORM1IPROC, glUniform1i);
DEF_GL_FUNC(PFNGLUNIFORMMATRIX4FVPROC, glUniformMatrix4fv);
DEF_GL_FUNC(PFNGLACTIVETEXTUREPROC, glActiveTexture);
DEF_GL_FUNC(PFNGLGENERATEMIPMAPPROC, glGenerateMipmap);
DEF_GL_FUNC(PFNWGLCREATECONTEXTATTRIBSARBPROC, wglCreateContextAttribsARB);
#define GL_FRAMEBUFFER 0x8D40
#define GL_RENDERBUFFER 0x8D41
#define GL_COLOR_ATTACHMENT0 0x8CE0
#define GL_DEPTH_ATTACHMENT 0x8D00
#define GL_DEPTH_COMPONENT24 0x81A6
#define GL_FRAMEBUFFER_COMPLETE 0x8CD5
#define GL_BACK 0x0405
#define GL_FRONT 0x0404
#define GL_FRONT_AND_BACK 0x0408
#define GL_CCW 0x0901
#define GL_CW 0x0900
#define GL_LESS 0x0201
#define GL_LEQUAL 0x0203
#define GL_ALWAYS 0x0207
#define GL_LINE 0x1B01
#define GL_FILL 0x1B02
#define GL_SCISSOR_TEST 0x0C11
typedef void (APIENTRY* PFNGLGENFRAMEBUFFERSPROC)(GLsizei n, GLuint* framebuffers);
typedef void (APIENTRY* PFNGLBINDFRAMEBUFFERPROC)(GLenum target, GLuint framebuffer);
typedef void (APIENTRY* PFNGLDELETEFRAMEBUFFERSPROC)(GLsizei n, const GLuint* framebuffers);
typedef void (APIENTRY* PFNGLFRAMEBUFFERTEXTURE2DPROC)(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level);
typedef GLenum(APIENTRY* PFNGLCHECKFRAMEBUFFERSTATUSPROC)(GLenum target);
typedef void (APIENTRY* PFNGLGENRENDERBUFFERSPROC)(GLsizei n, GLuint* renderbuffers);
typedef void (APIENTRY* PFNGLBINDRENDERBUFFERPROC)(GLenum target, GLuint renderbuffer);
typedef void (APIENTRY* PFNGLRENDERBUFFERSTORAGEPROC)(GLenum target, GLenum internalformat, GLsizei width, GLsizei height);
typedef void (APIENTRY* PFNGLFRAMEBUFFERRENDERBUFFERPROC)(GLenum target, GLenum attachment, GLenum renderbuffertarget, GLuint renderbuffer);
typedef void (APIENTRY* PFNGLDELETERENDERBUFFERSPROC)(GLsizei n, const GLuint* renderbuffers);
typedef void (APIENTRY* PFNGLDRAWARRAYSINSTANCEDPROC)(GLenum mode, GLint first, GLsizei count, GLsizei instancecount);
typedef void (APIENTRY* PFNGLDRAWELEMENTSINSTANCEDPROC)(GLenum mode, GLsizei count, GLenum type, const void* indices, GLsizei instancecount);
typedef void (APIENTRY* PFNGLVERTEXATTRIBDIVISORPROC)(GLuint index, GLuint divisor);
DEF_GL_FUNC(PFNGLGENFRAMEBUFFERSPROC, glGenFramebuffers);
DEF_GL_FUNC(PFNGLBINDFRAMEBUFFERPROC, glBindFramebuffer);
DEF_GL_FUNC(PFNGLDELETEFRAMEBUFFERSPROC, glDeleteFramebuffers);
DEF_GL_FUNC(PFNGLFRAMEBUFFERTEXTURE2DPROC, glFramebufferTexture2D);
DEF_GL_FUNC(PFNGLCHECKFRAMEBUFFERSTATUSPROC, glCheckFramebufferStatus);
DEF_GL_FUNC(PFNGLGENRENDERBUFFERSPROC, glGenRenderbuffers);
DEF_GL_FUNC(PFNGLBINDRENDERBUFFERPROC, glBindRenderbuffer);
DEF_GL_FUNC(PFNGLRENDERBUFFERSTORAGEPROC, glRenderbufferStorage);
DEF_GL_FUNC(PFNGLFRAMEBUFFERRENDERBUFFERPROC, glFramebufferRenderbuffer);
DEF_GL_FUNC(PFNGLDELETERENDERBUFFERSPROC, glDeleteRenderbuffers);
DEF_GL_FUNC(PFNGLDRAWARRAYSINSTANCEDPROC, glDrawArraysInstanced);
DEF_GL_FUNC(PFNGLDRAWELEMENTSINSTANCEDPROC, glDrawElementsInstanced);
DEF_GL_FUNC(PFNGLVERTEXATTRIBDIVISORPROC, glVertexAttribDivisor);
#define GL_TEXTURE_3D 0x806F
#define GL_TEXTURE_WRAP_R 0x8072
#define GL_TEXTURE_CUBE_MAP 0x8513
#define GL_TEXTURE_CUBE_MAP_POSITIVE_X 0x8515
#define GL_COMPUTE_SHADER 0x91B9
#define GL_SHADER_STORAGE_BUFFER 0x90D2
#define GL_SHADER_STORAGE_BARRIER_BIT 0x2000
#define GL_ALL_BARRIER_BITS 0xFFFFFFFF
typedef void (APIENTRY* PFNGLTEXIMAGE3DPROC)(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLenum format, GLenum type, const void* pixels);
typedef void (APIENTRY* PFNGLDISPATCHCOMPUTEPROC)(GLuint num_groups_x, GLuint num_groups_y, GLuint num_groups_z);
typedef void (APIENTRY* PFNGLMEMORYBARRIERPROC)(GLbitfield barriers);
typedef void (APIENTRY* PFNGLBINDBUFFERBASEPROC)(GLenum target, GLuint index, GLuint buffer);
typedef void (APIENTRY* PFNGLGETBUFFERSUBDATAPROC)(GLenum target, GLintptr offset, GLsizeiptr size, void* data);
DEF_GL_FUNC(PFNGLTEXIMAGE3DPROC, glTexImage3D);
DEF_GL_FUNC(PFNGLDISPATCHCOMPUTEPROC, glDispatchCompute);
DEF_GL_FUNC(PFNGLMEMORYBARRIERPROC, glMemoryBarrier);
DEF_GL_FUNC(PFNGLBINDBUFFERBASEPROC, glBindBufferBase);
DEF_GL_FUNC(PFNGLGETBUFFERSUBDATAPROC, glGetBufferSubData);
typedef void (APIENTRY* PFNGLBINDBUFFERRANGEPROC)(GLenum target, GLuint index, GLuint buffer, GLintptr offset, GLsizeiptr size);
typedef GLuint(APIENTRY* PFNGLGETUNIFORMBLOCKINDEXPROC)(GLuint program, const GLchar* uniformBlockName);
typedef void (APIENTRY* PFNGLUNIFORMBLOCKBINDINGPROC)(GLuint program, GLuint uniformBlockIndex, GLuint uniformBlockBinding);
typedef void (APIENTRY* GLDEBUGPROC)(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar* message, const void* userParam);
typedef void (APIENTRY* PFNGLDEBUGMESSAGECALLBACKPROC)(GLDEBUGPROC callback, const void* userParam);
typedef void (APIENTRY* PFNGLDEBUGMESSAGECONTROLPROC)(GLenum source, GLenum type, GLenum severity, GLsizei count, const GLuint* ids, GLboolean enabled);
typedef void (APIENTRY* PFNGLBLENDFUNCSEPARATEPROC)(GLenum sfactorRGB, GLenum dfactorRGB, GLenum sfactorAlpha, GLenum dfactorAlpha);
typedef void (APIENTRY* PFNGLBLENDEQUATIONPROC)(GLenum mode);
typedef void (APIENTRY* PFNGLBLENDEQUATIONSEPARATEPROC)(GLenum modeRGB, GLenum modeAlpha);
typedef void (APIENTRY* PFNGLPATCHPARAMETERIPROC)(GLenum pname, GLint value);
typedef void (APIENTRY* PFNGLGENSAMPLERSPROC)(GLsizei count, GLuint* samplers);
typedef void (APIENTRY* PFNGLBINDSAMPLERPROC)(GLuint unit, GLuint sampler);
typedef void (APIENTRY* PFNGLSAMPLERPARAMETERIPROC)(GLuint sampler, GLenum pname, GLint param);
typedef void (APIENTRY* PFNGLDELETESAMPLERSPROC)(GLsizei count, const GLuint* samplers);
typedef void (APIENTRY* PFNGLTEXSTORAGE2DPROC)(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height);
typedef void (APIENTRY* PFNGLTEXSTORAGE3DPROC)(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth);
typedef void (APIENTRY* PFNGLTEXIMAGE2DMULTISAMPLEPROC)(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height, GLboolean fixedsamplelocations);
DEF_GL_FUNC(PFNGLBINDBUFFERRANGEPROC, glBindBufferRange);
DEF_GL_FUNC(PFNGLGETUNIFORMBLOCKINDEXPROC, glGetUniformBlockIndex);
DEF_GL_FUNC(PFNGLUNIFORMBLOCKBINDINGPROC, glUniformBlockBinding);
DEF_GL_FUNC(PFNGLDEBUGMESSAGECALLBACKPROC, glDebugMessageCallback);
DEF_GL_FUNC(PFNGLDEBUGMESSAGECONTROLPROC, glDebugMessageControl);
DEF_GL_FUNC(PFNGLBLENDFUNCSEPARATEPROC, glBlendFuncSeparate);
DEF_GL_FUNC(PFNGLBLENDEQUATIONPROC, glBlendEquation);
DEF_GL_FUNC(PFNGLBLENDEQUATIONSEPARATEPROC, glBlendEquationSeparate);
DEF_GL_FUNC(PFNGLPATCHPARAMETERIPROC, glPatchParameteri);
DEF_GL_FUNC(PFNGLGENSAMPLERSPROC, glGenSamplers);
DEF_GL_FUNC(PFNGLBINDSAMPLERPROC, glBindSampler);
DEF_GL_FUNC(PFNGLSAMPLERPARAMETERIPROC, glSamplerParameteri);
DEF_GL_FUNC(PFNGLDELETESAMPLERSPROC, glDeleteSamplers);
DEF_GL_FUNC(PFNGLTEXSTORAGE2DPROC, glTexStorage2D);
DEF_GL_FUNC(PFNGLTEXSTORAGE3DPROC, glTexStorage3D);
DEF_GL_FUNC(PFNGLTEXIMAGE2DMULTISAMPLEPROC, glTexImage2DMultisample);
namespace GLLoader {
    static HMODULE hGL = nullptr;
    static bool g_loaded = false;
    bool load() {
        if (g_loaded) return true;
        char sysDir[MAX_PATH] = {};
        GetSystemDirectoryA(sysDir, MAX_PATH);
        LumeString glPath = LumeString(sysDir) + "\\opengl32.dll";
        hGL = LoadLibraryA(glPath.c_str());
        if (!hGL) return false;
        HWND dummyWnd = CreateWindowA("STATIC", "", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, nullptr, nullptr);
        HDC dummyDC = GetDC(dummyWnd);
        PIXELFORMATDESCRIPTOR pfd = {sizeof(pfd), 1, PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER, PFD_TYPE_RGBA, 32};
        int pf = ChoosePixelFormat(dummyDC, &pfd);
        SetPixelFormat(dummyDC, pf, &pfd);
        HGLRC dummyRC = wglCreateContext(dummyDC);
        wglMakeCurrent(dummyDC, dummyRC);
        #define LOAD_PROC(type, name) name = (type)wglGetProcAddress(#name)
        LOAD_PROC(PFNWGLCREATECONTEXTATTRIBSARBPROC, wglCreateContextAttribsARB);
        LOAD_PROC(PFNGLGENVERTEXARRAYSPROC, glGenVertexArrays);
        LOAD_PROC(PFNGLBINDVERTEXARRAYPROC, glBindVertexArray);
        LOAD_PROC(PFNGLDELETEVERTEXARRAYSPROC, glDeleteVertexArrays);
        LOAD_PROC(PFNGLGENBUFFERSPROC, glGenBuffers);
        LOAD_PROC(PFNGLBINDBUFFERPROC, glBindBuffer);
        LOAD_PROC(PFNGLBUFFERDATAPROC, glBufferData);
        LOAD_PROC(PFNGLBUFFERSUBDATAPROC, glBufferSubData);
        LOAD_PROC(PFNGLDELETEBUFFERSPROC, glDeleteBuffers);
        LOAD_PROC(PFNGLENABLEVERTEXATTRIBARRAYPROC, glEnableVertexAttribArray);
        LOAD_PROC(PFNGLDISABLEVERTEXATTRIBARRAYPROC, glDisableVertexAttribArray);
        LOAD_PROC(PFNGLVERTEXATTRIBPOINTERPROC, glVertexAttribPointer);
        LOAD_PROC(PFNGLCREATESHADERPROC, glCreateShader);
        LOAD_PROC(PFNGLSHADERSOURCEPROC, glShaderSource);
        LOAD_PROC(PFNGLCOMPILESHADERPROC, glCompileShader);
        LOAD_PROC(PFNGLGETSHADERIVPROC, glGetShaderiv);
        LOAD_PROC(PFNGLGETSHADERINFOLOGPROC, glGetShaderInfoLog);
        LOAD_PROC(PFNGLDELETESHADERPROC, glDeleteShader);
        LOAD_PROC(PFNGLCREATEPROGRAMPROC, glCreateProgram);
        LOAD_PROC(PFNGLATTACHSHADERPROC, glAttachShader);
        LOAD_PROC(PFNGLLINKPROGRAMPROC, glLinkProgram);
        LOAD_PROC(PFNGLGETPROGRAMIVPROC, glGetProgramiv);
        LOAD_PROC(PFNGLGETPROGRAMINFOLOGPROC, glGetProgramInfoLog);
        LOAD_PROC(PFNGLUSEPROGRAMPROC, glUseProgram);
        LOAD_PROC(PFNGLDELETEPROGRAMPROC, glDeleteProgram);
        LOAD_PROC(PFNGLGETUNIFORMLOCATIONPROC, glGetUniformLocation);
        LOAD_PROC(PFNGLUNIFORM1FPROC, glUniform1f);
        LOAD_PROC(PFNGLUNIFORM2FPROC, glUniform2f);
        LOAD_PROC(PFNGLUNIFORM3FPROC, glUniform3f);
        LOAD_PROC(PFNGLUNIFORM4FPROC, glUniform4f);
        LOAD_PROC(PFNGLUNIFORM1IPROC, glUniform1i);
        LOAD_PROC(PFNGLUNIFORMMATRIX4FVPROC, glUniformMatrix4fv);
        LOAD_PROC(PFNGLACTIVETEXTUREPROC, glActiveTexture);
        LOAD_PROC(PFNGLGENERATEMIPMAPPROC, glGenerateMipmap);
        LOAD_PROC(PFNGLGENFRAMEBUFFERSPROC, glGenFramebuffers);
        LOAD_PROC(PFNGLBINDFRAMEBUFFERPROC, glBindFramebuffer);
        LOAD_PROC(PFNGLDELETEFRAMEBUFFERSPROC, glDeleteFramebuffers);
        LOAD_PROC(PFNGLFRAMEBUFFERTEXTURE2DPROC, glFramebufferTexture2D);
        LOAD_PROC(PFNGLCHECKFRAMEBUFFERSTATUSPROC, glCheckFramebufferStatus);
        LOAD_PROC(PFNGLGENRENDERBUFFERSPROC, glGenRenderbuffers);
        LOAD_PROC(PFNGLBINDRENDERBUFFERPROC, glBindRenderbuffer);
        LOAD_PROC(PFNGLRENDERBUFFERSTORAGEPROC, glRenderbufferStorage);
        LOAD_PROC(PFNGLFRAMEBUFFERRENDERBUFFERPROC, glFramebufferRenderbuffer);
        LOAD_PROC(PFNGLDELETERENDERBUFFERSPROC, glDeleteRenderbuffers);
        LOAD_PROC(PFNGLDRAWARRAYSINSTANCEDPROC, glDrawArraysInstanced);
        LOAD_PROC(PFNGLDRAWELEMENTSINSTANCEDPROC, glDrawElementsInstanced);
        LOAD_PROC(PFNGLVERTEXATTRIBDIVISORPROC, glVertexAttribDivisor);
        LOAD_PROC(PFNGLTEXIMAGE3DPROC, glTexImage3D);
        LOAD_PROC(PFNGLDISPATCHCOMPUTEPROC, glDispatchCompute);
        LOAD_PROC(PFNGLMEMORYBARRIERPROC, glMemoryBarrier);
        LOAD_PROC(PFNGLBINDBUFFERBASEPROC, glBindBufferBase);
        LOAD_PROC(PFNGLGETBUFFERSUBDATAPROC, glGetBufferSubData);
        LOAD_PROC(PFNGLBINDBUFFERRANGEPROC, glBindBufferRange);
        LOAD_PROC(PFNGLGETUNIFORMBLOCKINDEXPROC, glGetUniformBlockIndex);
        LOAD_PROC(PFNGLUNIFORMBLOCKBINDINGPROC, glUniformBlockBinding);
        LOAD_PROC(PFNGLDEBUGMESSAGECALLBACKPROC, glDebugMessageCallback);
        LOAD_PROC(PFNGLDEBUGMESSAGECONTROLPROC, glDebugMessageControl);
        LOAD_PROC(PFNGLBLENDFUNCSEPARATEPROC, glBlendFuncSeparate);
        LOAD_PROC(PFNGLBLENDEQUATIONPROC, glBlendEquation);
        LOAD_PROC(PFNGLBLENDEQUATIONSEPARATEPROC, glBlendEquationSeparate);
        LOAD_PROC(PFNGLPATCHPARAMETERIPROC, glPatchParameteri);
        LOAD_PROC(PFNGLGENSAMPLERSPROC, glGenSamplers);
        LOAD_PROC(PFNGLBINDSAMPLERPROC, glBindSampler);
        LOAD_PROC(PFNGLSAMPLERPARAMETERIPROC, glSamplerParameteri);
        LOAD_PROC(PFNGLDELETESAMPLERSPROC, glDeleteSamplers);
        LOAD_PROC(PFNGLTEXSTORAGE2DPROC, glTexStorage2D);
        LOAD_PROC(PFNGLTEXSTORAGE3DPROC, glTexStorage3D);
        LOAD_PROC(PFNGLTEXIMAGE2DMULTISAMPLEPROC, glTexImage2DMultisample);
        wglMakeCurrent(nullptr, nullptr);
        wglDeleteContext(dummyRC);
        ReleaseDC(dummyWnd, dummyDC);
        DestroyWindow(dummyWnd);
        g_loaded = (glCreateProgram != nullptr && wglCreateContextAttribsARB != nullptr);
        return g_loaded;
    }
    void unload() {
        if (hGL) {
            FreeLibrary(hGL);
            hGL = nullptr;
        }
        g_loaded = false;
    }
    bool available() {
        return g_loaded;
    }
}
void navigateTo(const LumeString& url);
void invalidateContent();
HWND g_mainWnd = nullptr;
static HFONT g_uiFont = nullptr;
static HFONT g_consoleFont = nullptr;
HWND g_addressBar = nullptr;
HWND g_statusBar = nullptr;
HWND g_menuBtn = nullptr;
const int TOOLBAR_H = 65;
const int STATUS_H = 24;
#define ID_ADDR 1001
#define ID_GO   1002
#define ID_BACK 1003
#define ID_FWD  1004
#define ID_REF  1005
#define ID_MENU_BTN 1006
#define IDM_NOSCRIPT 1100
#define IDM_LUA_HTTP 1101
#define IDM_LUA_MOUSE 1102
#define IDM_EXT_HTTP 1103
#define IDM_HIST_START 2000
#define IDM_PLUGIN_START 3000
#define IDM_EXT_START 3500
#define IDM_THEME_START 5000
#define WM_UPDATE_CONTENT (WM_USER + 1)
#define WM_PAGE_LOADED (WM_USER + 2)
#define WM_NAVIGATE_DEFERRED (WM_USER + 3)
#define IDT_FRAME_PACING 9999
static bool g_renderRequested = false;
bool g_opt_noscript = false;
bool g_opt_ext_http = true;
bool g_opt_lua_http = true;
bool g_opt_lua_mouse = true;
bool g_opt_plugins = true;
ULONG_PTR g_gdiplusToken;
static HDC g_backDC = nullptr;
static HBITMAP g_backBmp = nullptr;
static HBITMAP g_backOld = nullptr;
static int g_backW = 0, g_backH = 0;
static bool g_contentDirty = true;
static bool g_domDirty = true;
static bool g_mouseCaptured = false;
static int g_captureMode = 0;
static bool g_ignoreWarpMouse = false;
static char g_capturedCanvasId[128] = {0};
static int g_capturedCanvasX = 0, g_capturedCanvasY = 0;
static int g_capturedCanvasW = 0, g_capturedCanvasH = 0;
static int g_mouseDeltaX = 0, g_mouseDeltaY = 0;
static int g_mouseWheelDelta = 0;
static bool g_fullscreenCanvas = false;
static char g_fullscreenCanvasId[128] = {0};
static RECT g_preFullscreenRect = {};
static LONG_PTR g_preFullscreenStyle = 0;
HWND g_tabPrevBtn = nullptr;
HWND g_tabNextBtn = nullptr;
#define ID_TAB_PREV 4101
#define ID_TAB_NEXT 4102
namespace PageViewportGL {
    HWND getHwnd();
    HDC  getDC();
    bool makeCurrent();
    void resize(int w, int h);
}
void ensureBackbuffer(HDC, int, int) {}
void cleanupBackbuffer();
extern int g_tabIdx;
extern HWND g_tabControl;
static bool g_renderPending = false;
void invalidateDOM() {
    g_domDirty = true;
    g_contentDirty = true;
    g_renderPending = true;
    HWND hVp = PageViewportGL::getHwnd();
    if (hVp) InvalidateRect(hVp, nullptr, FALSE);
    if (g_mainWnd) InvalidateRect(g_mainWnd, nullptr, FALSE);
}
void invalidateContent() {
    g_contentDirty = true;
    g_renderPending = true;
    HWND hVp = PageViewportGL::getHwnd();
    if (hVp) InvalidateRect(hVp, nullptr, FALSE);
    if (g_mainWnd) InvalidateRect(g_mainWnd, nullptr, FALSE);
}
void invalidateRect(int x, int y, int w, int h) {
    if (!g_mainWnd) return;
    RECT r = {x, TOOLBAR_H + y, x + w, TOOLBAR_H + h};
    InvalidateRect(g_mainWnd, &r, FALSE);
}
void invalidateGLCanvasRect(int x, int y, int w, int h) {
    if (!g_mainWnd) return;
    RECT r = {x, TOOLBAR_H + y, x + w, TOOLBAR_H + y + h};
    InvalidateRect(g_mainWnd, &r, FALSE);
}
void setStatus(const char* t) {
    if (g_statusBar) SetWindowTextU(g_statusBar, t ? t : "");
}
inline void setStatus(const LumeString& t) {
    setStatus(t.c_str());
}
void releaseMouse() {
    if (g_mouseCaptured) {
        g_mouseCaptured = false;
        g_ignoreWarpMouse = false;
        g_capturedCanvasId[0] = '\0';
        ReleaseCapture();
        ShowCursor(TRUE);
        ClipCursor(nullptr);
    }
}
namespace Script {
    void fireCanvasClick(const LumeString& canvasId, int x, int y, int button);
}
namespace GLCanvas {
    struct GLView;
    LumeSharedPtr<GLView> find(const char* id);
    inline LumeSharedPtr<GLView> find(const LumeString& id);
    LumeSharedPtr<GLView> ensure(const char* id, int w, int h);
    inline LumeSharedPtr<GLView> ensure(const LumeString& id, int w, int h);
    bool registerClass(HINSTANCE hInst);
    void beginLayoutPass();
    void endLayoutPass();
    void place(const char* id, int x, int y, int w, int h, int scrollY = 0, int toolbarH = 0);
    inline void place(const LumeString& id, int x, int y, int w, int h, int scrollY = 0, int toolbarH = 0);
    bool beginRender(const char* id, int w, int h);
    inline bool beginRender(const LumeString& id, int w, int h);
    void endRender(const char* id);
    inline void endRender(const LumeString& id);
    void refresh(const char* id);
    inline void refresh(const LumeString& id);
    void moveToFullscreen(const char* id);
    inline void moveToFullscreen(const LumeString& id);
    void restoreFromFullscreen(const char* id);
    inline void restoreFromFullscreen(const LumeString& id);
    void destroyAll();
    bool getContext(const char* id, HDC* out_hdc, HGLRC* out_hglrc);
    inline bool getContext(const LumeString& id, HDC* out_hdc, HGLRC* out_hglrc);
}
void captureCanvasMouse(const char* canvasId, int mode = 0);
inline void captureCanvasMouse(const LumeString& canvasId, int mode = 0);
void exitFullscreenCanvas() {
    if (!g_fullscreenCanvas) return;
    g_fullscreenCanvas = false;
    g_fullscreenCanvasId[0] = '\0';
    SetWindowLongPtrA(g_mainWnd, GWL_STYLE, g_preFullscreenStyle);
    SetWindowPos(g_mainWnd, HWND_NOTOPMOST, g_preFullscreenRect.left, g_preFullscreenRect.top, g_preFullscreenRect.right - g_preFullscreenRect.left, g_preFullscreenRect.bottom - g_preFullscreenRect.top, SWP_FRAMECHANGED | SWP_SHOWWINDOW);
    ShowWindow(g_addressBar, SW_SHOW);
    ShowWindow(g_statusBar, SW_SHOW);
    if (g_menuBtn) ShowWindow(g_menuBtn, SW_SHOW);
    HWND hBack = GetDlgItem(g_mainWnd, ID_BACK);
    HWND hFwd = GetDlgItem(g_mainWnd, ID_FWD);
    HWND hRef = GetDlgItem(g_mainWnd, ID_REF);
    HWND hGo = GetDlgItem(g_mainWnd, ID_GO);
    if (hBack) ShowWindow(hBack, SW_SHOW);
    if (hFwd)  ShowWindow(hFwd, SW_SHOW);
    if (hRef)  ShowWindow(hRef, SW_SHOW);
    if (hGo)   ShowWindow(hGo, SW_SHOW);
    RECT cr; GetClientRect(g_mainWnd, &cr);
    SetWindowPos(PageViewportGL::getHwnd(), nullptr, 0, TOOLBAR_H, cr.right, cr.bottom - TOOLBAR_H - STATUS_H, SWP_NOZORDER | SWP_SHOWWINDOW);
    PageViewportGL::resize(cr.right, cr.bottom - TOOLBAR_H - STATUS_H);
    g_contentDirty = true;
    InvalidateRect(g_mainWnd, nullptr, FALSE);
    invalidateDOM();
}
void enterFullscreenCanvas(const LumeString& canvasId) {
    if (g_fullscreenCanvas) return;
    g_fullscreenCanvas = true;
    lstrcpynA(g_fullscreenCanvasId, canvasId.c_str(), 128);
    GetWindowRect(g_mainWnd, &g_preFullscreenRect);
    g_preFullscreenStyle = GetWindowLongPtrA(g_mainWnd, GWL_STYLE);
    HMONITOR hMon = MonitorFromWindow(g_mainWnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi = {sizeof(mi)};
    GetMonitorInfoA(hMon, &mi);
    int monW = mi.rcMonitor.right - mi.rcMonitor.left;
    int monH = mi.rcMonitor.bottom - mi.rcMonitor.top;
    SetWindowLongPtrA(g_mainWnd, GWL_STYLE, WS_POPUP | WS_VISIBLE);
    SetWindowPos(g_mainWnd, HWND_TOPMOST, mi.rcMonitor.left, mi.rcMonitor.top, monW, monH, SWP_FRAMECHANGED | SWP_SHOWWINDOW);
    ShowWindow(g_addressBar, SW_HIDE);
    ShowWindow(g_statusBar, SW_HIDE);
    if (g_menuBtn) ShowWindow(g_menuBtn, SW_HIDE);
    HWND hBack = GetDlgItem(g_mainWnd, ID_BACK);
    HWND hFwd = GetDlgItem(g_mainWnd, ID_FWD);
    HWND hRef = GetDlgItem(g_mainWnd, ID_REF);
    HWND hGo = GetDlgItem(g_mainWnd, ID_GO);
    if (hBack) ShowWindow(hBack, SW_HIDE);
    if (hFwd)  ShowWindow(hFwd, SW_HIDE);
    if (hRef)  ShowWindow(hRef, SW_HIDE);
    if (hGo)   ShowWindow(hGo, SW_HIDE);
    SetWindowPos(PageViewportGL::getHwnd(), nullptr, 0, 0, monW, monH, SWP_NOZORDER | SWP_SHOWWINDOW);
    PageViewportGL::resize(monW, monH);
    GLCanvas::moveToFullscreen(canvasId);
    InvalidateRect(g_mainWnd, nullptr, FALSE);
}
namespace FontCache {
    struct Key {
        int size; bool bold, italic; uint32_t face_hash;
        bool operator==(const Key& o) const {
            return size == o.size && bold == o.bold && italic == o.italic && face_hash == o.face_hash;
        }
    };
    struct Entry {Key k; HFONT v; bool occ;};
    static Entry* g_tab = nullptr;
    static size_t g_cap = 0, g_sz = 0;
    static LumeVector<HANDLE> g_memFonts;
    HFONT get(int sz, bool b = false, bool i = false, const char* f = "Segoe UI") {
        uint32_t hash = 2166136261u;
        for (const char* p = f; *p; ++p) {hash ^= (uint8_t)*p; hash *= 16777619u;}
        Key k{sz, b, i, hash};
        uint32_t kh = hash ^ ((uint32_t)sz << 16) ^ (b ? 1 : 0) ^ (i ? 2 : 0);
        if (g_sz >= g_cap / 2) {
            size_t oCap = g_cap; Entry* oTab = g_tab;
            g_cap = oCap == 0 ? 16 : oCap * 2;
            g_tab = (Entry*)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, g_cap * sizeof(Entry));
            g_sz = 0;
            if (oTab) {
                for (size_t j = 0; j < oCap; ++j) {
                    if (oTab[j].occ) {
                        uint32_t h = oTab[j].k.face_hash ^ ((uint32_t)oTab[j].k.size << 16) ^ (oTab[j].k.bold ? 1 : 0) ^ (oTab[j].k.italic ? 2 : 0);
                        size_t idx = h & (g_cap - 1);
                        while (g_tab[idx].occ) idx = (idx + 1) & (g_cap - 1);
                        g_tab[idx] = oTab[j];
                        g_sz++;
                    }
                }
                HeapFree(GetProcessHeap(), 0, oTab);
            }
        }
        size_t idx = kh & (g_cap - 1);
        while (g_tab[idx].occ) {
            if (g_tab[idx].k == k) return g_tab[idx].v;
            idx = (idx + 1) & (g_cap - 1);
        }
        LumeWString wface = utf8_to_wstring(f);
        HFONT font = CreateFontW(-sz, 0, 0, 0, b ? FW_BOLD : FW_NORMAL, i, 0, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, wface.c_str());
        g_tab[idx] = {k, font, true};
        g_sz++;
        return font;
    }
    void clear() {
        if (g_tab) {
            for (size_t j = 0; j < g_cap; ++j) if (g_tab[j].occ) DeleteObject(g_tab[j].v);
            HeapFree(GetProcessHeap(), 0, g_tab);
            g_tab = nullptr; g_cap = g_sz = 0;
        }
        for (HANDLE h : g_memFonts) RemoveFontMemResourceEx(h);
        g_memFonts.clear();
    }
}
inline bool fast_streq(const char* a, const char* b) {
    while (*a && *a == *b) {
        ++a;
        ++b;
    }
    return *a == *b;
}
static int g_tabIdx = 0;
static int g_selectedTab = 0;
void updateTabTitle(int idx);
void switchTab(int index);
void createNewTab(const LumeString& targetUrl = "about:home");
void closeTab(int index);
namespace HTP {
struct Color {
    int r = 255, g = 255, b = 255, a = 255;
    static inline int charToHexVal(char ch) {
        int val = ch - '0';
        if (val > 9) val = (ch & ~0x20) - 'A' + 10;
        return val & 0xF;
    }
    static Color fromHex(const char* s) {
        Color c;
        if (!s || !*s) return c;
        if (*s == '#') s++;
        if (s[0] && s[1]) {
            c.r = (charToHexVal(s[0]) << 4) | charToHexVal(s[1]);
            if (s[2] && s[3]) {
                c.g = (charToHexVal(s[2]) << 4) | charToHexVal(s[3]);
                if (s[4] && s[5]) {
                    c.b = (charToHexVal(s[4]) << 4) | charToHexVal(s[5]);
                    if (s[6] && s[7]) c.a = (charToHexVal(s[6]) << 4) | charToHexVal(s[7]);
                }
            }
        }
        return c;
    }
    COLORREF cr() const {
        return RGB(r, g, b);
    }
};
enum class EType {
    PAGE, BLOCK, TEXT, IMAGE, LINK, BUTTON, INPUT_FIELD, DIVIDER, LIST, ITEM, BR, SCRIPT, CANVAS, ROW, COLUMN, GL_CANVAS, LINE, SHAPE, SLIDER, TOGGLE, PARTICLES, STYLE, SHADER, ICON, UNKNOWN
};
struct Elem;
namespace HTPStyle {
    struct Rule {
        LumeVector<LumePair<LumeString, LumeString>> normal;
        LumeVector<LumePair<LumeString, LumeString>> hover;
        LumeVector<LumePair<LumeString, LumeString>> active;
        LumeVector<LumePair<LumeString, LumeString>> focus;
    };
    extern LumeMap<LumeString, Rule> g_namedRules;
    extern LumeMap<LumeString, Rule> g_tagRules;
    extern const Elem* g_hoveredElem;
    extern const Elem* g_activeElem;
    inline void clear() {
        g_namedRules.clear();
        g_tagRules.clear();
        g_hoveredElem = nullptr;
        g_activeElem = nullptr;
    }
}
struct Props {
    const Elem* owner = nullptr;
    LumeVector<LumePair<LumeString, LumeString>> d;
    LumeVector<LumePair<LumeString, LumeString>> hover;
    LumeVector<LumePair<LumeString, LumeString>> active;
    LumeVector<LumePair<LumeString, LumeString>> focus;
    bool has(const char* k) const {
        for (const auto& pair : d) {
            if (fast_streq(pair.first.c_str(), k)) return true;
        }
        return false;
    }
    void set(const LumeString& k, const LumeString& v) {
        for (auto& pair : d) {
            if (pair.first == k) {
                pair.second = v;
                return;
            }
        }
        d.push_back({ k, v });
    }
    const char* get(const char* k, const char* def = "") const;
    int getInt(const char* k, int def = 0) const {
        const char* s = get(k, nullptr);
        if (!s) return def;
        int val = 0; bool neg = false;
        if (*s == '-') { neg = true; s++; }
        while (*s >= '0' && *s <= '9') {
            val = val * 10 + (*s - '0');
            s++;
        }
        return neg ? -val : val;
    }
    bool getBool(const char* k, bool def = false) const {
        const char* s = get(k, nullptr);
        if (!s) return def;
        return (s[0] == 't' || s[0] == '1');
    }
    int getDimension(const char* k, int parentSize, int def = 0) const {
        const char* s = get(k, nullptr);
        if (!s) return def;
        int val = 0;
        while (*s >= '0' && *s <= '9') {
            val = val * 10 + (*s - '0');
            s++;
        }
        if (*s == '%') return (parentSize * val) / 100;
        return val;
    }
    Color getColor(const char* k, Color def = { 255, 255, 255 }) const {
        const char* s = get(k, nullptr);
        if (!s || !*s) return def;
        return Color::fromHex(s);
    }
};
struct Elem {
    EType type = EType::UNKNOWN;
    LumeString tag;
    Props props;
    LumeString scriptCode;
    LumeVector<LumeSharedPtr<Elem>> children;
    Elem() {props.owner = this;}
};
namespace HTPStyle {
    LumeMap<LumeString, Rule> g_namedRules;
    LumeMap<LumeString, Rule> g_tagRules;
    const Elem* g_hoveredElem = nullptr;
    const Elem* g_activeElem = nullptr;
}
inline const char* Props::get(const char* k, const char* def) const {
    bool isActive = (owner && HTPStyle::g_activeElem == owner);
    bool isHover = (owner && HTPStyle::g_hoveredElem == owner);
    if (isActive) {
        for (const auto& pair : active) {
            if (fast_streq(pair.first.c_str(), k)) return pair.second.c_str();
        }
    }
    if (isHover || isActive) {
        for (const auto& pair : hover) {
            if (fast_streq(pair.first.c_str(), k)) return pair.second.c_str();
        }
    }
    for (const auto& pair : d) {
        if (fast_streq(pair.first.c_str(), k)) return pair.second.c_str();
    }
    return def;
}
struct Doc {
    LumeSharedPtr<Elem> root;
    LumeString title;
    Color bg = { 26,26,46 };
};
extern LumeMap<LumeString, LumeSharedPtr<HTP::Elem>> g_domIdMap;
void indexDomTree(LumeSharedPtr<HTP::Elem> node) {
    if (!node) return;
    const char* id = node->props.get("id");
    if (id && id[0] != '\0') {
        g_domIdMap[id] = node;
    }
    for (auto& c : node->children) indexDomTree(c);
}
LumeSharedPtr<Elem> findById(LumeSharedPtr<Elem> node, const LumeString& id) {
    auto it = g_domIdMap.find(id);
    if (it != g_domIdMap.end()) {
        return it->second;
    }
    if (!node) return nullptr;
    const char* nodeId = node->props.get("id");
    if (nodeId[0] != '\0' && fast_streq(nodeId, id.c_str())) return node;
    for (auto& c : node->children) {
        auto r = findById(c, id);
        if (r) return r;
    }
    return nullptr;
}
class Parser {
    LumeString src;
    int pos = 0, len = 0;
    void skipWS() {
        while (pos < len) {
            char c = src[pos];
            if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
                pos++;
                continue;
            }
            if (c == '/' && pos + 1 < len && src[pos + 1] == '/') {
                while (pos < len && src[pos] != '\n') pos++;
                continue;
            }
            if (c == '/' && pos + 1 < len && src[pos + 1] == '*') {
                pos += 2;
                while (pos + 1 < len && !(src[pos] == '*' && src[pos + 1] == '/')) pos++;
                if (pos + 1 < len) pos += 2;
                continue;
            }
            break;
        }
    }
    LumeString readIdent() {
        int start = pos;
        const char* p = src.data();
        while (pos < len) {
            char c = p[pos];
            if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                (c >= '0' && c <= '9') || c == '_' || c == '-') {
                pos++;
            }
            else {
                break;
            }
        }
        return LumeString(p + start, pos - start);
    }
    LumeString readString() {
        if (pos >= len || src[pos] != '"') return "";
        pos++;
        LumeString r;
        r.reserve(64);
        while (pos < len && src[pos] != '"') {
            if (src[pos] == '\\' && pos + 1 < len) {
                pos++;
                switch (src[pos]) {
                case 'n': r += '\n'; break;
                case 't': r += '\t'; break;
                case '"': r += '"'; break;
                case '\\': r += '\\'; break;
                default: r += src[pos]; break;
                }
            }
            else {
                r += src[pos];
            }
            pos++;
        }
        if (pos < len) pos++;
        return r;
    }
    LumeString readValue() {
        skipWS();
        if (pos < len && src[pos] == '"') return readString();
        if (pos + 1 < len && src[pos] == '[' && src[pos + 1] == '[') {
            pos += 2;
            int start = pos;
            while (pos + 1 < len && !(src[pos] == ']' && src[pos + 1] == ']')) {
                pos++;
            }
            LumeString r = src.substr(start, pos - start);
            if (pos + 1 < len) pos += 2;
            return r;
        }
        int start = pos;
        const char* p = src.data();
        while (pos < len && p[pos] != ';' && p[pos] != '}') pos++;
        int end = pos;
        while (end > start && (p[end - 1] == ' ' || p[end - 1] == '\t' || p[end - 1] == '\r' || p[end - 1] == '\n')) {
            end--;
        }
        return LumeString(p + start, end - start);
    }
    LumeString readRawBlock() {
        int depth = 1;
        int start = pos;
        bool inStr = false, inLC = false, inBC = false;
        while (pos < len && depth > 0) {
            char c = src[pos];
            if (inLC) {
                if (c == '\n') inLC = false;
                pos++;
                continue;
            }
            if (inBC) {
                if (c == '*' && pos + 1 < len && src[pos + 1] == '/') {
                    inBC = false;
                    pos += 2;
                    continue;
                }
                pos++; continue;
            }
            if (inStr) {
                if (c == '\\') {
                    pos += 2;
                    continue;
                }
                if (c == '"') inStr = false;
                pos++; continue;
            }
            if (c == '[') {
                int eqCount = 0;
                int tempPos = pos + 1;
                while (tempPos < len && src[tempPos] == '=') {
                    eqCount++;
                    tempPos++;
                }
                if (tempPos < len && src[tempPos] == '[') {
                    pos = tempPos + 1;
                    while (pos < len) {
                        if (src[pos] == ']') {
                            int closeEq = 0;
                            int checkPos = pos + 1;
                            while (checkPos < len && src[checkPos] == '=') {
                                closeEq++;
                                checkPos++;
                            }
                            if (checkPos < len && src[checkPos] == ']' && closeEq == eqCount) {
                                pos = checkPos + 1;
                                break;
                            }
                        }
                        pos++;
                    }
                    continue;
                }
            }
            if (c == '"') {
                inStr = true;
                pos++;
                continue;
            }
            if (c == '/' && pos + 1 < len && src[pos + 1] == '/') {
                inLC = true;
                pos += 2;
                continue;
            }
            if (c == '/' && pos + 1 < len && src[pos + 1] == '*') {
                inBC = true;
                pos += 2;
                continue;
            }
            if (c == '{') depth++;
            else if (c == '}') {
                depth--;
                if (depth == 0) break;
            }
            pos++;
        }
        LumeString code = src.substr(start, pos - start);
        if (pos < len && src[pos] == '}') pos++;
        return code;
    }
    void parseInlineAttrs(LumeSharedPtr<Elem>& e) {
        skipWS();
        if (pos >= len || src[pos] != '(') return;
        pos++;
        while (pos < len && src[pos] != ')') {
            skipWS();
            LumeString key = readIdent();
            skipWS();
            if (pos < len && src[pos] == '=') {
                pos++;
                skipWS();
                e->props.d.push_back({key, readString()});
            }
            skipWS();
            if (pos < len && src[pos] == ',') pos++;
        }
        if (pos < len) pos++;
    }
    EType tagToType(const LumeString& t) {
        if (t == "page") return EType::PAGE;
        if (t == "block") return EType::BLOCK;
        if (t == "text") return EType::TEXT;
        if (t == "image") return EType::IMAGE;
        if (t == "link") return EType::LINK;
        if (t == "button") return EType::BUTTON;
        if (t == "input") return EType::INPUT_FIELD;
        if (t == "divider") return EType::DIVIDER;
        if (t == "list") return EType::LIST;
        if (t == "item") return EType::ITEM;
        if (t == "br") return EType::BR;
        if (t == "script") return EType::SCRIPT;
        if (t == "canvas") return EType::GL_CANVAS;
        if (t == "row") return EType::ROW;
        if (t == "column") return EType::COLUMN;
        if (t == "glcanvas") return EType::GL_CANVAS;
        if (t == "line") return EType::LINE;
        if (t == "shape") return EType::SHAPE;
        if (t == "slider") return EType::SLIDER;
        if (t == "toggle") return EType::TOGGLE;
        if (t == "particles") return EType::PARTICLES;
        if (t == "style") return EType::STYLE;
        if (t == "shader") return EType::SHADER;
        if (t == "icon") return EType::ICON;
        return EType::UNKNOWN;
    }
    LumeSharedPtr<Elem> parseElement() {
        skipWS();
        if (pos >= len || src[pos] != '@') return nullptr;
        pos++;
        auto e = lume_make_shared<Elem>();
        e->tag = readIdent();
        e->type = tagToType(e->tag);
        parseInlineAttrs(e);
        skipWS();
        if (pos >= len || src[pos] != '{') return e;
        pos++;
        if (e->type == EType::SCRIPT) {
            e->scriptCode = readRawBlock();
            return e;
        }
        while (pos < len) {
            skipWS();
            if (pos >= len) break;
            if (src[pos] == '}') {
                pos++;
                break;
            }
            if (src[pos] == '@') {
                auto ch = parseElement();
                if (ch) e->children.push_back(ch);
            }
            else if (src[pos] == ':') {
                pos++;
                LumeString pseudo = readIdent();
                skipWS();
                if (pos < len && src[pos] == '{') {
                    pos++;
                    LumeVector<LumePair<LumeString, LumeString>>* target = nullptr;
                    if (pseudo == "hover") target = &e->props.hover;
                    else if (pseudo == "active") target = &e->props.active;
                    else if (pseudo == "focus") target = &e->props.focus;

                    while (pos < len) {
                        skipWS();
                        if (pos >= len || src[pos] == '}') {
                            if (pos < len) pos++;
                            break;
                        }
                        if (IsCharAlphaA(src[pos]) || src[pos] == '_') {
                            LumeString pk = readIdent();
                            skipWS();
                            if (pos < len && src[pos] == ':') {
                                pos++;
                                LumeString pv = readValue();
                                if (target) target->push_back({ pk, pv });
                                skipWS();
                                if (pos < len && src[pos] == ';') pos++;
                            }
                        }
                        else pos++;
                    }
                }
            }
            else if (IsCharAlphaA(src[pos]) || src[pos] == '_') {
                LumeString key = readIdent();
                skipWS();
                if (pos < len && src[pos] == ':') {
                    pos++;
                    e->props.d.push_back({ key, readValue() });
                    skipWS();
                    if (pos < len && src[pos] == ';') pos++;
                }
            }
            else pos++;
        }
        return e;
    }
private:
    void collectStyles(LumeSharedPtr<Elem>& e) {
        if (!e) return;
        if (e->type == EType::STYLE) {
            HTPStyle::Rule r;
            r.normal = e->props.d;
            r.hover = e->props.hover;
            r.active = e->props.active;
            r.focus = e->props.focus;
            const char* id = e->props.get("id");
            const char* name = e->props.get("name");
            const char* tag = e->props.get("tag");
            if (id && id[0]) HTPStyle::g_namedRules[id] = r;
            if (name && name[0]) HTPStyle::g_namedRules[name] = r;
            if (tag && tag[0]) HTPStyle::g_tagRules[tag] = r;
        }
        for (auto& c : e->children) collectStyles(c);
    }
    static void inheritVec(LumeVector<LumePair<LumeString, LumeString>>& dst, const LumeVector<LumePair<LumeString, LumeString>>& src) {
        for (const auto& s : src) {
            bool found = false;
            for (const auto& d : dst) {
                if (fast_streq(d.first.c_str(), s.first.c_str())) {
                    found = true;
                    break;
                }
            }
            if (!found) dst.push_back(s);
        }
    }
    void applyStylesToTree(LumeSharedPtr<Elem>& e) {
        if (!e) return;
        e->props.owner = e.get();
        if (e->type != EType::STYLE) {
            auto tagIt = HTPStyle::g_tagRules.find(e->tag);
            if (tagIt != HTPStyle::g_tagRules.end()) {
                inheritVec(e->props.d, tagIt->second.normal);
                inheritVec(e->props.hover, tagIt->second.hover);
                inheritVec(e->props.active, tagIt->second.active);
                inheritVec(e->props.focus, tagIt->second.focus);
            }
            const char* styleNames = e->props.get("style");
            if (styleNames && styleNames[0]) {
                const char* p = styleNames;
                while (*p) {
                    while (*p == ' ' || *p == ',' || *p == '\t') p++;
                    if (!*p) break;
                    const char* sStart = p;
                    while (*p && *p != ' ' && *p != ',' && *p != '\t') p++;
                    LumeString sName(sStart, p - sStart);
                    auto sIt = HTPStyle::g_namedRules.find(sName);
                    if (sIt != HTPStyle::g_namedRules.end()) {
                        inheritVec(e->props.d, sIt->second.normal);
                        inheritVec(e->props.hover, sIt->second.hover);
                        inheritVec(e->props.active, sIt->second.active);
                        inheritVec(e->props.focus, sIt->second.focus);
                    }
                }
            }
        }
        for (auto& c : e->children) applyStylesToTree(c);
    }
public:
    Doc parse(const LumeString& source) {
        Doc doc;
        src = source;
        pos = 0;
        len = (int)src.length();
        HTPStyle::clear();
        auto root = lume_make_shared<Elem>();
        root->type = EType::PAGE;
        root->tag = "root";
        while (pos < len) {
            skipWS();
            if (pos >= len) break;
            if (src[pos] == '@') {
                auto e = parseElement();
                if (e) {
                    if (e->type == EType::PAGE) {
                        doc.title = e->props.get("title", "Lume");
                        doc.bg = e->props.getColor("background", {26,26,46});
                        for (auto& c : e->children) root->children.push_back(c);
                    }
                    else root->children.push_back(e);
                }
            }
            else pos++;
        }
        collectStyles(root);
        applyStylesToTree(root);
        doc.root = root;
        return doc;
    }
};
}
struct LumeTheme {
    LumeString name = "Modern Dark";
    LumeString font_name = "Segoe UI";
    int font_size = 13;
    int tab_radius = 8;
    int btn_radius = 6;
    int tab_width = 150;
    LumeString theme_id = "";
    LumeString theme_dir = "";
    LumeMap<LumeString, LumeString> pages;
    LumeString startpage_pic = "";
    LumeString startpage_logo = "";
    HTP::Color tab_bar_bg = {9, 9, 11};
    HTP::Color tab_active_bg = {24, 24, 27};
    HTP::Color tab_active_text = {56, 189, 248};
    HTP::Color tab_active_border = {56, 189, 248};
    HTP::Color tab_inactive_bg = {15, 15, 20};
    HTP::Color tab_inactive_text = {113, 113, 122};
    HTP::Color tab_hover_bg = {39, 39, 42};
    HTP::Color tab_border = {39, 39, 42};
    HTP::Color tab_bottom_line = {24, 24, 27};
    HTP::Color tab_close_hover = {255, 255, 255};
    HTP::Color tab_close_bg_hover = {239, 68, 68};
    HTP::Color toolbar_bg = {18, 18, 24};
    HTP::Color btn_bg = {31, 31, 46};
    HTP::Color btn_text = {250, 250, 250};
    HTP::Color btn_border = {45, 45, 60};
    HTP::Color btn_hover = {59, 130, 246};
    HTP::Color address_bg = {9, 9, 11};
    HTP::Color address_text = {250, 250, 250};
    HTP::Color address_border = {45, 45, 60};
    HTP::Color status_bg = {9, 9, 11};
    HTP::Color status_text = {161, 161, 170};
    HBRUSH hBrAddress = nullptr;
    HBRUSH hBrStatus = nullptr;
    HBRUSH hBrToolbar = nullptr;
    void updateBrushes() {
        if (hBrAddress) DeleteObject(hBrAddress);
        if (hBrStatus)  DeleteObject(hBrStatus);
        if (hBrToolbar) DeleteObject(hBrToolbar);
        hBrAddress = CreateSolidBrush(address_bg.cr());
        hBrStatus = CreateSolidBrush(status_bg.cr());
        hBrToolbar = CreateSolidBrush(toolbar_bg.cr());
    }
    ~LumeTheme() {
        if (hBrAddress) DeleteObject(hBrAddress);
        if (hBrStatus)  DeleteObject(hBrStatus);
        if (hBrToolbar) DeleteObject(hBrToolbar);
        hBrAddress = nullptr;
        hBrStatus = nullptr;
        hBrToolbar = nullptr;
    }
};
namespace Themes {
    static LumeTheme g_theme;
    static LumeVector<LumeString> g_themeFiles;
    static LumeVector<LumeString> g_themeNames;
    static int g_curThemeIdx = 0;
    LumeString getThemesDir() {
        char ep[MAX_PATH] = {};
        GetModuleFileNameA(nullptr, ep, MAX_PATH);
        LumeString dir = ep;
        auto ls = dir.find_last_of("\\/");
        dir = (ls != LumeString::npos) ? dir.substr(0, ls + 1) : ".\\";
        LumeString td = dir + "themes\\";
        CreateDirectoryA(td.c_str(), nullptr);
        return td;
    }
    void createDefaultThemesIfEmpty() {
        LumeString dir = getThemesDir();
        LumeString darkPath = dir + "modern_dark.xtheme";
        LumeString winPath = dir + "win95.xtheme";
        if (GetFileAttributesA(darkPath.c_str()) == INVALID_FILE_ATTRIBUTES) {
            const char* darkContent =
                "[theme]\nname = \"Modern Dark\"\nfont_name = \"Segoe UI\"\nfont_size = 13\n"
                "tab_radius = 8\nbtn_radius = 6\ntab_width = 160\n\n"
                "[tabs]\nbar_bg = #09090b\nactive_bg = #18181b\nactive_text = #38bdf8\nactive_border = #00f0ff\n"
                "inactive_bg = #0f0f14\ninactive_text = #71717a\nhover_bg = #27272a\nborder = #27272a\n"
                "bottom_line = #18181b\nclose_hover = #ffffff\nclose_bg_hover = #ef4444\n\n"
                "[toolbar]\nbg = #121218\nbtn_bg = #1f1f2e\nbtn_text = #fafafa\nbtn_border = #2d2d3c\nbtn_hover = #2f2f4a\n\n"
                "[address]\nbg = #09090b\ntext = #fafafa\nborder = #2d2d3c\n\n"
                "[status]\nbg = #09090b\ntext = #a1a1aa\n";
            HANDLE h = CreateFileA(darkPath.c_str(), GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, NULL);
            if (h != INVALID_HANDLE_VALUE) {
                DWORD w;
                WriteFile(h, darkContent, lstrlenA(darkContent), &w, NULL);
                CloseHandle(h);
            }
        }
        if (GetFileAttributesA(winPath.c_str()) == INVALID_FILE_ATTRIBUTES) {
            const char* winContent =
                "[theme]\nname = \"Windows 95 Classic\"\nfont_name = \"MS Sans Serif\"\nfont_size = 11\n"
                "tab_radius = 0\nbtn_radius = 0\ntab_width = 130\n\n"
                "[tabs]\nbar_bg = #ffffff\nactive_bg = #c0c0c0\nactive_text = #000000\nactive_border = #808080\n"
                "inactive_bg = #d4d0c8\ninactive_text = #404040\nhover_bg = #e0e0e0\nborder = #808080\n"
                "bottom_line = #c0c0c0\nclose_hover = #ffffff\nclose_bg_hover = #800000\n\n"
                "[toolbar]\nbg = #c0c0c0\nbtn_bg = #c0c0c0\nbtn_text = #000000\nbtn_border = #808080\nbtn_hover = #d4d0c8\n\n"
                "[address]\nbg = #ffffff\ntext = #000000\nborder = #808080\n\n"
                "[status]\nbg = #c0c0c0\ntext = #000000\n";
            HANDLE h = CreateFileA(winPath.c_str(), GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, NULL);
            if (h != INVALID_HANDLE_VALUE) {
                DWORD w;
                WriteFile(h, winContent, lstrlenA(winContent), &w, NULL);
                CloseHandle(h);
            }
        }
    }
    static inline LumeString parseThemeVal(const LumeString& line) {
        size_t eq = line.find('=');
        if (eq == LumeString::npos) return "";
        LumeString v = line.substr(eq + 1);
        while (!v.empty() && (v.front() == ' ' || v.front() == '\t' || v.front() == '"')) v.erase(v.begin());
        while (!v.empty() && (v.back() == ' ' || v.back() == '\t' || v.back() == '\r' || v.back() == '"')) v.pop_back();
        return v;
    }
    static inline LumeString parseThemeKey(const LumeString& line) {
        size_t eq = line.find('=');
        if (eq == LumeString::npos) return "";
        LumeString k = line.substr(0, eq);
        while (!k.empty() && (k.front() == ' ' || k.front() == '\t')) k.erase(k.begin());
        while (!k.empty() && (k.back() == ' ' || k.back() == '\t')) k.pop_back();
        return k;
    }
    bool loadThemeFile(const LumeString& fullPath, LumeTheme& outTheme) {
        LumeString src = fastReadFile(fullPath);
        if (src.empty()) return false;
        size_t pos = 0;
        LumeString sec = "";
        while (pos < src.length()) {
            size_t next = src.find('\n', pos);
            LumeString line = (next == LumeString::npos) ? src.substr(pos) : src.substr(pos, next - pos);
            pos = (next == LumeString::npos) ? src.length() : next + 1;
            while (!line.empty() && (line.front() == ' ' || line.front() == '\t')) line.erase(line.begin());
            while (!line.empty() && (line.back() == ' ' || line.back() == '\t' || line.back() == '\r')) line.pop_back();
            if (line.empty() || line[0] == ';' || line.find("//") == 0) continue;
            if (line.front() == '[' && line.back() == ']') {
                sec = line.substr(1, line.length() - 2);
                continue;
            }
            LumeString k = parseThemeKey(line);
            LumeString v = parseThemeVal(line);
            if (sec == "theme") {
                if (k == "name") outTheme.name = v;
                else if (k == "font_name") outTheme.font_name = v;
                else if (k == "font_size") outTheme.font_size = StrToIntA(v.c_str());
                else if (k == "tab_radius") outTheme.tab_radius = StrToIntA(v.c_str());
                else if (k == "btn_radius") outTheme.btn_radius = StrToIntA(v.c_str());
                else if (k == "tab_width") outTheme.tab_width = StrToIntA(v.c_str());
            }
            else if (sec == "pages") {
                outTheme.pages[k] = v;
            }
            else if (sec == "startpage") {
                if (k == "main_pic") outTheme.startpage_pic = v;
                else if (k == "LUME" || k == "logo_color") outTheme.startpage_logo = v;
            }
            else if (sec == "tabs") {
                if (k == "bar_bg") outTheme.tab_bar_bg = HTP::Color::fromHex(v.c_str());
                else if (k == "active_bg") outTheme.tab_active_bg = HTP::Color::fromHex(v.c_str());
                else if (k == "active_text") outTheme.tab_active_text = HTP::Color::fromHex(v.c_str());
                else if (k == "active_border") outTheme.tab_active_border = HTP::Color::fromHex(v.c_str());
                else if (k == "inactive_bg") outTheme.tab_inactive_bg = HTP::Color::fromHex(v.c_str());
                else if (k == "inactive_text") outTheme.tab_inactive_text = HTP::Color::fromHex(v.c_str());
                else if (k == "hover_bg") outTheme.tab_hover_bg = HTP::Color::fromHex(v.c_str());
                else if (k == "border") outTheme.tab_border = HTP::Color::fromHex(v.c_str());
                else if (k == "bottom_line") outTheme.tab_bottom_line = HTP::Color::fromHex(v.c_str());
                else if (k == "close_hover") outTheme.tab_close_hover = HTP::Color::fromHex(v.c_str());
                else if (k == "close_bg_hover") outTheme.tab_close_bg_hover = HTP::Color::fromHex(v.c_str());
            }
            else if (sec == "toolbar") {
                if (k == "bg") outTheme.toolbar_bg = HTP::Color::fromHex(v.c_str());
                else if (k == "btn_bg") outTheme.btn_bg = HTP::Color::fromHex(v.c_str());
                else if (k == "btn_text") outTheme.btn_text = HTP::Color::fromHex(v.c_str());
                else if (k == "btn_border") outTheme.btn_border = HTP::Color::fromHex(v.c_str());
                else if (k == "btn_hover") outTheme.btn_hover = HTP::Color::fromHex(v.c_str());
            }
            else if (sec == "address") {
                if (k == "bg") outTheme.address_bg = HTP::Color::fromHex(v.c_str());
                else if (k == "text") outTheme.address_text = HTP::Color::fromHex(v.c_str());
                else if (k == "border") outTheme.address_border = HTP::Color::fromHex(v.c_str());
            }
            else if (sec == "status") {
                if (k == "bg") outTheme.status_bg = HTP::Color::fromHex(v.c_str());
                else if (k == "text") outTheme.status_text = HTP::Color::fromHex(v.c_str());
            }
        }
        size_t ls = fullPath.find_last_of("\\/");
        outTheme.theme_dir = (ls != LumeString::npos) ? fullPath.substr(0, ls + 1) : "";
        LumeString fname = (ls != LumeString::npos) ? fullPath.substr(ls + 1) : fullPath;
        size_t dot = fname.find_last_of('.');
        outTheme.theme_id = (dot != LumeString::npos) ? fname.substr(0, dot) : fname;
        outTheme.updateBrushes();
        return true;
    }
    LumeString getThemePagePath(const LumeString& pageName) {
        auto it = g_theme.pages.find(pageName);
        if (it == g_theme.pages.end()) return "";
        LumeString rel = it->second;
        LumeString tDir = getThemesDir();
        if (!g_theme.theme_id.empty()) {
            LumeString p = tDir + "pages\\" + g_theme.theme_id + "\\" + rel;
            if (GetFileAttributesA(p.c_str()) != INVALID_FILE_ATTRIBUTES) return p;
        }
        LumeString p_pages = tDir + "pages\\" + rel;
        if (GetFileAttributesA(p_pages.c_str()) != INVALID_FILE_ATTRIBUTES) return p_pages;
        LumeString p_root = g_theme.theme_dir + rel;
        if (GetFileAttributesA(p_root.c_str()) != INVALID_FILE_ATTRIBUTES) return p_root;
        if (GetFileAttributesA(rel.c_str()) != INVALID_FILE_ATTRIBUTES) return rel;

        return "";
    }
    void scanThemes() {
        createDefaultThemesIfEmpty();
        g_themeFiles.clear();
        g_themeNames.clear();
        LumeString dir = getThemesDir();
        WIN32_FIND_DATAA fd = {};
        HANDLE h = FindFirstFileA((dir + "*.xtheme").c_str(), &fd);
        if (h == INVALID_HANDLE_VALUE) return;
        do {
            if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                LumeString full = dir + fd.cFileName;
                LumeTheme tmp;
                tmp.name = fd.cFileName;
                loadThemeFile(full, tmp);
                g_themeFiles.push_back(full);
                g_themeNames.push_back(tmp.name);
            }
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
    void applyTheme(int idx) {
        if (idx < 0 || idx >= (int)g_themeFiles.size()) return;
        g_curThemeIdx = idx;
        loadThemeFile(g_themeFiles[idx], g_theme);
        if (g_mainWnd) {
            RECT cr; GetClientRect(g_mainWnd, &cr);
            SendMessage(g_mainWnd, WM_SIZE, 0, MAKELPARAM(cr.right, cr.bottom));
            RedrawWindow(g_mainWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_UPDATENOW);
        }
    }
    void init() {
        g_theme.updateBrushes();
        scanThemes();
        if (!g_themeFiles.empty()) {
            applyTheme(0);
        }
    }
}
namespace Net {
    struct URL {
        LumeString proto, host, path;
        int port = 80;
        static URL parse(const LumeString& s) {
            URL u;
            LumeWString wurl = utf8_to_wstring(s);
            URL_COMPONENTSW uc = { sizeof(URL_COMPONENTSW) };
            uc.dwSchemeLength = (DWORD)-1;
            uc.dwHostNameLength = (DWORD)-1;
            uc.dwUrlPathLength = (DWORD)-1;
            if (WinHttpCrackUrl(wurl.c_str(), (DWORD)wurl.length(), 0, &uc)) {
                if (uc.dwSchemeLength > 0)
                    u.proto = wstring_to_utf8(LumeWString(uc.lpszScheme, uc.dwSchemeLength));
                else
                    u.proto = "http";
                if (uc.dwHostNameLength > 0)
                    u.host = wstring_to_utf8(LumeWString(uc.lpszHostName, uc.dwHostNameLength));
                if (uc.dwUrlPathLength > 0)
                    u.path = wstring_to_utf8(LumeWString(uc.lpszUrlPath, uc.dwUrlPathLength));
                else
                    u.path = "/";
                u.port = uc.nPort;
            }
            else {
                u.proto = "http";
                u.path = "/";
                u.host = s;
                u.port = 80;
            }
            return u;
        }
    };
    struct Resp {
        int code = 0;
        LumeString body, error;
        bool ok = false;
    };
    Resp fetchEx(const URL& url, const LumeString& method, const LumeString& headers, const LumeString& postData, bool verifyCert = false) {
        Resp resp;
        wchar_t whost[1024];
        MultiByteToWideChar(CP_UTF8, 0, url.host.c_str(), -1, whost, 1024);
        wchar_t wpath[2048];
        MultiByteToWideChar(CP_UTF8, 0, url.path.c_str(), -1, wpath, 2048);
        LumeWString wmethod = utf8_to_wstring(method);
        HINTERNET hSession = WinHttpOpen(L"Lume Browser Engine", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
        if (!hSession) {
            resp.error = "WinHttpOpen failed";
            return resp;
        }
        HINTERNET hConnect = WinHttpConnect(hSession, whost, url.port, 0);
        if (!hConnect) {
            WinHttpCloseHandle(hSession);
            resp.error = "WinHttpConnect failed";
            return resp;
        }
        DWORD flags = (url.proto == "https") ? WINHTTP_FLAG_SECURE : 0;
        HINTERNET hRequest = WinHttpOpenRequest(hConnect, wmethod.c_str(), wpath, NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, flags);
        if (!hRequest) {
            WinHttpCloseHandle(hConnect);
            WinHttpCloseHandle(hSession);
            resp.error = "WinHttpOpenRequest failed";
            return resp;
        }
        if (flags & WINHTTP_FLAG_SECURE) {
            if (!verifyCert) {
                DWORD secFlags = SECURITY_FLAG_IGNORE_UNKNOWN_CA | SECURITY_FLAG_IGNORE_CERT_CN_INVALID | SECURITY_FLAG_IGNORE_CERT_DATE_INVALID;
                WinHttpSetOption(hRequest, WINHTTP_OPTION_SECURITY_FLAGS, &secFlags, sizeof(secFlags));
            }
        }
        LumeWString wheaders = utf8_to_wstring(headers);
        const wchar_t* pHeaders = headers.empty() ? WINHTTP_NO_ADDITIONAL_HEADERS : wheaders.c_str();
        DWORD hLen = headers.empty() ? 0 : (DWORD)wheaders.length();
        LPVOID pData = postData.empty() ? WINHTTP_NO_REQUEST_DATA : (LPVOID)postData.data();
        DWORD dLen = (DWORD)postData.size();
        bool bResults = WinHttpSendRequest(hRequest, pHeaders, hLen, pData, dLen, dLen, 0);
        if (bResults) bResults = WinHttpReceiveResponse(hRequest, NULL);
        if (bResults) {
            DWORD dwStatusCode = 0;
            DWORD dwSize = sizeof(dwStatusCode);
            WinHttpQueryHeaders(hRequest, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &dwStatusCode, &dwSize, WINHTTP_NO_HEADER_INDEX);
            resp.code = dwStatusCode;
            resp.ok = (resp.code >= 200 && resp.code < 400);
            DWORD dwDownloaded = 0;
            do {
                dwSize = 0;
                if (!WinHttpQueryDataAvailable(hRequest, &dwSize)) break;
                if (dwSize == 0) break;
                LumeVector<char> buffer(dwSize);
                if (WinHttpReadData(hRequest, (LPVOID)buffer.data(), dwSize, &dwDownloaded)) {
                    resp.body.append(buffer.data(), dwDownloaded);
                }
            } while (dwSize > 0);
        }
        else {
            resp.error = "HTTP Connection failed";
        }
        WinHttpCloseHandle(hRequest);
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        return resp;
    }
    inline Resp fetch(const URL& url, bool verifyCert = false) {
        return fetchEx(url, "GET", "", "", verifyCert);
    }
    inline Resp fetchUrl(const LumeString& u) {
        return fetch(URL::parse(u));
    }
}
namespace AsyncNet {
    struct DLState {
        int status = 0;
        LumeString localPath;
        size_t downloadedBytes = 0;
        size_t totalBytes = 0;
    };
    LumeMap<LumeString, DLState> g_downloads;
    LumeMutex g_dlMutex;
    LumeString getTempDir() {
        char ep[MAX_PATH] = {};
        GetModuleFileNameA(nullptr, ep, MAX_PATH);
        LumeString dir = ep;
        auto ls = dir.find_last_of("\\/");
        dir = (ls != LumeString::npos) ? dir.substr(0, ls + 1) : ".\\";
        LumeString td = dir + "temp\\";
        CreateDirectoryA(td.c_str(), nullptr);
        return td;
    }
    void startDownload(const LumeString& urlStr, const LumeString& filename) {
        if (filename.find("..") != LumeString::npos || filename.find('/') != LumeString::npos || filename.find('\\') != LumeString::npos) {
            return;
        }
        {
            LumeLockGuard<LumeMutex> lock(g_dlMutex);
            g_downloads[urlStr] = {0, "", 0, 0};
        }
        LumeThread::RunAsync([urlStr, filename]() {
            Net::URL url = Net::URL::parse(urlStr);
            LumeString outPath = getTempDir() + filename;
            auto setError = [&]() {
                LumeLockGuard<LumeMutex> lock(g_dlMutex);
                g_downloads[urlStr].status = -1;
            };
            HINTERNET hSession = WinHttpOpen(L"Lume Download Agent", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
            if (!hSession) {
                setError();
                return;
            }
            HINTERNET hConnect = WinHttpConnect(hSession, utf8_to_wstring(url.host).c_str(), url.port, 0);
            if (!hConnect) {
                WinHttpCloseHandle(hSession);
                setError();
                return;
            }
            DWORD flags = (url.proto == "https") ? WINHTTP_FLAG_SECURE : 0;
            HINTERNET hRequest = WinHttpOpenRequest(hConnect, L"GET", utf8_to_wstring(url.path).c_str(), NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, flags);
            if (!hRequest) {
                WinHttpCloseHandle(hConnect);
                WinHttpCloseHandle(hSession);
                setError();
                return;
            }
            if (flags & WINHTTP_FLAG_SECURE) {
                DWORD secFlags = SECURITY_FLAG_IGNORE_UNKNOWN_CA | SECURITY_FLAG_IGNORE_CERT_CN_INVALID | SECURITY_FLAG_IGNORE_CERT_DATE_INVALID;
                WinHttpSetOption(hRequest, WINHTTP_OPTION_SECURITY_FLAGS, &secFlags, sizeof(secFlags));
            }
            bool bResults = WinHttpSendRequest(hRequest, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0);
            if (bResults) bResults = WinHttpReceiveResponse(hRequest, NULL);
            if (bResults) {
                DWORD statusCode = 0, sz = sizeof(statusCode);
                WinHttpQueryHeaders(hRequest, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &statusCode, &sz, WINHTTP_NO_HEADER_INDEX);
                if (statusCode >= 400) {
                    WinHttpCloseHandle(hRequest);
                    WinHttpCloseHandle(hConnect);
                    WinHttpCloseHandle(hSession);
                    setError();
                    return;
                }
                DWORD contentLength = 0;
                sz = sizeof(contentLength);
                WinHttpQueryHeaders(hRequest, WINHTTP_QUERY_CONTENT_LENGTH | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &contentLength, &sz, WINHTTP_NO_HEADER_INDEX);
                {
                    LumeLockGuard<LumeMutex> lock(g_dlMutex);
                    g_downloads[urlStr].totalBytes = contentLength;
                }
                LumeWString wOutPath = utf8_to_wstring(outPath);
                HANDLE hFile = CreateFileW(wOutPath.c_str(), GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
                if (hFile == INVALID_HANDLE_VALUE) {
                    WinHttpCloseHandle(hRequest);
                    WinHttpCloseHandle(hConnect);
                    WinHttpCloseHandle(hSession);
                    setError();
                    return;
                }
                DWORD dwSize = 0, dwDownloaded = 0;
                bool downloadFailed = false;
                do {
                    if (InterlockedCompareExchange(&g_isShuttingDown, 0, 0) != 0) {
                        downloadFailed = true;
                        break;
                    }
                    if (!WinHttpQueryDataAvailable(hRequest, &dwSize)) {
                        downloadFailed = true;
                        break;
                    }
                    if (dwSize == 0) break;

                    LumeVector<char> buffer(dwSize);
                    if (WinHttpReadData(hRequest, (LPVOID)buffer.data(), dwSize, &dwDownloaded)) {
                        DWORD bytesWritten = 0;
                        WriteFile(hFile, buffer.data(), dwDownloaded, &bytesWritten, NULL);
                        LumeLockGuard<LumeMutex> lock(g_dlMutex);
                        g_downloads[urlStr].downloadedBytes += dwDownloaded;
                    }
                    else {
                        downloadFailed = true;
                        break;
                    }
                } while (dwSize > 0);
                CloseHandle(hFile);
                if (downloadFailed) {
                    DeleteFileW(wOutPath.c_str());
                    setError();
                }
                else {
                    LumeLockGuard<LumeMutex> lock(g_dlMutex);
                    g_downloads[urlStr].status = 1;
                    g_downloads[urlStr].localPath = outPath;
                }
                {
                    LumeLockGuard<LumeMutex> lock(g_dlMutex);
                    g_downloads[urlStr].status = 1;
                    g_downloads[urlStr].localPath = outPath;
                }
            }
            else {
                setError();
            }
            WinHttpCloseHandle(hRequest);
            WinHttpCloseHandle(hConnect);
            WinHttpCloseHandle(hSession);
        });
    }
}
void updateTabTitle(int idx);
namespace WasmEngine {
    int load(const LumeString& wasmBytes);
    int call(int inst_id, const char* func, int num_args, unsigned __int64* args, int num_results, unsigned __int64* results);
}
namespace Bindings {
    extern LumeMap<LumeString, LumeString> g_texts;
    void alert(const char* msg);
    void navigate(const char* url);
    void refresh();
    bool is_fullscreen();
    void fullscreen_canvas(const char* id, int enter);
    void set_prop(const char* id, const char* prop, const char* val);
    const char* get_node_prop(const char* id, const char* prop, const char* def);
    void set_inner_htp(const char* id, const char* htp);
    void set_text(const char* id, const char* t);
    const char* get_text(const char* id);
    void set_offset_y(const char* id, int o);
    int get_offset_y(const char* id);
    void set_shimmer(const char* id, float s);
    void on_click(const char* id, LumeAction action);
    void on_right_click(const char* id, LumeAction action);
    void fire_click(const char* id);
    void fire_right_click(const char* id);
    bool is_key_pressed(int vk);
    bool is_key_released(int vk);
    bool key_down(int vk);
    void get_mouse(int* x, int* y);
    void get_mouse_delta(int* dx, int* dy);
    int get_mouse_wheel();
    bool capture_mouse(const char* id, int mode);
    void get_canvas_mouse(const char* id, int* x, int* y);
    void release_mouse();
    bool is_mouse_captured();
    bool window_active();
    const char* get_input(const char* id);
    void set_input(const char* id, const char* t);
    void http_request(const char* url, LumeString& out_body, int& out_code);
    void http_request(const char* url, LumeString& out_body, int& out_code, const char* method, const char* headers, const char* body);
    void reset();
}
namespace Script {
    extern lua_State* g_L;
    void exec(const LumeString& code);
}
#define SAFE_PLUGIN_CALL(call, error_msg) \
    __try { \
        call; \
    } __except (EXCEPTION_EXECUTE_HANDLER) { \
        consoleLog(LumeString("[PLUGIN EXCEPT] ") + error_msg); \
    }
namespace HTP {
    extern LumeMap<LumeString, LumeSharedPtr<HTP::Elem>> g_domIdMap;
}
using HTP::g_domIdMap;
extern HTP::Doc g_doc;
extern LumeString g_curUrl;
struct TabContext;
extern LumeVector<TabContext*> g_tabs;
bool removeNodeRecursive(LumeSharedPtr<HTP::Elem> parent, const LumeString& targetId) {
    if (!parent) return false;
    for (size_t i = 0; i < parent->children.size(); ++i) {
        if (parent->children[i]->props.get("id") == targetId) {
            parent->children.erase(parent->children.begin() + i);
            return true;
        }
        if (removeNodeRecursive(parent->children[i], targetId)) {
            return true;
        }
    }
    return false;
}
namespace Plugins {
    LumeMap<LumeString, CustomProtocolHandler> g_protocols;
    void hostRegisterProtocolEngine(CustomProtocolHandler handler) {
        g_protocols[handler.scheme] = handler;
    }
    LumeMap<LumeString, void(*)(const char*)> g_scriptEngines;
    void hostRegisterScriptEngine(const char* lang, void (*exec_fn)(const char*)) {
        if (lang && exec_fn) {
            g_scriptEngines[lang] = exec_fn;
        }
    }
    struct LoadedPlugin {
        LumeString name, path;
        HMODULE hModule = nullptr;
        lume_plugin_init_fn initFn = nullptr;
        bool enabled = true;
    };
    struct DynamicPlugin {
        LumeString url, localPath, originHost;
        bool isUnsafe;
        HMODULE hModule = nullptr;
        bool enabled = true;
    };
    static LumeVector<LoadedPlugin> g_plugins;
    static LumeVector<DynamicPlugin> g_dynPlugins;
    static LumeHostAPI g_hostAPI = {};
    static HWND hostGetMainHwnd() {return g_mainWnd;}
    static LumeString g_currentPluginNamespace;
    static LumeString extractPluginNamespace(const LumeString& filename) {
        LumeString id = filename;
        size_t dot = id.find_last_of('.');
        if (dot != LumeString::npos) id = id.substr(0, dot);
        for (size_t i = 0; i < id.length(); ++i) {
            char c = id[i];
            if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_')) {
                id[i] = '_';
            }
        }
        if (id.empty() || (id[0] >= '0' && id[0] <= '9')) id = "plugin_" + id;
        return id;
    }
    static void hostInvalidateContent() {
        invalidateContent();
    }
    static void hostSetStatus(const char* t) {
        setStatus(t ? t : "");
    }
    static void hostNavigateTo(const char* u) {
        if (u) navigateTo(u);
    }
    LumeMap<LumeString, CustomTagHandler> g_customTags;
    LumeMap<LumeString, CustomPageHandler> g_customPages;
    CustomPageHandler* g_activeCustomEngine = nullptr;
    CustomProtocolHandler* g_activeProtocol = nullptr;
    void* g_activeCustomPageContext = nullptr;
    const char* hostGetNodeProp(HTP_NodeHandle node, const char* key, const char* def) {
        if (!node) return def;
        auto e = (HTP::Elem*)node;
        return e->props.get(key, def);
    }
    int hostGetNodePropInt(HTP_NodeHandle node, const char* key, int def) {
        if (!node) return def;
        auto e = (HTP::Elem*)node;
        return e->props.getInt(key, def);
    }
    void hostRegisterTag(CustomTagHandler handler) {
        g_customTags[handler.tag_name] = handler;
    }
    void hostRegisterPageEngine(CustomPageHandler handler) {
        g_customPages[handler.extension] = handler;
    }
    static void hostAlert(const char* msg) {
        MessageBoxU(g_mainWnd, msg ? msg : "", "Lume Plugin", MB_OK | MB_ICONINFORMATION);
    }
    static int hostGlBegin(const char* id, int w, int h) {
        return GLCanvas::beginRender(id, w, h) ? 1 : 0;
    }
    static void hostGlEnd(const char* id) {
        GLCanvas::endRender(id);
    }
    static void hostGlPlace(const char* id, int x, int y, int w, int h, int scroll_y) {
        GLCanvas::place(id, x, TOOLBAR_H + y, w, h, scroll_y, TOOLBAR_H);
    }
    static int hostWasmLoad(const char* bytes, size_t len) {
        if (!bytes || len == 0) return -1;
        return WasmEngine::load(LumeString(bytes, len));
    }
    static int hostGlGetContext(const char* id, HDC* out_hdc, HGLRC* out_hglrc) {
        if (!id) return 0;
        return GLCanvas::getContext(id, out_hdc, out_hglrc) ? 1 : 0;
    }
    static LumeVector<void(*)()> g_onResetCallbacks;
    static void hostRegisterOnReset(void (*callback)()) {
        if (callback) g_onResetCallbacks.push_back(callback);
    }
    static LumeVector<lume_frame_cb> g_frameCallbacks;
    static void hostRegisterFrameHook(lume_frame_cb cb) {
        if (cb) g_frameCallbacks.push_back(cb);
    }
    static HTP_NodeHandle hostGetNodeById(const char* id) {
        if (!id || !id[0]) return nullptr;
        auto it = HTP::g_domIdMap.find(id);
        return (it != HTP::g_domIdMap.end()) ? (HTP_NodeHandle)it->second.get() : nullptr;
    }
    static void hostSetNodeTextFast(HTP_NodeHandle node, const char* text) {
        if (!node || !text) return;
        auto e = (HTP::Elem*)node;
        const char* id = e->props.get("id");
        if (id && id[0]) {
            Bindings::g_texts[id] = text;
        }
        bool found = false;
        for (auto& pair : e->props.d) {
            if (pair.first == "content") {
                pair.second = text;
                found = true;
                break;
            }
        }
        if (!found) e->props.d.push_back({"content", text});
        invalidateDOM();
    }
    void reboot();
    static HTP_NodeHandle hostGetDomRoot() {return g_doc.root.get();}
    static int hostGetNodeChildrenCount(HTP_NodeHandle node) {
        if (!node) return 0;
        return (int)((HTP::Elem*)node)->children.size();
    }
    static HTP_NodeHandle hostGetNodeChild(HTP_NodeHandle node, int index) {
        if (!node) return nullptr;
        auto e = (HTP::Elem*)node;
        if (index >= 0 && index < e->children.size()) return e->children[index].get();
        return nullptr;
    }
    static void hostSetNodeProp(HTP_NodeHandle node, const char* key, const char* val) {
        if (!node) return;
        auto e = (HTP::Elem*)node;
        bool found = false;
        for (auto& pair : e->props.d) {
            if (pair.first == key) {
                pair.second = val;
                found = true;
                break;
            }
        }
        if (!found) e->props.d.push_back({key, val});
        if (fast_streq(key, "content")) {
            const char* id = e->props.get("id", "");
            if (id[0] != '\0') {
                Bindings::g_texts[id] = val;
            }
        }
    }
    static void host_http_request(const char* url, char** out_body, int* out_code) {
        LumeString body;
        Bindings::http_request(url, body, *out_code);
        if (!body.empty()) {
            *out_body = (char*)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, body.length() + 1);
            lstrcpyA(*out_body, body.c_str());
        }
        else {
            *out_body = nullptr;
        }
    }
    static void host_free_string(char* s) {
        if (s) HeapFree(GetProcessHeap(), 0, s);
    }
    static int host_is_key_pressed(int vk) {
        return Bindings::is_key_pressed(vk) ? 1 : 0;
    }
    static int host_is_key_released(int vk) {
        return Bindings::is_key_released(vk) ? 1 : 0;
    }
    static int host_key_down(int vk) {
        return Bindings::key_down(vk) ? 1 : 0;
    }
    static int host_capture_mouse(const char* id, int mode) {
        return Bindings::capture_mouse(id, mode) ? 1 : 0;
    }
    static int host_is_mouse_captured() {
        return Bindings::is_mouse_captured() ? 1 : 0;
    }
    static int host_is_fullscreen() {
        return Bindings::is_fullscreen() ? 1 : 0;
    }
    static int host_window_active() {
        return Bindings::window_active() ? 1 : 0;
    }
    static void host_register_click_handler(const char* id, void(*cb)(void*), void* ctx) {
        Bindings::on_click(id, LumeAction(cb, ctx));
    }
    static void host_register_right_click_handler(const char* id, void(*cb)(void*), void* ctx) {
        Bindings::on_right_click(id, LumeAction(cb, ctx));
    }
    static void host_lua_setglobal(lua_State* L, const char* name) {
        if (!g_currentPluginNamespace.empty()) {
            const char* ns = g_currentPluginNamespace.c_str();
            lua_getglobal(L, ns);
            if (!lua_istable(L, -1)) {
                lua_pop(L, 1);
                lua_newtable(L);
                lua_pushvalue(L, -1);
                lua_setglobal(L, ns);
            }
            lua_pushvalue(L, -2);
            lua_setfield(L, -2, name);
            lua_pop(L, 1);
        }
        lua_setglobal(L, name);
    }
    static void hostExecScript(const char* code) {
        if (code) Script::exec(code);
    }
    static void hostSetPageTitle(const char* title) {
        if (title) {
            g_doc.title = title;
            updateTabTitle(g_tabIdx);
        }
    }
    static double hostGetTime(void) {
        return getHighResTime();
    }
    static unsigned int hostGlLoadTexture(const char* path) {
        if (!path || !*path) return 0;
        wchar_t wpath[MAX_PATH];
        MultiByteToWideChar(CP_UTF8, 0, path, -1, wpath, MAX_PATH);
        Gdiplus::Bitmap bmp(wpath);
        if (bmp.GetLastStatus() != Gdiplus::Ok) return 0;
        int w = bmp.GetWidth();
        int h = bmp.GetHeight();
        LumeVector<unsigned char> pixels(w * h * 4);
        Gdiplus::Rect rect(0, 0, w, h);
        Gdiplus::BitmapData bmpData;
        bmp.LockBits(&rect, Gdiplus::ImageLockModeRead, PixelFormat32bppARGB, &bmpData);
        const unsigned char* src = (const unsigned char*)bmpData.Scan0;
        int stride = bmpData.Stride;
        for (int y = 0; y < h; y++) {
            for (int x = 0; x < w; x++) {
                int i = y * stride + x * 4;
                int p = (y * w + x) * 4;
                pixels[p + 0] = src[i + 2];
                pixels[p + 1] = src[i + 1];
                pixels[p + 2] = src[i + 0];
                pixels[p + 3] = src[i + 3];
            }
        }
        bmp.UnlockBits(&bmpData);
        GLuint texID = 0;
        glGenTextures(1, &texID);
        glBindTexture(GL_TEXTURE_2D, texID);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
        return (unsigned int)texID;
    }
    static void hostDownloadAsync(const char* url, const char* filename) {
        if (url && filename) AsyncNet::startDownload(url, filename);
    }
    static char* hostReadFile(const char* path, size_t* out_len) {
        if (!path) return nullptr;
        LumeString s = fastReadFile(path);
        if (s.empty()) {
            if (out_len) *out_len = 0;
            return nullptr;
        }
        char* buf = (char*)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, s.size() + 1);
        if (buf) {
            memcpy(buf, s.data(), s.size());
            buf[s.size()] = 0;
            if (out_len) *out_len = s.size();
        }
        return buf;
    }
    static void hostClipboardSet(const char* text) {
        if (!text || !g_mainWnd) return;
        if (OpenClipboard(g_mainWnd)) {
            EmptyClipboard();
            int len = lstrlenA(text);
            HGLOBAL hg = GlobalAlloc(GMEM_MOVEABLE, len + 1);
            if (hg) {
                memcpy(GlobalLock(hg), text, len + 1);
                GlobalUnlock(hg);
                SetClipboardData(CF_TEXT, hg);
            }
            CloseClipboard();
        }
    }
    static char* hostClipboardGet(void) {
        if (!g_mainWnd) return nullptr;
        char* res = nullptr;
        if (OpenClipboard(g_mainWnd)) {
            HANDLE h = GetClipboardData(CF_TEXT);
            if (h) {
                const char* cl = (const char*)GlobalLock(h);
                if (cl) {
                    int len = lstrlenA(cl);
                    res = (char*)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, len + 1);
                    if (res) memcpy(res, cl, len + 1);
                    GlobalUnlock(h);
                }
            }
            CloseClipboard();
        }
        return res;
    }
    static int hostWasmCall(int inst_id, const char* func, int num_args, unsigned __int64* args, int num_results, unsigned __int64* results) {
        return WasmEngine::call(inst_id, func, num_args, args, num_results, results);
    }
    static void safe_lua_pushboolean(lua_State* L, int b) {
        if (L) lua_pushboolean(L, b);
    }
    static void safe_lua_pushnumber(lua_State* L, lua_Number n) {
        if (L) lua_pushnumber(L, n);
    }
    static const char* safe_lua_pushstring(lua_State* L, const char* s) {
        if (L && s) return lua_pushstring(L, s);
        return nullptr;
    }
    static void safe_lua_createtable(lua_State* L, int narr, int nrec) {
        if (L) lua_createtable(L, narr, nrec);
    }
    static void safe_lua_setfield(lua_State* L, int idx, const char* k) {
        if (L && k) lua_setfield(L, idx, k);
    }
    static void safe_lua_setglobal(lua_State* L, const char* name) {
        if (L && name) host_lua_setglobal(L, name);
    }
    static void safe_set_node_prop(HTP_NodeHandle node, const char* key, const char* val) {
        if (node && key && val) hostSetNodeProp(node, key, val);
    }
    static const char* safe_get_node_prop(HTP_NodeHandle node, const char* key, const char* def) {
        if (!node || !key) return def;
        return hostGetNodeProp(node, key, def);
    }
    namespace PluginServices {
        static LumeMap<LumeString, void*> g_services;
        int hostPublishService(const char* name, void* service_table) {
            if (!name || !service_table) return 0;
            g_services[name] = service_table;
            consoleLog(LumeString("[ServiceRegistry] Registered service: ") + name);
            return 1;
        }
        void* hostGetService(const char* name) {
            if (!name) return nullptr;
            auto it = g_services.find(name);
            return (it != g_services.end()) ? it->second : nullptr;
        }
    }
    void initHostAPI() {
        g_hostAPI.get_main_hwnd = hostGetMainHwnd;
        g_hostAPI.invalidate_content = Bindings::refresh;
        g_hostAPI.set_status = hostSetStatus;
        g_hostAPI.navigate_to = Bindings::navigate;
        g_hostAPI.alert = Bindings::alert;
        g_hostAPI.api_version = 4;
        g_hostAPI.p_luaL_checknumber = luaL_checknumber;
        g_hostAPI.p_luaL_checkinteger = luaL_checkinteger;
        g_hostAPI.p_luaL_optinteger = luaL_optinteger;
        g_hostAPI.p_luaL_optnumber = luaL_optnumber;
        g_hostAPI.p_luaL_optlstring = luaL_optlstring;
        g_hostAPI.p_luaL_checklstring = luaL_checklstring;
        g_hostAPI.p_lua_pushnumber = safe_lua_pushnumber;
        g_hostAPI.p_lua_pushboolean = safe_lua_pushboolean;
        g_hostAPI.p_lua_pushstring = safe_lua_pushstring;
        g_hostAPI.p_lua_pushcclosure = lua_pushcclosure;
        g_hostAPI.p_lua_pushnil = lua_pushnil;
        g_hostAPI.p_lua_pushvalue = lua_pushvalue;
        g_hostAPI.p_lua_pushlightuserdata = lua_pushlightuserdata;
        g_hostAPI.p_lua_setglobal = safe_lua_setglobal;
        g_hostAPI.p_lua_type = lua_type;
        g_hostAPI.p_lua_rawgeti = lua_rawgeti;
        g_hostAPI.p_lua_tonumberx = lua_tonumberx;
        g_hostAPI.p_lua_toboolean = lua_toboolean;
        g_hostAPI.p_lua_touserdata = lua_touserdata;
        g_hostAPI.p_lua_settop = lua_settop;
        g_hostAPI.p_lua_gettop = lua_gettop;
        g_hostAPI.p_lua_createtable = safe_lua_createtable;
        g_hostAPI.p_lua_setfield = safe_lua_setfield;
        g_hostAPI.get_node_prop = safe_get_node_prop;
        g_hostAPI.get_node_prop_int = hostGetNodePropInt;
        g_hostAPI.set_node_prop = safe_set_node_prop;
        g_hostAPI.get_dom_root = hostGetDomRoot;
        g_hostAPI.get_node_children_count = hostGetNodeChildrenCount;
        g_hostAPI.get_node_child = hostGetNodeChild;
        g_hostAPI.register_tag = hostRegisterTag;
        g_hostAPI.register_page_engine = hostRegisterPageEngine;
        g_hostAPI.register_protocol_engine = hostRegisterProtocolEngine;
        g_hostAPI.register_on_reset = hostRegisterOnReset;
        g_hostAPI.register_script_engine = hostRegisterScriptEngine;
        g_hostAPI.gl_begin_render = hostGlBegin;
        g_hostAPI.gl_end_render = hostGlEnd;
        g_hostAPI.gl_place = hostGlPlace;
        g_hostAPI.gl_get_context = hostGlGetContext;
        g_hostAPI.wasm_load = hostWasmLoad;
        g_hostAPI.wasm_call = hostWasmCall;
        g_hostAPI.b_set_prop = Bindings::set_prop;
        g_hostAPI.b_set_inner_htp = Bindings::set_inner_htp;
        g_hostAPI.b_set_text = Bindings::set_text;
        g_hostAPI.b_get_text = Bindings::get_text;
        g_hostAPI.b_set_offset_y = Bindings::set_offset_y;
        g_hostAPI.b_get_offset_y = Bindings::get_offset_y;
        g_hostAPI.b_set_shimmer = Bindings::set_shimmer;
        g_hostAPI.b_fire_click = Bindings::fire_click;
        g_hostAPI.b_fire_right_click = Bindings::fire_right_click;
        g_hostAPI.b_register_click_handler = host_register_click_handler;
        g_hostAPI.b_register_right_click_handler = host_register_right_click_handler;
        g_hostAPI.b_is_key_pressed = host_is_key_pressed;
        g_hostAPI.b_is_key_released = host_is_key_released;
        g_hostAPI.b_key_down = host_key_down;
        g_hostAPI.b_get_mouse = Bindings::get_mouse;
        g_hostAPI.b_get_mouse_delta = Bindings::get_mouse_delta;
        g_hostAPI.b_get_mouse_wheel = Bindings::get_mouse_wheel;
        g_hostAPI.b_capture_mouse = host_capture_mouse;
        g_hostAPI.b_get_canvas_mouse = Bindings::get_canvas_mouse;
        g_hostAPI.b_release_mouse = Bindings::release_mouse;
        g_hostAPI.b_is_mouse_captured = host_is_mouse_captured;
        g_hostAPI.b_fullscreen_canvas = Bindings::fullscreen_canvas;
        g_hostAPI.b_is_fullscreen = host_is_fullscreen;
        g_hostAPI.b_window_active = host_window_active;
        g_hostAPI.b_get_input = Bindings::get_input;
        g_hostAPI.b_set_input = Bindings::set_input;
        g_hostAPI.b_http_request = host_http_request;
        g_hostAPI.b_free_string = host_free_string;
        g_hostAPI.register_frame_hook = hostRegisterFrameHook;
        g_hostAPI.exec_script = hostExecScript;
        g_hostAPI.set_page_title = hostSetPageTitle;
        g_hostAPI.get_time = hostGetTime;
        g_hostAPI.gl_load_texture = hostGlLoadTexture;
        g_hostAPI.download_async = hostDownloadAsync;
        g_hostAPI.read_file = hostReadFile;
        g_hostAPI.clipboard_set = hostClipboardSet;
        g_hostAPI.clipboard_get = hostClipboardGet;
        g_hostAPI.publish_service = PluginServices::hostPublishService;
        g_hostAPI.get_service = PluginServices::hostGetService;
        g_hostAPI.remove_node_by_id = [](const char* id) -> int {
            if (!id || !g_doc.root) return 0;
            HTP::g_domIdMap.erase(id);
            Bindings::g_texts.erase(id);
            if (removeNodeRecursive(g_doc.root, id)) {
                invalidateDOM();
                return 1;
            }
            return 0;
        };
    }
    void discoverPlugins() {
        wchar_t ep[MAX_PATH] = {};
        GetModuleFileNameW(nullptr, ep, MAX_PATH);
        LumeWString dir = ep;
        auto ls = dir.find_last_of(L"\\/");
        dir = (ls != LumeWString::npos) ? dir.substr(0, ls + 1) : L".\\";
        LumeWString pd = dir + L"plugins\\";
        CreateDirectoryW(pd.c_str(), nullptr);
        WIN32_FIND_DATAW fd = {};
        HANDLE hf = FindFirstFileW((pd + L"*.dll").c_str(), &fd);
        if (hf == INVALID_HANDLE_VALUE) return;
        do {
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
            LoadedPlugin p;
            p.name = wstring_to_utf8(fd.cFileName);
            LumeWString fullWPath = pd + fd.cFileName;
            p.path = wstring_to_utf8(fullWPath);
            p.hModule = LoadLibraryW(fullWPath.c_str());
            if (!p.hModule) continue;
            p.initFn = (lume_plugin_init_fn)GetProcAddress(p.hModule, "lume_plugin_init");
            if (!p.initFn) {
                FreeLibrary(p.hModule);
                continue;
            }
            g_plugins.push_back(p);
        } while (FindNextFileW(hf, &fd));
        FindClose(hf);
    }
    void rescanPlugins() {
        wchar_t ep[MAX_PATH] = {};
        GetModuleFileNameW(nullptr, ep, MAX_PATH);
        LumeWString dir = ep;
        auto ls = dir.find_last_of(L"\\/");
        dir = (ls != LumeWString::npos) ? dir.substr(0, ls + 1) : L".\\";
        LumeWString pd = dir + L"plugins\\";
        CreateDirectoryW(pd.c_str(), nullptr);
        WIN32_FIND_DATAW fd = {};
        HANDLE hf = FindFirstFileW((pd + L"*.dll").c_str(), &fd);
        if (hf == INVALID_HANDLE_VALUE) return;
        do {
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
            LumeString name = wstring_to_utf8(fd.cFileName);
            bool alreadyExists = false;
            for (const auto& p : g_plugins) {
                if (p.name == name) {
                    alreadyExists = true;
                    break;
                }
            }
            if (alreadyExists) continue;
            LoadedPlugin p;
            p.name = name;
            LumeWString fullWPath = pd + fd.cFileName;
            p.path = wstring_to_utf8(fullWPath);
            p.hModule = nullptr;
            p.initFn = nullptr;
            p.enabled = false;
            g_plugins.push_back(p);
        } while (FindNextFileW(hf, &fd));
        FindClose(hf);
    }
    void initAllPlugins(lua_State* L) {
        if (!L) return;
        for (auto& p : g_plugins) {
            if (!p.enabled) continue;
            if (p.hModule) {
                p.initFn = (lume_plugin_init_fn)GetProcAddress(p.hModule, "lume_plugin_init");
                if (p.initFn) {
                    g_currentPluginNamespace = extractPluginNamespace(p.name);
                    SAFE_PLUGIN_CALL(
                        p.initFn(L, &g_hostAPI),
                        LumeString("Crash intercepted in plugin init: ") + p.name
                    );
                    g_currentPluginNamespace.clear();
                }
            }
        }
        for (auto& p : g_plugins) {
            if (!p.enabled || !p.hModule) continue;
            auto postInit = (void(*)(LumeHostAPI*))GetProcAddress(p.hModule, "lume_plugin_post_init");
            if (postInit) {
                SAFE_PLUGIN_CALL(
                    postInit(&g_hostAPI),
                    LumeString("Crash in plugin post_init: ") + p.name
                );
            }
        }
        for (auto& dp : g_dynPlugins) {
            if (!dp.enabled || !dp.hModule) continue;
            auto initFn = (lume_plugin_init_fn)GetProcAddress(dp.hModule, "lume_plugin_init");
            if (initFn) {
                LumeString shortName = dp.url.substr(dp.url.find_last_of('/') + 1);
                g_currentPluginNamespace = extractPluginNamespace(shortName);
                initFn(L, &g_hostAPI);
                g_currentPluginNamespace.clear();
            }
        }
    }
    void checkDynamicUnloads(const LumeString& newUrl) {
        LumeString newHost = Net::URL::parse(newUrl).host;
        for (auto it = g_dynPlugins.begin(); it != g_dynPlugins.end(); ) {
            if (it->isUnsafe && it->originHost != newHost) {
                if (it->hModule) {
                    auto sf = (void(*)())GetProcAddress(it->hModule, "lume_plugin_shutdown");
                    if (sf) sf();
                    FreeLibrary(it->hModule);
                }
                DeleteFileA(it->localPath.c_str());
                it = g_dynPlugins.erase(it);
            }
            else {
                ++it;
            }
        }
    }
    void unloadAll() {
        for (auto& p : g_plugins) {
            if (!p.hModule) continue;
            auto sf = (void(*)())GetProcAddress(p.hModule, "lume_plugin_shutdown");
            if (sf) sf();
            FreeLibrary(p.hModule);
            p.hModule = nullptr;
        }
        g_plugins.clear();
        for (auto& dp : g_dynPlugins) {
            if (dp.hModule) {
                auto sf = (void(*)())GetProcAddress(dp.hModule, "lume_plugin_shutdown");
                if (sf) sf();
                FreeLibrary(dp.hModule);
            }
            DeleteFileA(dp.localPath.c_str());
        }
        g_dynPlugins.clear();
    }
}
namespace ImageCache {
    LumeMap<LumeString, LumeSharedPtr<Gdiplus::Image>> cache;
    LumeMap<LumeString, size_t> imageBytes;
    LumeMap<LumeString, bool> loading;
    LumeVector<LumeString> history;
    LumeMutex mtx;
    size_t totalBytes = 0;
    const size_t MAX_CACHE_BYTES = 32 * 1024 * 1024;
    LumeSharedPtr<Gdiplus::Image> get(const LumeString& url) {
        if (url.empty()) return nullptr;
        {
            LumeLockGuard<LumeMutex> lock(mtx);
            auto it = cache.find(url);
            if (it != cache.end()) return it->second;
            if (loading[url]) return nullptr;
            loading[url] = true;
        }
        LumeThread::RunAsync([url]() {
            LumeSharedPtr<Gdiplus::Image> img;
            if (url.substr(0, 4) == "http") {
                auto r = Net::fetch(Net::URL::parse(url));
                if (r.ok && !r.body.empty()) {
                    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, r.body.size());
                    if (hMem) {
                        void* pData = GlobalLock(hMem);
                        CopyMemory(pData, r.body.data(), r.body.size());
                        GlobalUnlock(hMem);
                        IStream* pStream = nullptr;
                        if (CreateStreamOnHGlobal(hMem, TRUE, &pStream) == S_OK) {
                            img = LumeSharedPtr<Gdiplus::Image>(Gdiplus::Image::FromStream(pStream));
                            pStream->Release();
                        }
                        else {
                            GlobalFree(hMem);
                        }
                    }
                }
            }
            else {
                LumeString path = url;
                if (path.length() > 7 && path.substr(0, 7) == "file://") path = path.substr(7);
                int len = MultiByteToWideChar(CP_UTF8, 0, path.c_str(), -1, NULL, 0);
                LumeWString wpath(len, 0);
                MultiByteToWideChar(CP_UTF8, 0, path.c_str(), -1, &wpath[0], len);
                img = LumeSharedPtr<Gdiplus::Image>(Gdiplus::Image::FromFile(wpath.c_str()));
            }
            if (img && img->GetLastStatus() != Gdiplus::Ok) {
                img = nullptr;
            }
            {
                LumeLockGuard<LumeMutex> lock(mtx);
                cache[url] = img;
                loading[url] = false;
                if (img) {
                    size_t bytes = (size_t)img->GetWidth() * (size_t)img->GetHeight() * 4;
                    imageBytes[url] = bytes;
                    totalBytes += bytes;
                    history.push_back(url);
                    while (totalBytes > MAX_CACHE_BYTES && !history.empty()) {
                        LumeString oldest = history.front();
                        history.erase(history.begin());
                        auto bIt = imageBytes.find(oldest);
                        if (bIt != imageBytes.end()) {
                            totalBytes -= bIt->second;
                            imageBytes.erase(oldest);
                        }
                        cache.erase(oldest);
                    }
                }
            }
            PostMessage(g_mainWnd, WM_UPDATE_CONTENT, 0, 0);
            });
        return nullptr;
    }
    void clear() {
        LumeLockGuard<LumeMutex> lock(mtx);
        cache.clear();
        imageBytes.clear();
        loading.clear();
        history.clear();
        totalBytes = 0;
    }
}
namespace GLCanvas {
    struct GLView {
        LumeString id;
        GLuint fbo = 0;
        GLuint colorTex = 0;
        GLuint depthRbo = 0;
        int x = 0, y = 0, w = 0, h = 0;
        bool valid = false;
    };
    LumeMap<LumeString, LumeSharedPtr<GLView>> g_views;
    inline LumeSharedPtr<GLView> find(const char* id) {
        if (!id) return nullptr;
        auto it = g_views.find(id);
        return it != g_views.end() ? it->second : nullptr;
    }
    inline LumeSharedPtr<GLView> find(const LumeString& id) {
        return find(id.c_str());
    }
    inline LumeSharedPtr<GLView> ensure(const char* id, int w, int h) {
        if (!id || !PageViewportGL::makeCurrent()) return nullptr;
        if (w <= 0) w = 400;
        if (h <= 0) h = 300;
        auto it = g_views.find(id);
        if (it != g_views.end() && it->second && it->second->valid) {
            auto v = it->second;
            if (v->w != w || v->h != h) {
                v->w = w; v->h = h;
                glBindTexture(GL_TEXTURE_2D, v->colorTex);
                glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
                glBindRenderbuffer(GL_RENDERBUFFER, v->depthRbo);
                glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, w, h);
                glBindRenderbuffer(GL_RENDERBUFFER, 0);

                glBindFramebuffer(GL_FRAMEBUFFER, v->fbo);
                glClearColor(0.04f, 0.04f, 0.06f, 1.0f);
                glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
                glBindFramebuffer(GL_FRAMEBUFFER, 0);
            }
            return v;
        }
        auto v = lume_make_shared<GLView>();
        v->id = id; v->w = w; v->h = h;
        glGenFramebuffers(1, &v->fbo);
        glBindFramebuffer(GL_FRAMEBUFFER, v->fbo);
        glGenTextures(1, &v->colorTex);
        glBindTexture(GL_TEXTURE_2D, v->colorTex);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, v->colorTex, 0);
        glGenRenderbuffers(1, &v->depthRbo);
        glBindRenderbuffer(GL_RENDERBUFFER, v->depthRbo);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, w, h);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, v->depthRbo);
        glClearColor(0.04f, 0.04f, 0.06f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        v->valid = true;
        g_views[id] = v;
        return v;
    }
    inline LumeSharedPtr<GLView> ensure(const LumeString& id, int w, int h) {
        return ensure(id.c_str(), w, h);
    }
    inline bool beginRender(const char* id, int w, int h) {
        if (!PageViewportGL::makeCurrent()) return false;
        auto v = ensure(id, w, h);
        if (!v || !v->valid) return false;
        glBindFramebuffer(GL_FRAMEBUFFER, v->fbo);
        glViewport(0, 0, v->w, v->h);
        return true;
    }
    inline bool beginRender(const LumeString& id, int w, int h) {
        return beginRender(id.c_str(), w, h);
    }
    inline void endRender(const char*) {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glFlush();
    }
    inline void endRender(const LumeString&) {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glFlush();
    }
    inline void destroyAll() {
        if (!PageViewportGL::makeCurrent()) return;
        for (auto& kv : g_views) {
            auto& v = kv.second;
            if (v && v->valid) {
                if (v->colorTex) glDeleteTextures(1, &v->colorTex);
                if (v->depthRbo) glDeleteRenderbuffers(1, &v->depthRbo);
                if (v->fbo) glDeleteFramebuffers(1, &v->fbo);
                v->valid = false;
            }
        }
        g_views.clear();
        wglMakeCurrent(nullptr, nullptr);
    }
    inline void place(const char* id, int x, int y, int w, int h, int scrollY, int toolbarH) {
        auto v = find(id);
        if (v) {
            v->x = x;
            v->y = y;
            v->w = w;
            v->h = h;
        }
    }
    inline void place(const LumeString& id, int x, int y, int w, int h, int scrollY, int toolbarH) {
        place(id.c_str(), x, y, w, h, scrollY, toolbarH);
    }
    inline void refresh(const char*) {
        invalidateContent();
    }
    inline void refresh(const LumeString&) {
        invalidateContent();
    }
    inline void moveToFullscreen(const char* id) {
        auto v = find(id);
        if (!v || !g_mainWnd) return;
        RECT cr;
        GetClientRect(g_mainWnd, &cr);
        ensure(id, cr.right, cr.bottom);
        invalidateContent();
    }
    inline void moveToFullscreen(const LumeString& id) {
        moveToFullscreen(id.c_str());
    }
    inline void restoreFromFullscreen(const char*) {
        invalidateContent();
    }
    inline void restoreFromFullscreen(const LumeString&) {
        invalidateContent();
    }
    inline bool getContext(const char*, HDC* out_hdc, HGLRC* out_hglrc) {
        if (out_hdc) *out_hdc = PageViewportGL::getDC();
        if (out_hglrc) *out_hglrc = wglGetCurrentContext();
        return true;
    }
    inline bool getContext(const LumeString& id, HDC* out_hdc, HGLRC* out_hglrc) {
        return getContext(id.c_str(), out_hdc, out_hglrc);
    }
}
void captureCanvasMouse(const char* canvasId, int mode) {
    if (g_mouseCaptured || !canvasId) return;
    auto v = GLCanvas::find(canvasId);
    if (v && v->valid) {
        g_mouseCaptured = true;
        g_captureMode = mode;
        g_ignoreWarpMouse = false;
        lstrcpynA(g_capturedCanvasId, canvasId, 128);
        g_capturedCanvasW = v->w;
        g_capturedCanvasH = v->h;
        g_capturedCanvasX = v->x;
        g_capturedCanvasY = v->y;
        SetCapture(g_mainWnd);
        if (mode == 0 || mode == 1) ShowCursor(FALSE);
        else ShowCursor(TRUE);
        RECT wr;
        GetWindowRect(PageViewportGL::getHwnd(), &wr);
        ClipCursor(&wr);
    }
}
inline void captureCanvasMouse(const LumeString& canvasId, int mode) {
    captureCanvasMouse(canvasId.c_str(), mode);
}
namespace GradientText {
    struct HSV {float h, s, v;};
    static HSV rgb2hsv(HTP::Color c) {
        float r = c.r * 0.003921569f;
        float g = c.g * 0.003921569f;
        float b = c.b * 0.003921569f;
        float max_val = r;
        if (g > max_val) max_val = g;
        if (b > max_val) max_val = b;
        float min_val = r;
        if (g < min_val) min_val = g;
        if (b < min_val) min_val = b;
        float d = max_val - min_val;
        float h = 0.0f;
        if (d != 0.0f) {
            if (max_val == r) h = (g - b) / d + (g < b ? 6.0f : 0.0f);
            else if (max_val == g) h = (b - r) / d + 2.0f;
            else h = (r - g) / d + 4.0f;
            h *= 60.0f;
        }
        return {h, (max_val == 0.0f) ? 0.0f : (d / max_val), max_val};
    }
    struct CacheBuffer {
        HDC dc = nullptr;
        HBITMAP bmp = nullptr;
        HBITMAP oldBmp = nullptr;
        BYTE* bits = nullptr;
        int w = 0, h = 0;
        void ensure(HDC ref, int reqW, int reqH) {
            if (w >= reqW && h >= reqH) return;
            if (dc) {
                SelectObject(dc, oldBmp);
                DeleteObject(bmp);
                DeleteDC(dc);
            }
            w = reqW + 256;
            h = reqH + 128;
            BITMAPINFO bmi = {};
            bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bmi.bmiHeader.biWidth = w;
            bmi.bmiHeader.biHeight = -h;
            bmi.bmiHeader.biPlanes = 1;
            bmi.bmiHeader.biBitCount = 32;
            bmi.bmiHeader.biCompression = BI_RGB;
            dc = CreateCompatibleDC(ref);
            bmp = CreateDIBSection(dc, &bmi, DIB_RGB_COLORS, (void**)&bits, NULL, 0);
            oldBmp = (HBITMAP)SelectObject(dc, bmp);
        }
    };
    static CacheBuffer g_maskBuf;
    static CacheBuffer g_outBuf;
    void cleanupBuffers() {
        if (g_maskBuf.dc) {
            SelectObject(g_maskBuf.dc, g_maskBuf.oldBmp);
            DeleteObject(g_maskBuf.bmp);
            DeleteDC(g_maskBuf.dc);
            g_maskBuf.dc = nullptr;
            g_maskBuf.w = 0;
            g_maskBuf.h = 0;
        }
        if (g_outBuf.dc) {
            SelectObject(g_outBuf.dc, g_outBuf.oldBmp);
            DeleteObject(g_outBuf.bmp);
            DeleteDC(g_outBuf.dc);
            g_outBuf.dc = nullptr;
            g_outBuf.w = 0;
            g_outBuf.h = 0;
        }
    }
    static LumeVector<HTP::Color> g_gradLine;
    void draw(HDC dc, const LumeString& text, HFONT font, int x, int y, HTP::Color c1, HTP::Color c2, float shimmer_offset = 0.0f) {
        if (text.empty()) return;
        HFONT oldFont = (HFONT)SelectObject(dc, font);
        SIZE totalSz;
        GetTextExtentPoint32U(dc, text.c_str(), (int)text.length(), &totalSz);
        int W = totalSz.cx;
        int H = totalSz.cy;
        if (W <= 0 || H <= 0) {
            SelectObject(dc, oldFont);
            return;
        }
        g_maskBuf.ensure(dc, W, H);
        g_outBuf.ensure(dc, W, H);
        if (g_gradLine.capacity() < (size_t)W) g_gradLine.reserve(W + 256);
        if (g_gradLine.size() < (size_t)W) g_gradLine.resize(W);
        BitBlt(g_maskBuf.dc, 0, 0, W, H, NULL, 0, 0, BLACKNESS);
        HFONT oldMaskFont = (HFONT)SelectObject(g_maskBuf.dc, font);
        SetBkMode(g_maskBuf.dc, TRANSPARENT);
        SetTextColor(g_maskBuf.dc, RGB(255, 255, 255));
        TextOutU(g_maskBuf.dc, 0, 0, text.c_str(), lstrlenA(text.c_str()));
        GdiFlush();
        BitBlt(g_outBuf.dc, 0, 0, W, H, dc, x, y, SRCCOPY);
        GdiFlush();
        HSV hsv1 = rgb2hsv(c1);
        HSV hsv2 = rgb2hsv(c2);
        float diffH = hsv2.h - hsv1.h;
        if (diffH > 180.0f) diffH -= 360.0f; else if (diffH < -180.0f) diffH += 360.0f;
        float diffS = hsv2.s - hsv1.s;
        float diffV = hsv2.v - hsv1.v;
        float inv_W = (W > 1) ? 1.0f / (W - 1) : 0.0f;
        HTP::Color* gradArr = g_gradLine.data();
        for (int px = 0; px < W; px++) {
            float t = px * inv_W + shimmer_offset;
            int t_int = (int)(t * 0.5f);
            if (t < 0.0f) t_int--;
            t = t - t_int * 2.0f;
            if (t > 1.0f) t = 2.0f - t;
            float h_val = hsv1.h + diffH * t;
            if (h_val >= 360.0f) h_val -= 360.0f;
            else if (h_val < 0.0f) h_val += 360.0f;
            float s = hsv1.s + diffS * t;
            float v = hsv1.v + diffV * t;
            float c = v * s;
            float h_prime = h_val * 0.016666667f;
            int hp = (int)h_prime;
            float x_val = c * (1.0f - lume_abs(h_prime - (hp & ~1) - 1.0f));
            float m = v - c;
            float r = 0, g = 0, b = 0;
            switch (hp) {
                case 0:
                    r = c;
                    g = x_val;
                    break;
                case 1:
                    r = x_val;
                    g = c;
                    break;
                case 2:
                    g = c;
                    b = x_val;
                    break;
                case 3:
                    g = x_val;
                    b = c;
                    break;
                case 4:
                    r = x_val;
                    b = c;
                    break;
                default:
                    r = c;
                    b = x_val;
                    break;
            }
            gradArr[px] = {
                (int)((r + m) * 255.0f), (int)((g + m) * 255.0f), (int)((b + m) * 255.0f), 255
            };
        }
        int mPad = (g_maskBuf.w - W) * 4;
        int oPad = (g_outBuf.w - W) * 4;
        BYTE* mPtr = g_maskBuf.bits;
        BYTE* oPtr = g_outBuf.bits;
        for (int py = 0; py < H; py++) {
            for (int px = 0; px < W; px++) {
                BYTE alpha = mPtr[0];
                if (alpha) {
                    HTP::Color& gc = gradArr[px];
                    int bgB = oPtr[0];
                    int bgG = oPtr[1];
                    int bgR = oPtr[2];
                    int pB = (gc.b - bgB) * alpha + 128;
                    int pG = (gc.g - bgG) * alpha + 128;
                    int pR = (gc.r - bgR) * alpha + 128;
                    oPtr[0] = (BYTE)(bgB + ((pB + (pB >> 8)) >> 8));
                    oPtr[1] = (BYTE)(bgG + ((pG + (pG >> 8)) >> 8));
                    oPtr[2] = (BYTE)(bgR + ((pR + (pR >> 8)) >> 8));
                }
                mPtr += 4;
                oPtr += 4;
            }
            mPtr += mPad;
            oPtr += oPad;
        }
        BitBlt(dc, x, y, W, H, g_outBuf.dc, 0, 0, SRCCOPY);
        SelectObject(g_maskBuf.dc, oldMaskFont);
        SelectObject(dc, oldFont);
    }
}
static void gluPerspective_impl(double fovY, double aspect, double zNear, double zFar) {
    double f = 1.0 / tan(fovY * 3.14159265358979323846 / 360.0);
    double m[16] = {};
    m[0] = f / aspect;
    m[5] = f;
    m[10] = (zFar + zNear) / (zNear - zFar);
    m[11] = -1.0;
    m[14] = (2.0 * zFar * zNear) / (zNear - zFar);
    glMultMatrixd(m);
}
static void gluLookAt_impl(double eyeX, double eyeY, double eyeZ,
    double centerX, double centerY, double centerZ,
    double upX, double upY, double upZ) {
    double fx = centerX - eyeX, fy = centerY - eyeY, fz = centerZ - eyeZ;
    double flen = sqrt(fx * fx + fy * fy + fz * fz);
    if (flen > 0) {
        fx /= flen;
        fy /= flen;
        fz /= flen;
    }
    double sx = fy * upZ - fz * upY, sy = fz * upX - fx * upZ, sz = fx * upY - fy * upX;
    double slen = sqrt(sx * sx + sy * sy + sz * sz);
    if (slen > 0) {
        sx /= slen;
        sy /= slen;
        sz /= slen;
    }
    double ux = sy * fz - sz * fy, uy = sz * fx - sx * fz, uz = sx * fy - sy * fx;
    double m[16] = {
        sx, ux, -fx, 0,
        sy, uy, -fy, 0,
        sz, uz, -fz, 0,
        0,  0,   0,  1
    };
    glMultMatrixd(m);
    glTranslated(-eyeX, -eyeY, -eyeZ);
}
LumeString resolveUrl(const LumeString& url, const LumeString& baseUrl);
namespace WasmEngine {
    static IM3Environment env = nullptr;
    struct Instance {
        IM3Runtime runtime = nullptr;
        IM3Module module = nullptr;
        LumeString bytes;
    };
    static LumeMap<int, Instance> instances;
    static int nextId = 1;
    void init() {
        if (!env) env = m3_NewEnvironment();
    }
    int call(int inst_id, const char* funcName, int num_args, unsigned __int64* args, int num_results, unsigned __int64* results) {
        auto it = instances.find(inst_id);
        if (it == instances.end()) return -1;
        IM3Function func;
        M3Result res = m3_FindFunction(&func, it->second.runtime, funcName);
        if (res) return -1;
        LumeVector<const void*> argPtrs(num_args, nullptr);
        for (int i = 0; i < num_args; ++i) argPtrs[i] = &args[i];
        res = m3_Call(func, num_args, argPtrs.data());
        if (res) return -1;
        if (num_results > 0 && results) {
            LumeVector<const void*> retPtrs(num_results, nullptr);
            for (int i = 0; i < num_results; ++i) retPtrs[i] = &results[i];
            res = m3_GetResults(func, num_results, retPtrs.data());
            if (res) return -1;
        }
        return 0;
    }
    int load(const LumeString& wasmBytes) {
        if (!env) init();
        IM3Runtime runtime = m3_NewRuntime(env, 64 * 1024, nullptr);
        if (!runtime) return -1;
        int id = nextId++;
        Instance& inst = instances[id];
        inst.bytes = wasmBytes;
        IM3Module module;
        M3Result result = m3_ParseModule(env, &module, (const uint8_t*)inst.bytes.data(), inst.bytes.size());
        if (result) {
            m3_FreeRuntime(runtime);
            instances.erase(id);
            return -1;
        }
        result = m3_LoadModule(runtime, module);
        if (result) {
            m3_FreeModule(module);
            m3_FreeRuntime(runtime);
            instances.erase(id);
            return -1;
        }
        inst.runtime = runtime;
        inst.module = module;
        return id;
    }
    void clear() {
        for (auto& kv : instances) m3_FreeRuntime(kv.second.runtime);
        instances.clear();
        if (env) {
            m3_FreeEnvironment(env);
            env = nullptr;
        }
    }
}
struct Mat4 {
    float m[16];

    static Mat4 identity() {
        Mat4 r = {};
        r.m[0] = 1.0f; r.m[5] = 1.0f; r.m[10] = 1.0f; r.m[15] = 1.0f;
        return r;
    }
    static Mat4 perspective(float fovDeg, float aspect, float zNear, float zFar) {
        Mat4 r = {};
        float rad = fovDeg * 3.1415926535f / 180.0f;
        float tanHalfFov = tanf(rad * 0.5f);
        r.m[0] = 1.0f / (aspect * tanHalfFov);
        r.m[5] = 1.0f / (tanHalfFov);
        r.m[10] = -(zFar + zNear) / (zFar - zNear);
        r.m[11] = -1.0f;
        r.m[14] = -(2.0f * zFar * zNear) / (zFar - zNear);
        return r;
    }
    static Mat4 lookAt(float eyeX, float eyeY, float eyeZ, float targetX, float targetY, float targetZ, float upX, float upY, float upZ) {
        float fx = targetX - eyeX, fy = targetY - eyeY, fz = targetZ - eyeZ;
        float rlf = 1.0f / sqrtf(fx * fx + fy * fy + fz * fz);
        fx *= rlf;
        fy *= rlf;
        fz *= rlf;
        float rx = fy * upZ - fz * upY, ry = fz * upX - fx * upZ, rz = fx * upY - fy * upX;
        float rlr = 1.0f / sqrtf(rx * rx + ry * ry + rz * rz);
        rx *= rlr;
        ry *= rlr;
        rz *= rlr;
        float ux = ry * fz - rz * fy, uy = rz * fx - rx * fz, uz = rx * fy - ry * fx;
        Mat4 r = identity();
        r.m[0] = rx;
        r.m[4] = ry;
        r.m[8] = rz;
        r.m[1] = ux;
        r.m[5] = uy;
        r.m[9] = uz;
        r.m[2] = -fx;
        r.m[6] = -fy;
        r.m[10] = -fz;
        r.m[12] = -(rx * eyeX + ry * eyeY + rz * eyeZ);
        r.m[13] = -(ux * eyeX + uy * eyeY + uz * eyeZ);
        r.m[14] = (fx * eyeX + fy * eyeY + fz * eyeZ);
        return r;
    }
    static Mat4 multiply(const Mat4& a, const Mat4& b) {
        Mat4 r = {};
        for (int c = 0; c < 4; c++) {
            for (int row = 0; row < 4; row++) {
                r.m[c * 4 + row] =
                    a.m[0 * 4 + row] * b.m[c * 4 + 0] +
                    a.m[1 * 4 + row] * b.m[c * 4 + 1] +
                    a.m[2 * 4 + row] * b.m[c * 4 + 2] +
                    a.m[3 * 4 + row] * b.m[c * 4 + 3];
            }
        }
        return r;
    }
    static Mat4 rotateX(float deg) {
        Mat4 r = identity();
        float rad = deg * 3.1415926535f / 180.0f;
        float c = cosf(rad), s = sinf(rad);
        r.m[5] = c;  r.m[9] = -s;
        r.m[6] = s;  r.m[10] = c;
        return r;
    }
    static Mat4 rotateY(float deg) {
        Mat4 r = identity();
        float rad = deg * 3.1415926535f / 180.0f;
        float c = cosf(rad), s = sinf(rad);
        r.m[0] = c;  r.m[8] = s;
        r.m[2] = -s; r.m[10] = c;
        return r;
    }
    static Mat4 rotateZ(float deg) {
        Mat4 r = identity();
        float rad = deg * 3.1415926535f / 180.0f;
        float c = cosf(rad), s = sinf(rad);
        r.m[0] = c;  r.m[4] = -s;
        r.m[1] = s;  r.m[5] = c;
        return r;
    }
};
struct Vec3 {
    float x = 0, y = 0, z = 0;
    static inline Vec3 cross(const Vec3& a, const Vec3& b) {
        return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
    }
    static inline float dot(const Vec3& a, const Vec3& b) {
        return a.x * b.x + a.y * b.y + a.z * b.z;
    }
    static inline float length(const Vec3& v) {
        return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    }
    static inline Vec3 normalize(const Vec3& v) {
        float l = length(v);
        if (l <= 0.00001f) return { 0, 0, 0 };
        float inv = 1.0f / l;
        return { v.x * inv, v.y * inv, v.z * inv };
    }
};
struct Quat {
    float x, y, z, w;
    static Quat fromEuler(float pitchDeg, float yawDeg, float rollDeg) {
        float p = pitchDeg * 0.0174532925f * 0.5f;
        float y_r = yawDeg * 0.0174532925f * 0.5f;
        float r = rollDeg * 0.0174532925f * 0.5f;
        float sinP = sinf(p), cosP = cosf(p);
        float sinY = sinf(y_r), cosY = cosf(y_r);
        float sinR = sinf(r), cosR = cosf(r);
        return {
            sinR * cosP * cosY - cosR * sinP * sinY,
            cosR * sinP * cosY + sinR * cosP * sinY,
            cosR * cosP * sinY - sinR * sinP * cosY,
            cosR * cosP * cosY + sinR * sinP * sinY
        };
    }
    Mat4 toMat4() const {
        Mat4 m = Mat4::identity();
        float xx = x * x, yy = y * y, zz = z * z;
        float xy = x * y, xz = x * z, yz = y * z;
        float wx = w * x, wy = w * y, wz = w * z;
        m.m[0] = 1.0f - 2.0f * (yy + zz);
        m.m[1] = 2.0f * (xy + wz);
        m.m[2] = 2.0f * (xz - wy);
        m.m[4] = 2.0f * (xy - wz);
        m.m[5] = 1.0f - 2.0f * (xx + zz);
        m.m[6] = 2.0f * (yz + wx);
        m.m[8] = 2.0f * (xz + wy);
        m.m[9] = 2.0f * (yz - wx);
        m.m[10] = 1.0f - 2.0f * (xx + yy);
        return m;
    }
};
namespace UIRendererGL {
    struct Vertex {
        float x, y;
        float localX, localY;
        float halfW, halfH;
        float radius;
        float r, g, b, a;
        float mode;
    };
    static GLuint s_prog = 0;
    static GLuint s_vao = 0;
    static GLuint s_vbo = 0;
    static GLint  s_uMatLoc = -1;
    static const char* kVS =
        "#version 330 core\n"
        "layout(location = 0) in vec2 aPos;\n"
        "layout(location = 1) in vec2 aLocalPos;\n"
        "layout(location = 2) in vec2 aHalfSize;\n"
        "layout(location = 3) in float aRadius;\n"
        "layout(location = 4) in vec4 aColor;\n"
        "layout(location = 5) in float aMode;\n"
        "uniform mat4 uOrtho;\n"
        "out vec2 vLocalPos;\n"
        "out vec2 vHalfSize;\n"
        "out float vRadius;\n"
        "out vec4 vColor;\n"
        "out float vMode;\n"
        "void main() {\n"
        "    gl_Position = uOrtho * vec4(aPos, 0.0, 1.0);\n"
        "    vLocalPos = aLocalPos;\n"
        "    vHalfSize = aHalfSize;\n"
        "    vRadius   = aRadius;\n"
        "    vColor    = aColor;\n"
        "    vMode     = aMode;\n"
        "}\n";
    static const char* kFS =
        "#version 330 core\n"
        "in vec2 vLocalPos;\n"
        "in vec2 vHalfSize;\n"
        "in float vRadius;\n"
        "in vec4 vColor;\n"
        "in float vMode;\n"
        "out vec4 FragColor;\n"
        "\n"
        "float roundedBoxSDF(vec2 p, vec2 b, float r) {\n"
        "    vec2 q = abs(p) - b + vec2(r);\n"
        "    return min(max(q.x, q.y), 0.0) + length(max(q, 0.0)) - r;\n"
        "}\n"
        "\n"
        "void main() {\n"
        "    float alpha = vColor.a;\n"
        "    if (vMode == 0.0) {\n"
        "        if (vRadius > 0.0) {\n"
        "            float dist = roundedBoxSDF(vLocalPos, vHalfSize, vRadius);\n"
        "            alpha *= clamp(0.5 - dist, 0.0, 1.0);\n"
        "        }\n"
        "    } else if (vMode == 1.0) {\n"
        "        float dist = abs(vLocalPos.y);\n"
        "        alpha *= clamp(vHalfSize.y - dist + 0.5, 0.0, 1.0);\n"
        "    } else if (vMode >= 2.0) {\n"
        "        float blur = vMode - 1.0;\n"
        "        float dist = roundedBoxSDF(vLocalPos, vHalfSize, vRadius);\n"
        "        alpha *= clamp(1.0 - dist / blur, 0.0, 1.0);\n"
        "    }\n"
        "    if (alpha <= 0.001) discard;\n"
        "    FragColor = vec4(vColor.rgb, alpha);\n"
        "}\n";
    static GLuint compile(GLenum type, const char* src) {
        GLuint s = glCreateShader(type);
        glShaderSource(s, 1, &src, nullptr);
        glCompileShader(s);
        return s;
    }
    inline void init() {
        if (s_prog) return;
        GLuint vs = compile(GL_VERTEX_SHADER, kVS);
        GLuint fs = compile(GL_FRAGMENT_SHADER, kFS);
        s_prog = glCreateProgram();
        glAttachShader(s_prog, vs);
        glAttachShader(s_prog, fs);
        glLinkProgram(s_prog);
        glDeleteShader(vs);
        glDeleteShader(fs);
        s_uMatLoc = glGetUniformLocation(s_prog, "uOrtho");
        glGenVertexArrays(1, &s_vao);
        glGenBuffers(1, &s_vbo);
        glBindVertexArray(s_vao);
        glBindBuffer(GL_ARRAY_BUFFER, s_vbo);
        GLsizei stride = sizeof(Vertex);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, stride, (void*)0);
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, stride, (void*)(2 * sizeof(float)));
        glEnableVertexAttribArray(2);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (void*)(4 * sizeof(float)));
        glEnableVertexAttribArray(3);
        glVertexAttribPointer(3, 1, GL_FLOAT, GL_FALSE, stride, (void*)(6 * sizeof(float)));
        glEnableVertexAttribArray(4);
        glVertexAttribPointer(4, 4, GL_FLOAT, GL_FALSE, stride, (void*)(7 * sizeof(float)));
        glEnableVertexAttribArray(5);
        glVertexAttribPointer(5, 1, GL_FLOAT, GL_FALSE, stride, (void*)(11 * sizeof(float)));
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
    }
    inline void drawQuads(const LumeVector<Vertex>& verts, const Mat4& ortho) {
        if (verts.empty()) return;
        init();
        glUseProgram(s_prog);
        glUniformMatrix4fv(s_uMatLoc, 1, GL_FALSE, ortho.m);
        glBindVertexArray(s_vao);
        glBindBuffer(GL_ARRAY_BUFFER, s_vbo);
        glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(Vertex), verts.data(), GL_DYNAMIC_DRAW);
        glDrawArrays(GL_TRIANGLES, 0, (GLsizei)verts.size());
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
        glUseProgram(0);
    }
    inline void addRoundedRect(LumeVector<Vertex>& q, float x, float y, float w, float h, float radius, float red, float green, float blue, float alpha = 1.0f) {
        float maxR = (w < h ? w : h) * 0.5f;
        if (radius > maxR) radius = maxR;
        float hw = w * 0.5f;
        float hh = h * 0.5f;
        Vertex v[6] = {
            {x,     y,     -hw, -hh, hw, hh, radius, red, green, blue, alpha, 0.0f},
            {x + w, y,      hw, -hh, hw, hh, radius, red, green, blue, alpha, 0.0f},
            {x + w, y + h,  hw,  hh, hw, hh, radius, red, green, blue, alpha, 0.0f},
            {x,     y,     -hw, -hh, hw, hh, radius, red, green, blue, alpha, 0.0f},
            {x + w, y + h,  hw,  hh, hw, hh, radius, red, green, blue, alpha, 0.0f},
            {x,     y + h, -hw,  hh, hw, hh, radius, red, green, blue, alpha, 0.0f}
        };
        for (int k = 0; k < 6; k++) q.push_back(v[k]);
    }
    inline void addShadow(LumeVector<Vertex>& q, float x, float y, float w, float h, float radius, float blur = 14.0f, float offY = 4.0f, float a = 0.45f) {
        float maxR = (w < h ? w : h) * 0.5f;
        if (radius > maxR) radius = maxR;
        float hw = w * 0.5f;
        float hh = h * 0.5f;
        float mode = blur + 1.0f;
        float sx = x - blur;
        float sy = y + offY - blur;
        float sw = w + blur * 2.0f;
        float sh = h + blur * 2.0f;
        float extW = hw + blur;
        float extH = hh + blur;
        Vertex v[6] = {
            {sx,      sy,      -extW, -extH, hw, hh, radius, 0.0f, 0.0f, 0.0f, a, mode},
            {sx + sw, sy,       extW, -extH, hw, hh, radius, 0.0f, 0.0f, 0.0f, a, mode},
            {sx + sw, sy + sh,  extW,  extH, hw, hh, radius, 0.0f, 0.0f, 0.0f, a, mode},
            {sx,      sy,      -extW, -extH, hw, hh, radius, 0.0f, 0.0f, 0.0f, a, mode},
            {sx + sw, sy + sh,  extW,  extH, hw, hh, radius, 0.0f, 0.0f, 0.0f, a, mode},
            {sx,      sy + sh, -extW,  extH, hw, hh, radius, 0.0f, 0.0f, 0.0f, a, mode}
        };
        for (int k = 0; k < 6; k++) q.push_back(v[k]);
    }
    inline void addCircle(LumeVector<Vertex>& q, float cx, float cy, float r, float red, float green, float blue, float alpha = 1.0f) {
        addRoundedRect(q, cx - r, cy - r, r * 2.0f, r * 2.0f, r, red, green, blue, alpha);
    }
    inline void addPill(LumeVector<Vertex>& q, float x, float y, float w, float h, float red, float green, float blue, float alpha = 1.0f) {
        addRoundedRect(q, x, y, w, h, h * 0.5f, red, green, blue, alpha);
    }
    inline void addHardShadow(LumeVector<Vertex>& q, float x, float y, float w, float h, float radius, float offX, float offY, float r, float g, float b, float a) {
        addRoundedRect(q, x + offX, y + offY, w, h, radius, r, g, b, a);
    }
    inline void addGradientRect(LumeVector<Vertex>& q, float x, float y, float w, float h, float radius, HTP::Color c1, HTP::Color c2, bool vertical = false) {
        float r1 = c1.r / 255.0f, g1 = c1.g / 255.0f, b1 = c1.b / 255.0f, a1 = c1.a / 255.0f;
        float r2 = c2.r / 255.0f, g2 = c2.g / 255.0f, b2 = c2.b / 255.0f, a2 = c2.a / 255.0f;
        float hw = w * 0.5f, hh = h * 0.5f;
        float rTL = r1, gTL = g1, bTL = b1, aTL = a1;
        float rTR = vertical ? r1 : r2, gTR = vertical ? g1 : g2, bTR = vertical ? b1 : b2, aTR = vertical ? a1 : a2;
        float rBR = r2, gBR = g2, bBR = b2, aBR = a2;
        float rBL = vertical ? r2 : r1, gBL = vertical ? g2 : g1, bBL = vertical ? b2 : b1, aBL = vertical ? a2 : a1;
        Vertex v[6] = {
            {x,     y,     -hw, -hh, hw, hh, radius, rTL, gTL, bTL, aTL, 0.0f},
            {x + w, y,      hw, -hh, hw, hh, radius, rTR, gTR, bTR, aTR, 0.0f},
            {x + w, y + h,  hw,  hh, hw, hh, radius, rBR, gBR, bBR, aBR, 0.0f},
            {x,     y,     -hw, -hh, hw, hh, radius, rTL, gTL, bTL, aTL, 0.0f},
            {x + w, y + h,  hw,  hh, hw, hh, radius, rBR, gBR, bBR, aBR, 0.0f},
            {x,     y + h, -hw,  hh, hw, hh, radius, rBL, gBL, bBL, aBL, 0.0f}
        };
        for (int k = 0; k < 6; k++) q.push_back(v[k]);
    }
    inline void addTrapezoidQuad(LumeVector<Vertex>& q, float x0, float y0, float x1, float y1, float x2, float y2, float x3, float y3, HTP::Color c) {
        float red = c.r / 255.0f, green = c.g / 255.0f, blue = c.b / 255.0f, alpha = c.a / 255.0f;
        Vertex v[6] = {
            {x0, y0, 0, 0, 0, 0, 0, red, green, blue, alpha, 0.0f},
            {x1, y1, 0, 0, 0, 0, 0, red, green, blue, alpha, 0.0f},
            {x2, y2, 0, 0, 0, 0, 0, red, green, blue, alpha, 0.0f},
            {x0, y0, 0, 0, 0, 0, 0, red, green, blue, alpha, 0.0f},
            {x2, y2, 0, 0, 0, 0, 0, red, green, blue, alpha, 0.0f},
            {x3, y3, 0, 0, 0, 0, 0, red, green, blue, alpha, 0.0f}
        };
        for (int k = 0; k < 6; k++) q.push_back(v[k]);
    }
    inline void addBeveledBorders(LumeVector<Vertex>& q, float x, float y, float w, float h, float bt, float bb, float bl, float br, HTP::Color ct, HTP::Color cb, HTP::Color cl, HTP::Color cr) {
        if (bt <= 0.0f && bb <= 0.0f && bl <= 0.0f && br <= 0.0f) return;
        if (bt > 0.0f) addTrapezoidQuad(q, x, y, x + w, y, x + w - br, y + bt, x + bl, y + bt, ct);
        if (bb > 0.0f) addTrapezoidQuad(q, x + bl, y + h - bb, x + w - br, y + h - bb, x + w, y + h, x, y + h, cb);
        if (bl > 0.0f) addTrapezoidQuad(q, x, y, x + bl, y + bt, x + bl, y + h - bb, x, y + h, cl);
        if (br > 0.0f) addTrapezoidQuad(q, x + w - br, y + bt, x + w, y, x + w, y + h, x + w - br, y + h - bb, cr);
    }
    inline void drawLines(const LumeVector<Vertex>& points, const Mat4& ortho, float lineWidth) {
        if (points.size() < 2) return;
        init();
        float hw = (lineWidth > 1.0f ? lineWidth : 1.0f) * 0.5f;
        float ext = hw + 1.0f;
        LumeVector<Vertex> stripQuads;
        stripQuads.reserve((points.size() - 1) * 6);
        for (size_t i = 0; i < points.size() - 1; ++i) {
            float x0 = points[i].x, y0 = points[i].y;
            float x1 = points[i + 1].x, y1 = points[i + 1].y;
            float dx = x1 - x0, dy = y1 - y0;
            float len = sqrtf(dx * dx + dy * dy);
            if (len < 0.0001f) continue;
            float nx = (-dy / len) * ext;
            float ny = (dx / len) * ext;
            float r = points[i].r, g = points[i].g, b = points[i].b, a = points[i].a;
            Vertex v0 = {x0 + nx, y0 + ny, 0.0f,  ext, 0.0f, hw, 0.0f, r, g, b, a, 1.0f};
            Vertex v1 = {x0 - nx, y0 - ny, 0.0f, -ext, 0.0f, hw, 0.0f, r, g, b, a, 1.0f};
            Vertex v2 = {x1 - nx, y1 - ny, 0.0f, -ext, 0.0f, hw, 0.0f, r, g, b, a, 1.0f};
            Vertex v3 = {x1 + nx, y1 + ny, 0.0f,  ext, 0.0f, hw, 0.0f, r, g, b, a, 1.0f};
            stripQuads.push_back(v0); stripQuads.push_back(v1); stripQuads.push_back(v2);
            stripQuads.push_back(v0); stripQuads.push_back(v2); stripQuads.push_back(v3);
        }
        drawQuads(stripQuads, ortho);
    }
    struct TexVertex {
        float x, y;
        float u, v;
    };
    static GLuint s_texProg = 0;
    static GLuint s_texVAO = 0;
    static GLuint s_texVBO = 0;
    static GLint  s_uTexMatLoc = -1;
    inline void initTexProg() {
        if (s_texProg) return;
        const char* vs =
            "#version 330 core\n"
            "layout(location = 0) in vec2 aPos;\n"
            "layout(location = 1) in vec2 aUV;\n"
            "uniform mat4 uOrtho;\n"
            "out vec2 vUV;\n"
            "void main() {\n"
            "    gl_Position = uOrtho * vec4(aPos, 0.0, 1.0);\n"
            "    vUV = aUV;\n"
            "}\n";
        const char* fs =
            "#version 330 core\n"
            "in vec2 vUV;\n"
            "out vec4 FragColor;\n"
            "uniform sampler2D uTex;\n"
            "void main() {\n"
            "    FragColor = texture(uTex, vUV);\n"
            "}\n";
        GLuint vShader = compile(GL_VERTEX_SHADER, vs);
        GLuint fShader = compile(GL_FRAGMENT_SHADER, fs);
        s_texProg = glCreateProgram();
        glAttachShader(s_texProg, vShader);
        glAttachShader(s_texProg, fShader);
        glLinkProgram(s_texProg);
        glDeleteShader(vShader);
        glDeleteShader(fShader);
        s_uTexMatLoc = glGetUniformLocation(s_texProg, "uOrtho");
        glGenVertexArrays(1, &s_texVAO);
        glGenBuffers(1, &s_texVBO);
        glBindVertexArray(s_texVAO);
        glBindBuffer(GL_ARRAY_BUFFER, s_texVBO);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(TexVertex), (void*)0);
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(TexVertex), (void*)(2 * sizeof(float)));
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
    }
    inline void drawTexturedQuad(GLuint texID, float x0, float y0, float x1, float y1, const Mat4& ortho, bool flipY = false) {
        if (!texID) return;
        initTexProg();
        glUseProgram(s_texProg);
        glUniformMatrix4fv(s_uTexMatLoc, 1, GL_FALSE, ortho.m);
        glUniform1i(glGetUniformLocation(s_texProg, "uTex"), 0);
        if (glActiveTexture) glActiveTexture(0x84C0);
        glBindTexture(GL_TEXTURE_2D, texID);
        float vTop = flipY ? 1.0f : 0.0f;
        float vBot = flipY ? 0.0f : 1.0f;
        TexVertex v[6] = {
            {x0, y0, 0.0f, vTop},
            {x1, y0, 1.0f, vTop},
            {x1, y1, 1.0f, vBot},
            {x0, y0, 0.0f, vTop},
            {x1, y1, 1.0f, vBot},
            {x0, y1, 0.0f, vBot}
        };
        glBindVertexArray(s_texVAO);
        glBindBuffer(GL_ARRAY_BUFFER, s_texVBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(v), v, GL_DYNAMIC_DRAW);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
        glUseProgram(0);
    }
}
namespace ModernGL {
    struct Mesh {
        GLuint vao = 0;
        GLuint vbo = 0;
        GLuint ebo = 0;
        int indexCount = 0;
        int vertexCount = 0;
    };
    LumeMap<int, Mesh> g_meshes;
    LumeMap<int, GLuint> g_programs;
    static int g_nextMeshId = 1;
    static int g_nextProgramId = 1;
    void clear() {
        for (auto& kv : g_meshes) {
            if (kv.second.vao) glDeleteVertexArrays(1, &kv.second.vao);
            if (kv.second.vbo) glDeleteBuffers(1, &kv.second.vbo);
            if (kv.second.ebo) glDeleteBuffers(1, &kv.second.ebo);
        }
        g_meshes.clear();
        for (auto& kv : g_programs) {
            if (kv.second) glDeleteProgram(kv.second);
        }
        g_programs.clear();
    }
}
namespace GLModelCache {
    inline void add(GLuint) {}
    inline void clear() {}
}
namespace CoreText {
    struct Glyph {
        float x0, y0, x1, y1;
        int w, h;
        int advance;
    };
    struct FontAtlas {
        GLuint texID = 0;
        int size = 16;
        bool bold = false;
        bool italic = false;
        char name[64] = {};
        int texW = 256;
        int texH = 256;
        int curX = 2;
        int curY = 2;
        int rowH = 0;
        LumeVector<uint8_t> pixels;
        LumeMap<uint32_t, Glyph> glyphs;
    };
    struct ContextPipeline {
        HGLRC ctx = nullptr;
        GLuint prog = 0;
        GLuint vao = 0;
        GLuint vbo = 0;
        size_t vboCap = 0;
        GLint  uColorLoc = -1;
        GLint  uTexLoc = -1;
        FontAtlas atlases[32] = {};
        int atlasCount = 0;
    };
    static ContextPipeline g_pipes[8] = {};
    static ContextPipeline* getPipe(HGLRC ctx) {
        for (int i = 0; i < 8; ++i) if (g_pipes[i].ctx == ctx) return &g_pipes[i];
        for (int i = 0; i < 8; ++i) {
            if (!g_pipes[i].ctx) {
                g_pipes[i].ctx = ctx;
                return &g_pipes[i];
            }
        }
        return &g_pipes[0];
    }
    static void growAtlas(FontAtlas* a) {
        int oldW = a->texW;
        int oldH = a->texH;
        int newW = oldW * 2;
        int newH = oldH * 2;
        if (newW > 4096 || newH > 4096) return;
        LumeVector<uint8_t> newPixels(newW * newH, 0);
        for (int y = 0; y < oldH; y++) {
            memcpy(&newPixels[y * newW], &a->pixels[y * oldW], oldW);
        }
        a->pixels = static_cast<LumeVector<uint8_t>&&>(newPixels);
        float scaleX = (float)oldW / (float)newW;
        float scaleY = (float)oldH / (float)newH;
        for (auto& kv : a->glyphs) {
            kv.second.x0 *= scaleX;
            kv.second.x1 *= scaleX;
            kv.second.y0 *= scaleY;
            kv.second.y1 *= scaleY;
        }
        a->texW = newW;
        a->texH = newH;
        glBindTexture(GL_TEXTURE_2D, a->texID);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, 0x8229, newW, newH, 0, 0x1903, GL_UNSIGNED_BYTE, a->pixels.data());
    }
    static void bakeGlyph(FontAtlas* a, uint32_t code) {
        if (code < 32 || a->glyphs.find(code) != a->glyphs.end()) return;
        HDC hdc = CreateCompatibleDC(nullptr);
        HFONT hFont = CreateFontA(-a->size, 0, 0, 0, a->bold ? FW_BOLD : FW_NORMAL, a->italic ? TRUE : FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, a->name);
        HFONT oldFont = (HFONT)SelectObject(hdc, hFont);
        wchar_t wbuf[2];
        int wlen = 0;
        if (code > 0xFFFF) {
            wbuf[0] = (wchar_t)(0xD800 + ((code - 0x10000) >> 10));
            wbuf[1] = (wchar_t)(0xDC00 + ((code - 0x10000) & 0x3FF));
            wlen = 2;
        }
        else {
            wbuf[0] = (wchar_t)code;
            wlen = 1;
        }
        SIZE sz = {0, 0};
        GetTextExtentPoint32W(hdc, wbuf, wlen, &sz);
        if (sz.cx <= 0) sz.cx = a->size / 2;
        if (sz.cy <= 0) sz.cy = a->size;
        int gw = sz.cx;
        int gh = sz.cy;
        if (a->curX + gw + 2 >= a->texW) {
            a->curX = 2;
            a->curY += a->rowH + 2;
            a->rowH = 0;
        }
        while (a->curY + gh + 2 >= a->texH && a->texW < 4096) {
            growAtlas(a);
        }
        if (a->curY + gh + 2 >= a->texH) {
            SelectObject(hdc, oldFont);
            DeleteObject(hFont);
            DeleteDC(hdc);
            return;
        }
        if (gh > a->rowH) a->rowH = gh;
        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = gw;
        bmi.bmiHeader.biHeight = -gh;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        BYTE* bits = nullptr;
        HBITMAP hbmp = CreateDIBSection(hdc, &bmi, DIB_RGB_COLORS, (void**)&bits, nullptr, 0);
        HBITMAP oldBmp = (HBITMAP)SelectObject(hdc, hbmp);
        SetBkColor(hdc, RGB(0, 0, 0));
        SetTextColor(hdc, RGB(255, 255, 255));
        SetBkMode(hdc, OPAQUE);
        TextOutW(hdc, 0, 0, wbuf, wlen);
        GdiFlush();
        LumeVector<uint8_t> glyphAlpha(gw * gh);
        for (int y = 0; y < gh; y++) {
            for (int x = 0; x < gw; x++) {
                uint8_t px = bits[(y * gw + x) * 4];
                a->pixels[(a->curY + y) * a->texW + (a->curX + x)] = px;
                glyphAlpha[y * gw + x] = px;
            }
        }
        glBindTexture(GL_TEXTURE_2D, a->texID);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexSubImage2D(GL_TEXTURE_2D, 0, a->curX, a->curY, gw, gh, 0x1903, GL_UNSIGNED_BYTE, glyphAlpha.data());
        Glyph g;
        g.w = gw; g.h = gh; g.advance = gw;
        g.x0 = (float)a->curX / (float)a->texW;
        g.y0 = (float)a->curY / (float)a->texH;
        g.x1 = (float)(a->curX + gw) / (float)a->texW;
        g.y1 = (float)(a->curY + gh) / (float)a->texH;
        a->glyphs[code] = g;
        a->curX += gw + 2;
        SelectObject(hdc, oldFont);
        SelectObject(hdc, oldBmp);
        DeleteObject(hbmp);
        DeleteObject(hFont);
        DeleteDC(hdc);
    }
    FontAtlas* getOrCreateAtlas(ContextPipeline* pipe, const char* fontName, int size, bool bold = false, bool italic = false) {
        for (int i = 0; i < pipe->atlasCount; ++i) {
            if (pipe->atlases[i].size == size && pipe->atlases[i].bold == bold && pipe->atlases[i].italic == italic && fast_streq(pipe->atlases[i].name, fontName)) {
                return &pipe->atlases[i];
            }
        }
        if (pipe->atlasCount >= 32) return &pipe->atlases[0];
        FontAtlas& a = pipe->atlases[pipe->atlasCount++];
        a.size = size;
        a.bold = bold;
        a.italic = italic;
        lstrcpynA(a.name, fontName ? fontName : "Segoe UI", 64);
        a.texW = 256;
        a.texH = 256;
        a.curX = 2;
        a.curY = 2;
        a.rowH = 0;
        a.pixels.resize(256 * 256);
        memset(a.pixels.data(), 0, 256 * 256);
        glGenTextures(1, &a.texID);
        glBindTexture(GL_TEXTURE_2D, a.texID);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexImage2D(GL_TEXTURE_2D, 0, 0x8229, 256, 256, 0, 0x1903, GL_UNSIGNED_BYTE, a.pixels.data());
        for (wchar_t c = 32; c < 127; c++) {
            bakeGlyph(&a, (uint32_t)c);
        }
        return &a;
    }
    int measureText(const char* utf8_text, int byteLen, int size, const char* fontName) {
        if (!utf8_text || byteLen <= 0) return 0;
        HGLRC ctx = wglGetCurrentContext();
        if (!ctx) return 0;
        ContextPipeline* pipe = getPipe(ctx);
        FontAtlas* atlas = getOrCreateAtlas(pipe, fontName, size);
        if (!atlas) return 0;
        int wlen = MultiByteToWideChar(CP_UTF8, 0, utf8_text, byteLen, nullptr, 0);
        if (wlen <= 0) return 0;
        LumeVector<wchar_t> wstr(wlen);
        MultiByteToWideChar(CP_UTF8, 0, utf8_text, byteLen, wstr.data(), wlen);
        int totalW = 0;
        for (int i = 0; i < wlen; i++) {
            uint32_t code = (uint32_t)wstr[i];
            if (code == '\n') break;
            auto it = atlas->glyphs.find(code);
            if (it == atlas->glyphs.end()) {
                bakeGlyph(atlas, code);
                it = atlas->glyphs.find(code);
            }
            totalW += (it != atlas->glyphs.end()) ? it->second.advance : (size / 2);
        }
        return totalW;
    }
    static GLuint compileShaderHelper(GLenum type, const char* src) {
        GLuint s = glCreateShader(type);
        glShaderSource(s, 1, &src, nullptr);
        glCompileShader(s);
        return s;
    }
    void initPipeline(ContextPipeline* pipe) {
        if (pipe->prog) return;
        const char* vs =
            "#version 330 core\n"
            "layout (location = 0) in vec4 vertex;\n"
            "out vec2 TexCoords;\n"
            "void main() {\n"
            "    gl_Position = vec4(vertex.xy, 0.0, 1.0);\n"
            "    TexCoords = vertex.zw;\n"
            "}\n";
        const char* fs =
            "#version 330 core\n"
            "in vec2 TexCoords;\n"
            "out vec4 color;\n"
            "uniform sampler2D uFontTex;\n"
            "uniform vec4 uTextColor;\n"
            "uniform vec4 uGradColor;\n"
            "uniform float uGradX0;\n"
            "uniform float uGradX1;\n"
            "uniform int uUseGrad;\n"
            "\n"
            "vec3 rgb2hsv(vec3 c) {\n"
            "    vec4 K = vec4(0.0, -1.0 / 3.0, 2.0 / 3.0, -1.0);\n"
            "    vec4 p = mix(vec4(c.bg, K.wz), vec4(c.gb, K.xy), step(c.b, c.g));\n"
            "    vec4 q = mix(vec4(p.xyw, c.r), vec4(c.r, p.yzx), step(p.x, c.r));\n"
            "    float d = q.x - min(q.w, q.y);\n"
            "    float e = 1.0e-10;\n"
            "    return vec3(abs(q.z + (q.w - q.y) / (6.0 * d + e)), d / (q.x + e), q.x);\n"
            "}\n"
            "\n"
            "vec3 hsv2rgb(vec3 c) {\n"
            "    vec4 K = vec4(1.0, 2.0 / 3.0, 1.0 / 3.0, 3.0);\n"
            "    vec3 p = abs(fract(c.xxx + K.xyz) * 6.0 - K.www);\n"
            "    return c.z * mix(K.xxx, clamp(p - K.xxx, 0.0, 1.0), c.y);\n"
            "}\n"
            "\n"
            "void main() {\n"
            "    float alpha = texture(uFontTex, TexCoords).r;\n"
            "    if (alpha < 0.02) discard;\n"
            "    vec4 c = uTextColor;\n"
            "    if (uUseGrad == 1 && uGradX1 > uGradX0) {\n"
            "        float t = clamp((gl_FragCoord.x - uGradX0) / (uGradX1 - uGradX0), 0.0, 1.0);\n"
            "        vec3 h1 = rgb2hsv(uTextColor.rgb);\n"
            "        vec3 h2 = rgb2hsv(uGradColor.rgb);\n"
            "        float diff = h2.x - h1.x;\n"
            "        if (diff > 0.5) diff -= 1.0;\n"
            "        else if (diff < -0.5) diff += 1.0;\n"
            "        float hue = fract(h1.x + diff * t);\n"
            "        float sat = mix(h1.y, h2.y, t);\n"
            "        float val = mix(h1.z, h2.z, t);\n"
            "        c = vec4(hsv2rgb(vec3(hue, sat, val)), mix(uTextColor.a, uGradColor.a, t));\n"
            "    }\n"
            "    color = vec4(c.rgb, c.a * alpha);\n"
            "}\n";
        GLuint sVS = compileShaderHelper(GL_VERTEX_SHADER, vs);
        GLuint sFS = compileShaderHelper(GL_FRAGMENT_SHADER, fs);
        pipe->prog = glCreateProgram();
        glAttachShader(pipe->prog, sVS);
        glAttachShader(pipe->prog, sFS);
        glLinkProgram(pipe->prog);
        glDeleteShader(sVS);
        glDeleteShader(sFS);
        pipe->uColorLoc = glGetUniformLocation(pipe->prog, "uTextColor");
        pipe->uTexLoc = glGetUniformLocation(pipe->prog, "uFontTex");
        glGenVertexArrays(1, &pipe->vao);
        glGenBuffers(1, &pipe->vbo);
        glBindVertexArray(pipe->vao);
        glBindBuffer(GL_ARRAY_BUFFER, pipe->vbo);
        pipe->vboCap = sizeof(float) * 24 * 1024;
        glBufferData(GL_ARRAY_BUFFER, pipe->vboCap, nullptr, GL_DYNAMIC_DRAW);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), 0);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
    }
    void render(const char* utf8_text, float startX, float startY, int size, const char* fontName, float r, float g, float b, float a) {
        if (!utf8_text || !*utf8_text) return;
        HGLRC ctx = wglGetCurrentContext();
        if (!ctx) return;
        ContextPipeline* pipe = getPipe(ctx);
        initPipeline(pipe);
        FontAtlas* atlas = getOrCreateAtlas(pipe, fontName, size);
        if (!atlas) return;
        int wlen = MultiByteToWideChar(CP_UTF8, 0, utf8_text, -1, nullptr, 0);
        if (wlen <= 1) return;
        LumeVector<wchar_t> wstr(wlen);
        MultiByteToWideChar(CP_UTF8, 0, utf8_text, -1, wstr.data(), wlen);
        GLint vp[4];
        glGetIntegerv(GL_VIEWPORT, vp);
        float vw = (vp[2] > 0) ? (float)vp[2] : 960.0f;
        float vh = (vp[3] > 0) ? (float)vp[3] : 540.0f;
        float pxW = 2.0f / vw;
        float pxH = 2.0f / vh;
        LumeVector<float> verts;
        verts.reserve(wlen * 24);
        float curX = startX;
        float curY = startY;
        for (int i = 0; i < wlen - 1; i++) {
            uint32_t code = (uint32_t)wstr[i];
            if (code == '\n') {
                curY -= (float)size * 1.25f * pxH;
                curX = startX;
                continue;
            }
            auto it = atlas->glyphs.find(code);
            if (it == atlas->glyphs.end()) {
                bakeGlyph(atlas, code);
                it = atlas->glyphs.find(code);
            }
            if (it == atlas->glyphs.end()) continue;
            Glyph& gl = it->second;
            float w = (float)gl.w * pxW;
            float h = (float)gl.h * pxH;
            float x0 = curX;
            float x1 = curX + w;
            float yTop = curY;
            float yBot = curY - h;
            float quad[24] = {
                x0, yTop, gl.x0, gl.y0,
                x0, yBot, gl.x0, gl.y1,
                x1, yBot, gl.x1, gl.y1,
                x0, yTop, gl.x0, gl.y0,
                x1, yBot, gl.x1, gl.y1,
                x1, yTop, gl.x1, gl.y0
            };
            for (int k = 0; k < 24; k++) verts.push_back(quad[k]);
            curX += (float)gl.advance * pxW;
        }
        if (verts.empty()) return;
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDisable(GL_DEPTH_TEST);
        glUseProgram(pipe->prog);
        glUniform4f(pipe->uColorLoc, r, g, b, a);
        glUniform1i(pipe->uTexLoc, 0);
        if (glActiveTexture) glActiveTexture(0x84C0);
        glBindTexture(GL_TEXTURE_2D, atlas->texID);
        glBindVertexArray(pipe->vao);
        glBindBuffer(GL_ARRAY_BUFFER, pipe->vbo);
        size_t neededBytes = verts.size() * sizeof(float);
        if (neededBytes > pipe->vboCap) {
            pipe->vboCap = neededBytes * 2;
            glBufferData(GL_ARRAY_BUFFER, pipe->vboCap, nullptr, GL_DYNAMIC_DRAW);
        }
        glBufferSubData(GL_ARRAY_BUFFER, 0, neededBytes, verts.data());
        glDrawArrays(GL_TRIANGLES, 0, (GLsizei)(verts.size() / 4));
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
        glUseProgram(0);
    }
    void renderUI(const char* utf8_text, int boxX, int boxY, int boxW, int boxH, int size, const char* fontName, float r, float g, float b, float a, UINT alignFlags, bool useGrad = false, HTP::Color gradCol = {}, bool bold = false, bool italic = false) {
        if (!utf8_text || !*utf8_text) return;
        HGLRC ctx = wglGetCurrentContext();
        if (!ctx) return;
        ContextPipeline* pipe = getPipe(ctx);
        initPipeline(pipe);
        FontAtlas* atlas = getOrCreateAtlas(pipe, fontName, size, bold, italic);
        if (!atlas) return;
        int wlen = MultiByteToWideChar(CP_UTF8, 0, utf8_text, -1, nullptr, 0);
        if (wlen <= 1) return;
        LumeVector<wchar_t> wstr(wlen);
        MultiByteToWideChar(CP_UTF8, 0, utf8_text, -1, wstr.data(), wlen);
        GLint vp[4];
        glGetIntegerv(GL_VIEWPORT, vp);
        float vw = (vp[2] > 0) ? (float)vp[2] : 960.0f;
        float vh = (vp[3] > 0) ? (float)vp[3] : 540.0f;
        float pxW = 2.0f / vw;
        float pxH = 2.0f / vh;
        struct LineInfo {
            int startIdx;
            int count;
            int widthPx;
        };
        LumeVector<LineInfo> lines;
        int curLineStart = 0;
        int curLineWidth = 0;
        int lastSpaceIdx = -1;
        int widthAtLastSpace = 0;
        for (int i = 0; i < wlen - 1; i++) {
            wchar_t ch = wstr[i];
            if (ch == L'\r') continue;
            if (ch == L'\n') {
                lines.push_back({ curLineStart, i - curLineStart, curLineWidth });
                curLineStart = i + 1;
                curLineWidth = 0;
                lastSpaceIdx = -1;
                continue;
            }
            auto it = atlas->glyphs.find((uint32_t)ch);
            if (it == atlas->glyphs.end()) {
                bakeGlyph(atlas, (uint32_t)ch);
                it = atlas->glyphs.find((uint32_t)ch);
            }
            int adv = (it != atlas->glyphs.end()) ? it->second.advance : (size / 2);
            if (!(alignFlags & DT_SINGLELINE) && boxW > 0 && (curLineWidth + adv > boxW)) {
                if (lastSpaceIdx > curLineStart) {
                    lines.push_back({ curLineStart, lastSpaceIdx - curLineStart, widthAtLastSpace });
                    curLineStart = lastSpaceIdx + 1;
                    curLineWidth = 0;
                    for (int s = curLineStart; s <= i; s++) {
                        auto sit = atlas->glyphs.find((uint32_t)wstr[s]);
                        curLineWidth += (sit != atlas->glyphs.end()) ? sit->second.advance : (size / 2);
                    }
                    lastSpaceIdx = -1;
                }
                else if (i > curLineStart) {
                    lines.push_back({curLineStart, i - curLineStart, curLineWidth});
                    curLineStart = i;
                    curLineWidth = adv;
                    lastSpaceIdx = -1;
                }
                else {
                    curLineWidth += adv;
                }
                continue;
            }
            if (ch == L' ' || ch == L'\t') {
                lastSpaceIdx = i;
                widthAtLastSpace = curLineWidth;
            }
            curLineWidth += adv;
        }
        if (wlen - 1 > curLineStart) {
            lines.push_back({ curLineStart, (wlen - 1) - curLineStart, curLineWidth });
        }
        LumeVector<float> verts;
        verts.reserve(wlen * 24);
        int lineHeight = (int)(size * 1.25f);
        int totalTextH = (int)lines.size() * lineHeight;
        int startPixelY = boxY;
        if (alignFlags & DT_VCENTER) {
            startPixelY = boxY + (boxH - totalTextH) / 2;
        }
        int textRealMinX = 999999;
        int textRealMaxX = -999999;
        for (size_t l = 0; l < lines.size(); l++) {
            const auto& line = lines[l];
            int linePixelX = boxX;
            if (alignFlags & DT_CENTER) {
                linePixelX = boxX + (boxW - line.widthPx) / 2;
            }
            else if (alignFlags & DT_RIGHT) {
                linePixelX = boxX + (boxW - line.widthPx);
            }
            if (linePixelX < textRealMinX) textRealMinX = linePixelX;
            if (linePixelX + line.widthPx > textRealMaxX) textRealMaxX = linePixelX + line.widthPx;
            float curX = (float)linePixelX / vw * 2.0f - 1.0f;
            float curY = 1.0f - (float)(startPixelY + (int)l * lineHeight + size) / vh * 2.0f;
            for (int i = line.startIdx; i < line.startIdx + line.count; i++) {
                uint32_t code = (uint32_t)wstr[i];
                auto it = atlas->glyphs.find(code);
                if (it == atlas->glyphs.end()) {
                    bakeGlyph(atlas, code);
                    it = atlas->glyphs.find(code);
                }
                if (it == atlas->glyphs.end()) continue;
                Glyph& gl = it->second;
                float w = (float)gl.w * pxW;
                float h = (float)gl.h * pxH;
                float x0 = curX;
                float x1 = curX + w;
                float yTop = curY + h;
                float yBot = curY;
                float quad[24] = {
                    x0, yTop, gl.x0, gl.y0,
                    x0, yBot, gl.x0, gl.y1,
                    x1, yBot, gl.x1, gl.y1,
                    x0, yTop, gl.x0, gl.y0,
                    x1, yBot, gl.x1, gl.y1,
                    x1, yTop, gl.x1, gl.y0
                };
                for (int k = 0; k < 24; k++) verts.push_back(quad[k]);
                curX += (float)gl.advance * pxW;
            }
        }
        if (verts.empty()) return;
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDisable(GL_DEPTH_TEST);
        glUseProgram(pipe->prog);
        glUniform4f(pipe->uColorLoc, r, g, b, a);
        glUniform1i(pipe->uTexLoc, 0);
        GLint uGradLoc = glGetUniformLocation(pipe->prog, "uGradColor");
        GLint uUseLoc = glGetUniformLocation(pipe->prog, "uUseGrad");
        GLint uX0Loc = glGetUniformLocation(pipe->prog, "uGradX0");
        GLint uX1Loc = glGetUniformLocation(pipe->prog, "uGradX1");
        if (useGrad && uUseLoc != -1) {
            glUniform1i(uUseLoc, 1);
            glUniform4f(uGradLoc, gradCol.r / 255.0f, gradCol.g / 255.0f, gradCol.b / 255.0f, 1.0f);
            glUniform1f(uX0Loc, (float)textRealMinX);
            glUniform1f(uX1Loc, (float)textRealMaxX);
        }
        else if (uUseLoc != -1) {
            glUniform1i(uUseLoc, 0);
        }
        if (glActiveTexture) glActiveTexture(0x84C0);
        glBindTexture(GL_TEXTURE_2D, atlas->texID);
        glBindVertexArray(pipe->vao);
        glBindBuffer(GL_ARRAY_BUFFER, pipe->vbo);
        size_t neededBytes = verts.size() * sizeof(float);
        if (neededBytes > pipe->vboCap) {
            pipe->vboCap = neededBytes * 2;
            glBufferData(GL_ARRAY_BUFFER, pipe->vboCap, nullptr, GL_DYNAMIC_DRAW);
        }
        glBufferSubData(GL_ARRAY_BUFFER, 0, neededBytes, verts.data());
        glDrawArrays(GL_TRIANGLES, 0, (GLsizei)(verts.size() / 4));
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
        glUseProgram(0);
    }
    void clear() {
        for (int p = 0; p < 8; ++p) {
            ContextPipeline& pipe = g_pipes[p];
            for (int i = 0; i < pipe.atlasCount; ++i) {
                if (pipe.atlases[i].texID) glDeleteTextures(1, &pipe.atlases[i].texID);
                pipe.atlases[i].glyphs.clear();
                pipe.atlases[i].pixels.clear();
            }
            if (pipe.vao) glDeleteVertexArrays(1, &pipe.vao);
            if (pipe.vbo) glDeleteBuffers(1, &pipe.vbo);
            if (pipe.prog) glDeleteProgram(pipe.prog);
            pipe = {};
        }
    }
}
static int l_gl_print(lua_State* L) {
    const char* text = luaL_checkstring(L, 1);
    float x = (float)luaL_checknumber(L, 2);
    float y = (float)luaL_checknumber(L, 3);
    int sz = (int)luaL_optinteger(L, 5, 16);
    const char* fontName = luaL_optstring(L, 6, "Segoe UI");
    float r = (float)luaL_optnumber(L, 7, 1.0f);
    float g = (float)luaL_optnumber(L, 8, 1.0f);
    float b = (float)luaL_optnumber(L, 9, 1.0f);
    float a = (float)luaL_optnumber(L, 10, 1.0f);
    CoreText::render(text, x, y, sz, fontName, r, g, b, a);
    return 0;
}
namespace ParticleFX {
    struct Particle {
        float x = 0, y = 0;
        float vx = 0, vy = 0;
        float size = 3.0f;
        int life = 0;
        int maxLife = 100;
        float angle = 0.0f;
        float vAngle = 0.0f;
        float r = 1.0f, g = 1.0f, b = 1.0f, a = 1.0f;
        char ch = 0;
    };
    struct EmitterConfig {
        LumeString type = "fireflies";
        int count = 50;
        float speed = 1.0f;
        LumeString direction = "random";
        float gravity = 0.0f;
        float wind = 0.0f;
        bool fade = false;
        bool pulse = false;
        bool rotate = false;
        bool trail = false;
        LumeString shape = "circle";
        float sizeMin = 2.0f;
        float sizeMax = 5.0f;
        HTP::Color baseCol = { 0, 255, 200, 255 };
    };
    struct Emitter {
        LumeString id;
        EmitterConfig cfg;
        LumeVector<Particle> parts;
        int lastW = 0, lastH = 0;
    };
    static LumeMap<LumeString, Emitter> g_emitters;
    inline float rndFloat(float minV = 0.0f, float maxV = 1.0f) {
        static unsigned int s_seed = 1337;
        s_seed = s_seed * 1664525u + 1013904223u;
        float f = (float)(s_seed & 0xFFFF) / 65535.0f;
        return minV + f * (maxV - minV);
    }
    inline void initParticle(Particle& p, const EmitterConfig& cfg, int w, int h) {
        p.maxLife = (int)rndFloat(60.0f, 160.0f);
        p.life = (int)rndFloat(0.0f, (float)p.maxLife);
        p.size = rndFloat(cfg.sizeMin, cfg.sizeMax);
        p.angle = rndFloat(0.0f, 6.283f);
        p.vAngle = cfg.rotate ? rndFloat(-0.08f, 0.08f) : 0.0f;
        p.r = cfg.baseCol.r / 255.0f;
        p.g = cfg.baseCol.g / 255.0f;
        p.b = cfg.baseCol.b / 255.0f;
        p.a = cfg.baseCol.a / 255.0f;
        if (cfg.type == "confetti") {
            int pal = (int)rndFloat(0.0f, 5.0f);
            if (pal == 0) {p.r = 0.95f; p.g = 0.25f; p.b = 0.35f;}
            else if (pal == 1) {p.r = 0.20f; p.g = 0.75f; p.b = 0.95f;}
            else if (pal == 2) {p.r = 0.95f; p.g = 0.85f; p.b = 0.20f;}
            else if (pal == 3) {p.r = 0.40f; p.g = 0.90f; p.b = 0.45f;}
            else {p.r = 0.75f; p.g = 0.40f; p.b = 0.95f;}
        }
        if (cfg.direction == "down") {
            p.x = rndFloat(0.0f, (float)w);
            p.y = rndFloat(-20.0f, 0.0f);
            p.vx = rndFloat(-0.5f, 0.5f) + cfg.wind;
            p.vy = rndFloat(1.5f, 3.5f);
        }
        else if (cfg.direction == "up") {
            p.x = rndFloat(0.0f, (float)w);
            p.y = rndFloat((float)h, (float)h + 20.0f);
            p.vx = rndFloat(-0.6f, 0.6f) + cfg.wind;
            p.vy = rndFloat(-3.0f, -1.2f);
        }
        else if (cfg.direction == "left") {
            p.x = (float)w + rndFloat(0.0f, 20.0f);
            p.y = rndFloat(0.0f, (float)h);
            p.vx = rndFloat(-3.0f, -1.5f);
            p.vy = rndFloat(-0.5f, 0.5f);
        }
        else if (cfg.direction == "right") {
            p.x = rndFloat(-20.0f, 0.0f);
            p.y = rndFloat(0.0f, (float)h);
            p.vx = rndFloat(1.5f, 3.0f);
            p.vy = rndFloat(-0.5f, 0.5f);
        }
        else {
            p.x = rndFloat(0.0f, (float)w);
            p.y = rndFloat(0.0f, (float)h);
            p.vx = rndFloat(-1.0f, 1.0f) + cfg.wind;
            p.vy = rndFloat(-1.0f, 1.0f);
        }
        if (cfg.type == "matrix") {
            p.ch = (char)('0' + (int)rndFloat(0.0f, 10.0f));
        }
    }
    inline void applyPreset(EmitterConfig& cfg) {
        if (cfg.type == "snow") {
            cfg.direction = "down";
            cfg.shape = "circle";
            cfg.fade = true;
            cfg.sizeMin = 2.0f; cfg.sizeMax = 4.5f;
            if (cfg.baseCol.r == 0 && cfg.baseCol.g == 255 && cfg.baseCol.b == 200) cfg.baseCol = { 230, 240, 255, 220 };
        }
        else if (cfg.type == "rain") {
            cfg.direction = "down";
            cfg.shape = "line";
            cfg.trail = true;
            cfg.speed = 2.2f;
            cfg.sizeMin = 1.0f; cfg.sizeMax = 2.0f;
            if (cfg.baseCol.r == 0 && cfg.baseCol.g == 255 && cfg.baseCol.b == 200) cfg.baseCol = { 120, 190, 255, 200 };
        }
        else if (cfg.type == "matrix") {
            cfg.direction = "down";
            cfg.speed = 1.3f;
            cfg.sizeMin = 14.0f; cfg.sizeMax = 14.0f;
            if (cfg.baseCol.r == 0 && cfg.baseCol.g == 255 && cfg.baseCol.b == 200) cfg.baseCol = { 16, 185, 129, 255 };
        }
        else if (cfg.type == "embers" || cfg.type == "fire") {
            cfg.direction = "up";
            cfg.gravity = -0.15f;
            cfg.fade = true;
            cfg.shape = "circle";
            cfg.sizeMin = 2.0f; cfg.sizeMax = 5.0f;
            if (cfg.baseCol.r == 0 && cfg.baseCol.g == 255 && cfg.baseCol.b == 200) cfg.baseCol = { 249, 115, 22, 240 };
        }
        else if (cfg.type == "bubbles") {
            cfg.direction = "up";
            cfg.shape = "circle";
            cfg.pulse = true;
            cfg.sizeMin = 3.0f; cfg.sizeMax = 8.0f;
            if (cfg.baseCol.r == 0 && cfg.baseCol.g == 255 && cfg.baseCol.b == 200) cfg.baseCol = { 167, 243, 208, 180 };
        }
        else if (cfg.type == "stars") {
            cfg.direction = "random";
            cfg.pulse = true;
            cfg.speed = 0.05f;
            cfg.sizeMin = 1.5f; cfg.sizeMax = 3.0f;
            if (cfg.baseCol.r == 0 && cfg.baseCol.g == 255 && cfg.baseCol.b == 200) cfg.baseCol = { 255, 255, 255, 255 };
        }
        else if (cfg.type == "confetti") {
            cfg.direction = "down";
            cfg.shape = "rect";
            cfg.rotate = true;
            cfg.sizeMin = 4.0f; cfg.sizeMax = 8.0f;
        }
    }
    inline Emitter& getEmitter(const LumeString& id, const EmitterConfig& inCfg, int w, int h) {
        auto& em = g_emitters[id];
        if (em.parts.empty() || em.lastW != w || em.lastH != h || em.parts.size() != (size_t)inCfg.count) {
            em.parts.clear();
            em.lastW = w; em.lastH = h;
            em.cfg = inCfg;
            applyPreset(em.cfg);
            if (inCfg.direction != "random") em.cfg.direction = inCfg.direction;
            if (inCfg.gravity != 0.0f) em.cfg.gravity = inCfg.gravity;
            if (inCfg.wind != 0.0f) em.cfg.wind = inCfg.wind;
            if (inCfg.fade) em.cfg.fade = inCfg.fade;
            if (inCfg.rotate) em.cfg.rotate = inCfg.rotate;
            if (inCfg.trail) em.cfg.trail = inCfg.trail;
            if (inCfg.shape != "circle") em.cfg.shape = inCfg.shape;
            for (int i = 0; i < em.cfg.count; i++) {
                Particle p;
                initParticle(p, em.cfg, w, h);
                em.parts.push_back(p);
            }
        }
        return em;
    }
    inline void updateEmitter(Emitter& em, int w, int h) {
        const auto& cfg = em.cfg;
        for (size_t i = 0; i < em.parts.size(); i++) {
            auto& p = em.parts[i];
            p.vy += cfg.gravity;
            p.vx += cfg.wind * 0.05f;
            p.x += p.vx * cfg.speed;
            p.y += p.vy * cfg.speed;
            p.angle += p.vAngle;
            p.life++;
            if (cfg.type == "matrix" && (p.life % 12 == 0)) {
                p.ch = (char)('0' + (int)rndFloat(0.0f, 10.0f));
            }
            bool dead = (p.life >= p.maxLife);
            if (cfg.direction == "down" && p.y > (float)h + 20.0f) dead = true;
            else if (cfg.direction == "up" && p.y < -20.0f) dead = true;
            else if (p.x < -30.0f || p.x >(float)w + 30.0f) dead = true;
            if (dead) {
                initParticle(p, cfg, w, h);
                p.life = 0;
            }
        }
    }
}
inline size_t utf8_prev_pos(const LumeString& str, size_t pos) {
    if (pos == 0) return 0;
    pos--;
    while (pos > 0 && ((uint8_t)str[pos] & 0xC0) == 0x80) {
        pos--;
    }
    return pos;
}
inline size_t utf8_next_pos(const LumeString& str, size_t pos) {
    if (pos >= str.length()) return str.length();
    pos++;
    while (pos < str.length() && ((uint8_t)str[pos] & 0xC0) == 0x80) {
        pos++;
    }
    return pos;
}
namespace Bindings {
    struct InputState;
    struct SliderState;
    extern LumeMap<LumeString, LumeString> g_texts;
    struct SliderState {
        float val = 0.0f;
        float minVal = 0.0f;
        float maxVal = 100.0f;
        int x = 0, y = 0, w = 200, h = 24;
        bool dragging = false;
    };
    LumeMap<LumeString, SliderState> g_sliders;
    LumeMap<LumeString, bool> g_toggles;
    inline float get_slider(const char* id) {
        auto it = g_sliders.find(id);
        return it != g_sliders.end() ? it->second.val : 0.0f;
    }
    inline void set_slider(const char* id, float v) {
        g_sliders[id].val = v;
        invalidateContent();
    }
    inline bool get_toggle(const char* id) {
        auto it = g_toggles.find(id);
        return it != g_toggles.end() ? it->second : false;
    }
    inline void set_toggle(const char* id, bool state) {
        g_toggles[id] = state;
        invalidateContent();
    }
    struct InputState {
        LumeString text, placeholder;
        int x = 0, y = 0, w = 250, h = 28;
        bool focused = false;
        int cursor = 0;
        int selStart = -1;
        bool multiline = false;
        int scrollX = 0, scrollY = 0;
    };
    void deleteSelection(InputState& inp) {
        if (inp.selStart == -1 || inp.selStart == inp.cursor) return;
        size_t s = (size_t)lume_min(inp.cursor, inp.selStart);
        size_t e = (size_t)lume_max(inp.cursor, inp.selStart);
        while (s > 0 && ((uint8_t)inp.text[s] & 0xC0) == 0x80) s--;
        while (e < inp.text.length() && ((uint8_t)inp.text[e] & 0xC0) == 0x80) e++;
        if (e > s) {
            inp.text.erase(s, e - s);
        }
        inp.cursor = (int)s;
        inp.selStart = -1;
    }
    int getCursorPosFromXY(HDC dc, const LumeString& text, int lx, int ly, bool multi) {
        int fontH = 16;
        if (!multi) ly = 0;
        int targetLine = lume_max(0, ly / fontH);
        int currentLine = 0;
        int lineStart = 0;
        for (size_t i = 0; i <= text.length(); i++) {
            if (i == text.length() || text[i] == '\n') {
                if (currentLine == targetLine || i == text.length()) {
                    size_t bestI = lineStart;
                    int minDist = 999999;
                    for (size_t j = lineStart; j <= i; j = utf8_next_pos(text, j)) {
                        SIZE sz = { 0, 0 };
                        GetTextExtentPoint32U(dc, text.c_str() + lineStart, (int)(j - lineStart), &sz);
                        int d = lume_abs((int)sz.cx - lx);
                        if (d < minDist) {
                            minDist = d;
                            bestI = j;
                        }
                        else if (sz.cx > lx) break;
                        if (j == i) break;
                    }
                    return (int)bestI;
                }
                currentLine++;
                lineStart = (int)i + 1;
            }
        }
        return (int)text.length();
    }
    void getXYFromCursor(HDC dc, const LumeString& text, int index, bool multi, int& outX, int& outY) {
        int fontH = 16;
        outX = 0;
        outY = 0;
        int currentLine = 0, lineStart = 0;
        for (int i = 0; i <= text.length(); i++) {
            if (i == index) {
                SIZE sz; GetTextExtentPoint32U(dc, text.c_str() + lineStart, i - lineStart, &sz);
                outX = sz.cx;
                outY = multi ? (currentLine * fontH) : 0;
                return;
            }
            if (text[i] == '\n') {
                currentLine++;
                lineStart = i + 1;
            }
        }
    }
    LumeMap<LumeString, InputState> g_inputs;
    LumeMap<LumeString, LumeString> g_texts;
    LumeMap<LumeString, int> g_offsets_y;
    LumeMap<LumeString, float> g_shimmer_offsets;
    LumeMap<LumeString, LumeAction> g_clicks;
    LumeMap<LumeString, LumeAction> rightClicks;
    LumeMap<LumeString, LumeAction> g_rightClicks;
    bool g_keyPressed[256] = {false};
    bool g_keyReleased[256] = {false};
    LumeString g_focusId;
    void reset() {
        g_clicks.clear();
        g_rightClicks.clear();
        memset(g_keyPressed, 0, sizeof(g_keyPressed));
        memset(g_keyReleased, 0, sizeof(g_keyReleased));
        g_texts.clear();
        g_offsets_y.clear();
        g_shimmer_offsets.clear();
        g_inputs.clear();
        g_focusId.clear();
    }
    void set_prop(const char* id, const char* prop, const char* val) {
        auto e = HTP::findById(g_doc.root, id);
        if (e) {
            bool found = false;
            for (auto& pair : e->props.d) {
                if (pair.first == prop) {
                    pair.second = val;
                    found = true;
                    break;
                }
            }
            if (!found) e->props.d.push_back({prop, val});
            if (fast_streq(prop, "content")) {
                g_texts[id] = val;
            }

            invalidateDOM();
        }
    }
    const char* get_node_prop(const char* id, const char* prop, const char* def) {
        auto e = HTP::findById(g_doc.root, id);
        if (e) return e->props.get(prop, def);
        return def;
    }
    void set_inner_htp(const char* id, const char* htp) {
        auto e = HTP::findById(g_doc.root, id);
        if (e) {
            HTP::Parser p;
            HTP::Doc temp = p.parse(htp);
            e->children = temp.root->children;
            g_domIdMap.clear();
            HTP::indexDomTree(g_doc.root);
            invalidateDOM();
        }
    }
    void set_text(const char* id, const char* t) {
        LumeString nv = t;
        auto& c = g_texts[id];
        if (c != nv) {
            c = nv;
            auto i = g_inputs.find(id);
            if (i != g_inputs.end()) i->second.text = nv;
            if (HTP::findById(::g_doc.root, id)) {
                invalidateDOM();
            }
            else {
                invalidateContent();
            }
        }
    }
    const char* get_text(const char* id) {
        auto i = g_texts.find(id);
        if (i != g_texts.end()) return i->second.c_str();
        auto j = g_inputs.find(id);
        if (j != g_inputs.end()) return j->second.text.c_str();
        return "";
    }
    void set_offset_y(const char* id, int o) {
        auto& c = g_offsets_y[id];
        if (c != o) {
            c = o;
            if (HTP::findById(::g_doc.root, id)) {
                invalidateDOM();
            }
        }
    }
    int get_offset_y(const char* id) {
        auto i = g_offsets_y.find(id);
        return i != g_offsets_y.end() ? i->second : 0;
    }
    void set_shimmer(const char* id, float s) {
        auto& c = g_shimmer_offsets[id];
        if (c != s) {
            c = s;
            if (HTP::findById(::g_doc.root, id)) {
                invalidateDOM();
            }
        }
    }
    void on_click(const char* id, LumeAction action) {
        g_clicks[id] = static_cast<LumeAction&&>(action);
    }
    void on_right_click(const char* id, LumeAction action) {
        g_rightClicks[id] = static_cast<LumeAction&&>(action);
    }
    void fire_click(const char* id) {
        auto i = g_clicks.find(id);
        if (i != g_clicks.end()) i->second();
    }
    void fire_right_click(const char* id) {
        auto i = g_rightClicks.find(id);
        if (i != g_rightClicks.end()) i->second();
    }
    bool window_active() {
        HWND fg = GetForegroundWindow();
        return (fg == g_mainWnd) || (GetAncestor(fg, GA_ROOT) == g_mainWnd);
    }
    inline bool can_receive_input() {
        if (!window_active()) return false;
        if (g_tabIdx != ::g_selectedTab) return false;
        if (GetFocus() == g_addressBar || !g_focusId.empty()) return false;
        return true;
    }
    bool is_key_pressed(int vk) {
        if (!can_receive_input()) return false;
        int key = vk & 0xFF;
        bool res = g_keyPressed[key];
        g_keyPressed[key] = false;
        return res;
    }
    bool is_key_released(int vk) {
        if (!can_receive_input()) return false;
        int key = vk & 0xFF;
        bool res = g_keyReleased[key];
        g_keyReleased[key] = false;
        return res;
    }
    bool key_down(int vk) {
        if (!can_receive_input()) return false;
        return (GetAsyncKeyState(vk) & 0x8000) != 0;
    }
    void get_mouse(int* x, int* y) {
        if (!g_opt_lua_mouse || !can_receive_input()) {
            *x = 0;
            *y = 0;
            return;
        }
        POINT p; GetCursorPos(&p);
        if (g_mainWnd) ScreenToClient(g_mainWnd, &p);
        *x = p.x;
        *y = g_fullscreenCanvas ? p.y : (p.y - TOOLBAR_H);
    }
    void get_mouse_delta(int* dx, int* dy) {
        if (!g_opt_lua_mouse || !can_receive_input()) {
            *dx = 0;
            *dy = 0;
            return;
        }
        *dx = g_mouseDeltaX;
        *dy = g_mouseDeltaY;
        g_mouseDeltaX = 0;
        g_mouseDeltaY = 0;
    }
    int get_mouse_wheel() {
        if (!g_opt_lua_mouse || !can_receive_input()) return 0;
        int res = g_mouseWheelDelta;
        g_mouseWheelDelta = 0;
        return res;
    }
    bool capture_mouse(const char* id, int mode) {
        captureCanvasMouse(id, mode);
        return g_mouseCaptured;
    }
    void get_canvas_mouse(const char* id, int* x, int* y) {
        auto v = GLCanvas::find(id);
        if (!v || !v->valid) {
            *x = 0;
            *y = 0;
            return;
        }
        POINT p; GetCursorPos(&p);
        ScreenToClient(PageViewportGL::getHwnd(), &p);
        if (g_fullscreenCanvas) {
            *x = p.x; *y = p.y;
        }
        else {
            *x = p.x - v->x;
            *y = p.y - v->y;
        }
    }
    void release_mouse() {::releaseMouse();}
    bool is_mouse_captured() {return g_mouseCaptured;}
    void fullscreen_canvas(const char* id, int enter) {
        if (enter) enterFullscreenCanvas(id);
        else exitFullscreenCanvas();
    }
    bool is_fullscreen() {
        return g_fullscreenCanvas;
    }
    void navigate(const char* url) {
        LumeString* u = new LumeString(url);
        PostMessage(g_mainWnd, WM_NAVIGATE_DEFERRED, (WPARAM)u, 0);
    }
    void alert(const char* msg) {
        consoleLog(LumeString("[Alert] ") + (msg ? msg : ""));
    }
    void refresh() {invalidateContent();}
    const char* get_input(const char* id) {
        auto i = g_inputs.find(id);
        return i != g_inputs.end() ? i->second.text.c_str() : "";
    }
    void set_input(const char* id, const char* t) {
        g_inputs[id].text = t;
        g_inputs[id].cursor = lstrlenA(t);
        invalidateContent();
    }
    bool isLocalAccessAllowed() {
        return (g_curUrl.find("http://") != 0 && g_curUrl.find("https://") != 0);
    }
    void http_request(const char* url, LumeString& out_body, int& out_code, const char* method, const char* headers, const char* body) {
        if (!g_opt_lua_http) {
            out_body = "SECURITY_ERROR: HTTP requests are disabled by user.";
            out_code = 403; return;
        }
        LumeString reqUrl = url;
        if (reqUrl.find("file://") == 0 && !isLocalAccessAllowed()) {
            out_body = "SECURITY_ERROR: Remote pages cannot access local files.";
            out_code = 403; return;
        }
        auto r = Net::fetchEx(Net::URL::parse(reqUrl), method ? method : "GET", headers ? headers : "", body ? body : "", true);
        out_body = r.body;
        out_code = r.code;
    }
    void http_request(const char* url, LumeString& out_body, int& out_code) {
        http_request(url, out_body, out_code, "GET", "", "");
    }
}
namespace DeclarativeActions {
    inline void execute(const LumeString& script) {
        if (script.empty()) return;
        size_t pos = 0;
        while (pos < script.length()) {
            size_t sc = script.find(';', pos);
            LumeString cmd = (sc == LumeString::npos) ? script.substr(pos) : script.substr(pos, sc - pos);
            pos = (sc == LumeString::npos) ? script.length() : sc + 1;
            while (!cmd.empty() && (cmd.front() == ' ' || cmd.front() == '\t')) cmd.erase(cmd.begin());
            while (!cmd.empty() && (cmd.back() == ' ' || cmd.back() == '\t' || cmd.back() == '\r')) cmd.pop_back();
            if (cmd.empty()) continue;
            size_t c1 = cmd.find(':');
            if (c1 == LumeString::npos) continue;
            LumeString act = cmd.substr(0, c1);
            LumeString rest = cmd.substr(c1 + 1);
            if (act == "set_text") {
                size_t c2 = rest.find(':');
                if (c2 != LumeString::npos) {
                    LumeString id = rest.substr(0, c2);
                    LumeString val = rest.substr(c2 + 1);
                    Bindings::set_text(id.c_str(), val.c_str());
                }
            }
            else if (act == "set_prop") {
                size_t c2 = rest.find(':');
                if (c2 != LumeString::npos) {
                    LumeString id = rest.substr(0, c2);
                    LumeString pRest = rest.substr(c2 + 1);
                    size_t c3 = pRest.find(':');
                    if (c3 != LumeString::npos) {
                        LumeString prop = pRest.substr(0, c3);
                        LumeString val = pRest.substr(c3 + 1);
                        Bindings::set_prop(id.c_str(), prop.c_str(), val.c_str());
                    }
                }
            }
            else if (act == "toggle_prop") {
                size_t c2 = rest.find(':');
                if (c2 != LumeString::npos) {
                    LumeString id = rest.substr(0, c2);
                    LumeString pRest = rest.substr(c2 + 1);
                    size_t c3 = pRest.find(':');
                    if (c3 != LumeString::npos) {
                        LumeString prop = pRest.substr(0, c3);
                        LumeString vals = pRest.substr(c3 + 1);
                        size_t c4 = vals.find(':');
                        if (c4 != LumeString::npos) {
                            LumeString v1 = vals.substr(0, c4);
                            LumeString v2 = vals.substr(c4 + 1);
                            const char* cur = Bindings::get_node_prop(id.c_str(), prop.c_str(), "");
                            if (fast_streq(cur, v1.c_str())) {
                                Bindings::set_prop(id.c_str(), prop.c_str(), v2.c_str());
                            }
                            else {
                                Bindings::set_prop(id.c_str(), prop.c_str(), v1.c_str());
                            }
                        }
                    }
                }
            }
            else if (act == "copy") {
                Plugins::hostClipboardSet(rest.c_str());
            }
            else if (act == "alert") {
                MessageBoxU(g_mainWnd, rest.c_str(), "Lume", MB_OK | MB_ICONINFORMATION);
            }
            else if (act == "navigate") {
                Bindings::navigate(rest.c_str());
            }
        }
    }
}
#define LUA_PANIC_CODE 0xE0000001
static int g_timerN = 10000;
namespace CustomShaders {
    void clear();
}
namespace Script {
    static bool safeCall(lua_State* L, int nargs, int nresults, const char* contextName = "Lua Error") {
        if (!L) return false;
        __try {
            if (lua_pcall(L, nargs, nresults, 0) != 0) {
                const char* err = lua_tostring(L, -1);
                consoleLog(LumeString("[") + contextName + "] " + (err ? err : "Unknown error"));
                lua_pop(L, 1);
                return false;
            }
        }
        __except (GetExceptionCode() == LUA_PANIC_CODE ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {
            return false;
        }
        return true;
    }
    LumeMap<int, int> g_timerRefs;
    LumeMap<LumeString, int> g_canvasClickRefs;
    int g_keyDownRef = -1;
    lua_State* g_L = nullptr;
static int l_set_prop(lua_State* L) {
    Bindings::set_prop(luaL_checkstring(L, 1), luaL_checkstring(L, 2), luaL_checkstring(L, 3));
    return 0;
}
static int l_get_node_prop(lua_State* L) {
    lua_pushstring(L, Bindings::get_node_prop(luaL_checkstring(L, 1), luaL_checkstring(L, 2), luaL_optstring(L, 3, "")));
    return 1;
}
static int l_set_inner_htp(lua_State* L) {
    Bindings::set_inner_htp(luaL_checkstring(L, 1), luaL_checkstring(L, 2));
    return 0;
}
static int l_set_text(lua_State* L) {
    Bindings::set_text(luaL_checkstring(L, 1), luaL_checkstring(L, 2));
    return 0;
}
static int l_get_text(lua_State* L) {
    lua_pushstring(L, Bindings::get_text(luaL_checkstring(L, 1)));
    return 1;
}
static int l_get_slider(lua_State* L) {
    lua_pushnumber(L, Bindings::get_slider(luaL_checkstring(L, 1)));
    return 1;
}
static int l_set_slider(lua_State* L) {
    Bindings::set_slider(luaL_checkstring(L, 1), (float)luaL_checknumber(L, 2));
    return 0;
}
static int l_get_toggle(lua_State* L) {
    lua_pushboolean(L, Bindings::get_toggle(luaL_checkstring(L, 1)) ? 1 : 0);
    return 1;
}
static int l_set_toggle(lua_State* L) {
    Bindings::set_toggle(luaL_checkstring(L, 1), lua_toboolean(L, 2) != 0);
    return 0;
}
static int l_set_offset_y(lua_State* L) {
    Bindings::set_offset_y(luaL_checkstring(L, 1), (int)luaL_checkinteger(L, 2));
    return 0;
}
static int l_get_offset_y(lua_State* L) {
    lua_pushinteger(L, Bindings::get_offset_y(luaL_checkstring(L, 1)));
    return 1;
}
static int l_set_shimmer(lua_State* L) {
    Bindings::set_shimmer(luaL_checkstring(L, 1), (float)luaL_checknumber(L, 2));
    return 0;
}
static void lua_click_invoker(void* ctx) {
    int ref = (int)(intptr_t)ctx;
    if (Script::g_L && ref != LUA_NOREF) {
        lua_rawgeti(Script::g_L, LUA_REGISTRYINDEX, ref);
        Script::safeCall(Script::g_L, 0, 0, "Click Event Error");
    }
}
static int l_on_click(lua_State* L) {
    const char* id = luaL_checkstring(L, 1);
    luaL_checktype(L, 2, LUA_TFUNCTION);
    lua_pushvalue(L, 2);
    int ref = luaL_ref(L, LUA_REGISTRYINDEX);
    Bindings::on_click(id, LumeAction(lua_click_invoker, (void*)(intptr_t)ref));
    return 0;
}
static int l_on_right_click(lua_State* L) {
    const char* id = luaL_checkstring(L, 1);
    luaL_checktype(L, 2, LUA_TFUNCTION);
    lua_pushvalue(L, 2);
    int ref = luaL_ref(L, LUA_REGISTRYINDEX);
    Bindings::on_right_click(id, LumeAction(lua_click_invoker, (void*)(intptr_t)ref));
    return 0;
}
static int l_is_key_pressed(lua_State* L) {
    lua_pushboolean(L, Bindings::is_key_pressed((int)luaL_checkinteger(L, 1)) ? 1 : 0);
    return 1;
}
static int l_is_key_released(lua_State* L) {
    lua_pushboolean(L, Bindings::is_key_released((int)luaL_checkinteger(L, 1)) ? 1 : 0);
    return 1;
}
static int l_get_mouse(lua_State* L) {
    int x, y; Bindings::get_mouse(&x, &y);
    lua_pushinteger(L, x);
    lua_pushinteger(L, y);
    return 2;
}
static int l_get_mouse_delta(lua_State* L) {
    int dx, dy; Bindings::get_mouse_delta(&dx, &dy);
    lua_pushinteger(L, dx);
    lua_pushinteger(L, dy);
    return 2;
}
static int l_get_mouse_wheel(lua_State* L) {
    lua_pushinteger(L, Bindings::get_mouse_wheel());
    return 1;
}
static int l_capture_mouse(lua_State* L) {
    lua_pushboolean(L, Bindings::capture_mouse(luaL_checkstring(L, 1), (int)luaL_optinteger(L, 2, 0)) ? 1 : 0);
    return 1;
}
static int l_get_canvas_mouse(lua_State* L) {
    int x, y; Bindings::get_canvas_mouse(luaL_checkstring(L, 1), &x, &y); lua_pushinteger(L, x); lua_pushinteger(L, y);
    return 2;
}
static int l_release_mouse(lua_State* L) {
    Bindings::release_mouse();
    return 0;
}
static int l_is_mouse_captured(lua_State* L) {
    lua_pushboolean(L, Bindings::is_mouse_captured() ? 1 : 0);
    return 1;
}
static int l_fullscreen_canvas(lua_State* L) {
    Bindings::fullscreen_canvas(luaL_checkstring(L, 1), lua_toboolean(L, 2));
    return 0;
}
static int l_is_fullscreen(lua_State* L) {
    lua_pushboolean(L, Bindings::is_fullscreen() ? 1 : 0);
    return 1;
}
static int l_window_active(lua_State* L) {
    lua_pushboolean(L, Bindings::window_active() ? 1 : 0);
    return 1;
}
static bool isLocalAccessAllowed() {
    return (g_curUrl.find("http://") != 0 && g_curUrl.find("https://") != 0);
}
static int l_http(lua_State* L) {
    if (!g_opt_lua_http) {
        lua_pushnil(L);
        lua_pushstring(L, "SECURITY_ERROR: HTTP requests are disabled");
        return 2;
    }
    LumeString url;
    LumeString method = "GET";
    LumeString headers = "";
    LumeString postData = "";
    int callbackIdx = -1;
    if (lua_istable(L, 1)) {
        lua_getfield(L, 1, "url");
        if (lua_isstring(L, -1)) url = lua_tostring(L, -1);
        lua_pop(L, 1);
        lua_getfield(L, 1, "method");
        if (lua_isstring(L, -1)) method = lua_tostring(L, -1);
        lua_pop(L, 1);
        lua_getfield(L, 1, "headers");
        if (lua_isstring(L, -1)) headers = lua_tostring(L, -1);
        lua_pop(L, 1);
        lua_getfield(L, 1, "body");
        if (lua_isstring(L, -1)) postData = lua_tostring(L, -1);
        lua_pop(L, 1);
        lua_getfield(L, 1, "callback");
        if (lua_isfunction(L, -1)) callbackIdx = lua_gettop(L);
        else lua_pop(L, 1);
    }
    else {
        url = luaL_checkstring(L, 1);
        if (lua_isfunction(L, 2)) callbackIdx = 2;
    }
    if (url.find("file://") == 0 && !isLocalAccessAllowed()) {
        lua_pushnil(L);
        lua_pushstring(L, "SECURITY_ERROR: Cannot access local file");
        return 2;
    }
    if (callbackIdx != -1) {
        lua_pushvalue(L, callbackIdx);
        int ref = luaL_ref(L, LUA_REGISTRYINDEX);
        LumeThread::RunAsync([url, method, headers, postData, ref]() {
            auto r = Net::fetchEx(Net::URL::parse(url), method, headers, postData, true);
            LumeThread::RunAsync([r, ref]() {
                if (Script::g_L && ref != LUA_NOREF) {
                    lua_rawgeti(Script::g_L, LUA_REGISTRYINDEX, ref);
                    lua_pushinteger(Script::g_L, r.code);
                    lua_pushlstring(Script::g_L, r.body.data(), r.body.size());
                    Script::safeCall(Script::g_L, 2, 0, "Async HTTP Callback");
                    luaL_unref(Script::g_L, LUA_REGISTRYINDEX, ref);
                }
                });
            });
        lua_pushboolean(L, 1);
        return 1;
    }
    LumeString body;
    int code = 0;
    Bindings::http_request(url.c_str(), body, code, method.c_str(), headers.c_str(), postData.c_str());
    lua_pushlstring(L, body.data(), body.size());
    lua_pushinteger(L, code);
    return 2;
}
static int l_navigate(lua_State* L) {
    Bindings::navigate(luaL_checkstring(L, 1));
    return 0;
}
static int l_alert(lua_State* L) {
    Bindings::alert(luaL_checkstring(L, 1));
    return 0;
}
static int l_refresh(lua_State* L) {
    Bindings::refresh();
    return 0;
}
static int l_get_input(lua_State* L) {
    lua_pushstring(L, Bindings::get_input(luaL_checkstring(L, 1)));
    return 1;
}
static int l_set_input(lua_State* L) {
    Bindings::set_input(luaL_checkstring(L, 1), luaL_checkstring(L, 2));
    return 0;
}
static int l_key_down(lua_State* L) {
    lua_pushboolean(L, Bindings::key_down((int)luaL_checkinteger(L, 1)) ? 1 : 0);
    return 1;
}
static int l_is_loaded_plugin(lua_State* L) {
    const char* name = luaL_checkstring(L, 1);
    bool found = false;
    for (const auto& p : Plugins::g_plugins) {
        if (!p.enabled) continue;
        if (fast_streq(p.name.c_str(), name)) {
            found = true;
            break;
        }
        LumeString shortName = p.name;
        size_t dot = shortName.find_last_of('.');
        if (dot != LumeString::npos) shortName = shortName.substr(0, dot);
        if (fast_streq(shortName.c_str(), name)) {
            found = true;
            break;
        }
    }
    lua_pushboolean(L, found ? 1 : 0);
    return 1;
}
static int l_gl_available(lua_State* L) {
    lua_pushboolean(L, GLLoader::available() ? 1 : 0);
    return 1;
}
static int l_gl_begin(lua_State* L) {
    if (!GLLoader::available()) {
        lua_pushboolean(L, 0);
        return 1;
    }
    const char* id = luaL_checkstring(L, 1);
    int w = (int)luaL_optinteger(L, 2, 0);
    int h = (int)luaL_optinteger(L, 3, 0);
    lua_pushboolean(L, GLCanvas::beginRender(id, w, h) ? 1 : 0);
    return 1;
}
static int l_gl_end(lua_State* L) {
    const char* id = luaL_checkstring(L, 1);
    GLCanvas::endRender(id);
    return 0;
}
static int l_gl_refresh(lua_State* L) {
    const char* id = luaL_checkstring(L, 1);
    GLCanvas::refresh(id);
    return 0;
}
static int l_gl_clear(lua_State* L) {
    GLbitfield mask = GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT;
    if (lua_isnumber(L, 1) && lua_isnoneornil(L, 2)) {
        mask = (GLbitfield)lua_tointeger(L, 1);
    }
    else if (lua_isnumber(L, 1)) {
        float r = (float)luaL_optnumber(L, 1, 0.0);
        float g = (float)luaL_optnumber(L, 2, 0.0);
        float b = (float)luaL_optnumber(L, 3, 0.0);
        float a = (float)luaL_optnumber(L, 4, 1.0);
        ::glClearColor(r, g, b, a);
    }
    ::glClear(mask);
    return 0;
}
static int l_gl_active_texture(lua_State* L) {
    int unit = (int)luaL_checkinteger(L, 1);
    GLenum texUnit = (unit < 32) ? (GLenum)(0x84C0 + unit) : (GLenum)unit;
    if (glActiveTexture) glActiveTexture(texUnit);
    return 0;
}
static int l_gl_viewport(lua_State* L) {
    glViewport((int)luaL_checkinteger(L, 1), (int)luaL_checkinteger(L, 2), (int)luaL_checkinteger(L, 3), (int)luaL_checkinteger(L, 4));
    return 0;
}
static int l_gl_enable(lua_State* L) {
    glEnable((GLenum)luaL_checkinteger(L, 1));
    return 0;
}
static int l_gl_disable(lua_State* L) {
    glDisable((GLenum)luaL_checkinteger(L, 1));
    return 0;
}
static GLuint compileShaderSrc(GLenum type, const char* src) {
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, nullptr);
    glCompileShader(s);
    GLint ok = 0;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[1024] = {};
        glGetShaderInfoLog(s, 1024, nullptr, log);
        consoleLog(LumeString("[Shader Error] ") + log);
        glDeleteShader(s);
        return 0;
    }
    return s;
}
static int l_gl_create_program(lua_State* L) {
    const char* vs_src = luaL_checkstring(L, 1);
    const char* fs_src = luaL_checkstring(L, 2);
    const char* gs_src = luaL_optstring(L, 3, nullptr);
    GLuint vs = compileShaderSrc(GL_VERTEX_SHADER, vs_src);
    GLuint fs = compileShaderSrc(GL_FRAGMENT_SHADER, fs_src);
    GLuint gs = gs_src ? compileShaderSrc(0x8DD9, gs_src) : 0;
    if (!vs || !fs || (gs_src && !gs)) {
        if (vs) glDeleteShader(vs);
        if (fs) glDeleteShader(fs);
        if (gs) glDeleteShader(gs);
        lua_pushnil(L);
        return 1;
    }
    GLuint prog = glCreateProgram();
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);
    if (gs) glAttachShader(prog, gs);
    glLinkProgram(prog);
    GLint linked = 0;
    glGetProgramiv(prog, GL_LINK_STATUS, &linked);
    if (!linked) {
        char log[1024] = {};
        glGetProgramInfoLog(prog, 1024, nullptr, log);
        consoleLog(LumeString("[Shader Error] ") + log);
        glDeleteProgram(prog);
        lua_pushnil(L);
        return 1;
    }
    glDeleteShader(vs);
    glDeleteShader(fs);
    int id = ModernGL::g_nextProgramId++;
    ModernGL::g_programs[id] = prog;
    lua_pushinteger(L, id);
    return 1;
}
static int l_gl_use_program(lua_State* L) {
    int id = (int)luaL_checkinteger(L, 1);
    auto it = ModernGL::g_programs.find(id);
    if (it != ModernGL::g_programs.end()) {
        glUseProgram(it->second);
    }
    else {
        glUseProgram(0);
    }
    return 0;
}
static int l_gl_delete_program(lua_State* L) {
    int id = (int)luaL_checkinteger(L, 1);
    auto it = ModernGL::g_programs.find(id);
    if (it != ModernGL::g_programs.end()) {
        if (it->second && glDeleteProgram) glDeleteProgram(it->second);
        ModernGL::g_programs.erase(it);
    }
    return 0;
}
static int l_gl_create_mesh(lua_State* L) {
    luaL_checktype(L, 1, LUA_TTABLE);
    int vCount = (int)luaL_len(L, 1);
    LumeVector<float> verts;
    verts.reserve(vCount);
    for (int i = 1; i <= vCount; i++) {
        lua_rawgeti(L, 1, i);
        verts.push_back((float)lua_tonumber(L, -1));
        lua_pop(L, 1);
    }
    LumeVector<unsigned int> indices;
    if (lua_istable(L, 2)) {
        int iCount = (int)luaL_len(L, 2);
        indices.reserve(iCount);
        for (int i = 1; i <= iCount; i++) {
            lua_rawgeti(L, 2, i);
            indices.push_back((unsigned int)lua_tointeger(L, -1));
            lua_pop(L, 1);
        }
    }
    int stride = (int)luaL_optinteger(L, 3, 3);
    ModernGL::Mesh mesh = {};
    mesh.vertexCount = (int)(verts.size() / stride);
    mesh.indexCount = (int)indices.size();
    glGenVertexArrays(1, &mesh.vao);
    glGenBuffers(1, &mesh.vbo);
    glBindVertexArray(mesh.vao);
    glBindBuffer(GL_ARRAY_BUFFER, mesh.vbo);
    glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(float), verts.data(), GL_STATIC_DRAW);
    if (mesh.indexCount > 0) {
        glGenBuffers(1, &mesh.ebo);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);
    }
    if (stride == 3) {
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    }
    else if (stride == 5) {
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    }
    else if (stride == 6) {
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    }
    else if (stride == 8) {
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(2);
        glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(5 * sizeof(float)));
    }
    glBindVertexArray(0);
    int id = ModernGL::g_nextMeshId++;
    ModernGL::g_meshes[id] = mesh;
    lua_pushinteger(L, id);
    return 1;
}
static int l_gl_delete_mesh(lua_State* L) {
    int id = (int)luaL_checkinteger(L, 1);
    auto it = ModernGL::g_meshes.find(id);
    if (it != ModernGL::g_meshes.end()) {
        if (it->second.vao) glDeleteVertexArrays(1, &it->second.vao);
        if (it->second.vbo) glDeleteBuffers(1, &it->second.vbo);
        if (it->second.ebo) glDeleteBuffers(1, &it->second.ebo);
        ModernGL::g_meshes.erase(it);
    }
    return 0;
}
static int l_gl_draw_mesh(lua_State* L) {
    if (!lua_isnumber(L, 1)) return 0;
    int id = (int)lua_tointeger(L, 1);
    if (id <= 0) return 0;
    GLenum mode = (GLenum)luaL_optinteger(L, 2, GL_TRIANGLES);
    auto it = ModernGL::g_meshes.find(id);
    if (it != ModernGL::g_meshes.end()) {
        glBindVertexArray(it->second.vao);
        if (it->second.indexCount > 0) {
            glDrawElements(mode, it->second.indexCount, GL_UNSIGNED_INT, 0);
        }
        else {
            glDrawArrays(mode, 0, it->second.vertexCount);
        }
        glBindVertexArray(0);
    }
    return 0;
}
static int l_gl_uniform_mat4(lua_State* L) {
    int progId = (int)luaL_checkinteger(L, 1);
    const char* name = luaL_checkstring(L, 2);
    luaL_checktype(L, 3, LUA_TTABLE);
    float m[16];
    for (int i = 1; i <= 16; i++) {
        lua_rawgeti(L, 3, i);
        m[i - 1] = (float)lua_tonumber(L, -1);
        lua_pop(L, 1);
    }
    auto it = ModernGL::g_programs.find(progId);
    if (it != ModernGL::g_programs.end()) {
        GLint loc = glGetUniformLocation(it->second, name);
        if (loc != -1) glUniformMatrix4fv(loc, 1, GL_FALSE, m);
    }
    return 0;
}
static int l_gl_uniform_4f(lua_State* L) {
    int progId = (int)luaL_checkinteger(L, 1);
    const char* name = luaL_checkstring(L, 2);
    float r = (float)luaL_checknumber(L, 3);
    float g = (float)luaL_checknumber(L, 4);
    float b = (float)luaL_checknumber(L, 5);
    float a = (float)luaL_optnumber(L, 6, 1.0f);
    auto it = ModernGL::g_programs.find(progId);
    if (it != ModernGL::g_programs.end()) {
        GLint loc = glGetUniformLocation(it->second, name);
        if (loc != -1) glUniform4f(loc, r, g, b, a);
    }
    return 0;
}
struct LumeFBO {
    GLuint fbo = 0;
    GLuint colorTex = 0;
    GLuint depthRbo = 0;
    int w = 0, h = 0;
};
static LumeMap<int, LumeFBO> g_fbos;
static int g_nextFboId = 1;
static void clearAllFBOs() {
    for (auto& kv : g_fbos) {
        if (kv.second.colorTex) glDeleteTextures(1, &kv.second.colorTex);
        if (kv.second.depthRbo) glDeleteRenderbuffers(1, &kv.second.depthRbo);
        if (kv.second.fbo) glDeleteFramebuffers(1, &kv.second.fbo);
    }
    g_fbos.clear();
}
static int l_gl_create_fbo(lua_State* L) {
    int w = (int)luaL_checkinteger(L, 1);
    int h = (int)luaL_checkinteger(L, 2);
    LumeFBO fb;
    fb.w = w;
    fb.h = h;
    glGenFramebuffers(1, &fb.fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, fb.fbo);
    glGenTextures(1, &fb.colorTex);
    glBindTexture(GL_TEXTURE_2D, fb.colorTex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, fb.colorTex, 0);
    glGenRenderbuffers(1, &fb.depthRbo);
    glBindRenderbuffer(GL_RENDERBUFFER, fb.depthRbo);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, w, h);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, fb.depthRbo);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        lua_pushnil(L);
        return 1;
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    int id = g_nextFboId++;
    g_fbos[id] = fb;
    lua_pushinteger(L, id);
    lua_pushinteger(L, fb.colorTex);
    return 2;
}
static int l_gl_bind_fbo(lua_State* L) {
    int id = (int)luaL_optinteger(L, 1, 0);
    if (id == 0) {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }
    else {
        auto it = g_fbos.find(id);
        if (it != g_fbos.end()) glBindFramebuffer(GL_FRAMEBUFFER, it->second.fbo);
    }
    return 0;
}
static int l_gl_delete_fbo(lua_State* L) {
    int id = (int)luaL_checkinteger(L, 1);
    auto it = g_fbos.find(id);
    if (it != g_fbos.end()) {
        if (it->second.colorTex) glDeleteTextures(1, &it->second.colorTex);
        if (it->second.depthRbo) glDeleteRenderbuffers(1, &it->second.depthRbo);
        if (it->second.fbo) glDeleteFramebuffers(1, &it->second.fbo);
        g_fbos.erase(it);
    }
    return 0;
}
static int l_gl_draw_mesh_instanced(lua_State* L) {
    int id = (int)luaL_checkinteger(L, 1);
    int count = (int)luaL_checkinteger(L, 2);
    GLenum mode = (GLenum)luaL_optinteger(L, 3, GL_TRIANGLES);
    auto it = ModernGL::g_meshes.find(id);
    if (it != ModernGL::g_meshes.end() && count > 0) {
        glBindVertexArray(it->second.vao);
        if (it->second.indexCount > 0) {
            glDrawElementsInstanced(mode, it->second.indexCount, GL_UNSIGNED_INT, 0, count);
        }
        else {
            glDrawArraysInstanced(mode, 0, it->second.vertexCount, count);
        }
        glBindVertexArray(0);
    }
    return 0;
}
static int l_gl_cull_face(lua_State* L) {
    glCullFace((GLenum)luaL_optinteger(L, 1, GL_BACK));
    return 0;
}
static int l_gl_front_face(lua_State* L) {
    glFrontFace((GLenum)luaL_optinteger(L, 1, GL_CCW));
    return 0;
}
static int l_gl_depth_mask(lua_State* L) {
    glDepthMask(lua_toboolean(L, 1) ? GL_TRUE : GL_FALSE);
    return 0;
}
static int l_gl_depth_func(lua_State* L) {
    glDepthFunc((GLenum)luaL_optinteger(L, 1, GL_LESS));
    return 0;
}
static int l_gl_polygon_mode(lua_State* L) {
    glPolygonMode(GL_FRONT_AND_BACK, (GLenum)luaL_optinteger(L, 1, GL_FILL));
    return 0;
}
static int l_gl_scissor(lua_State* L) {
    glScissor(
        (GLint)luaL_checkinteger(L, 1),
        (GLint)luaL_checkinteger(L, 2),
        (GLsizei)luaL_checkinteger(L, 3),
        (GLsizei)luaL_checkinteger(L, 4)
    );
    return 0;
}
static int l_gl_update_mesh_sub(lua_State* L) {
    int id = (int)luaL_checkinteger(L, 1);
    luaL_checktype(L, 2, LUA_TTABLE);
    int offsetFloats = (int)luaL_optinteger(L, 3, 0);
    auto it = ModernGL::g_meshes.find(id);
    if (it != ModernGL::g_meshes.end()) {
        int vCount = (int)luaL_len(L, 2);
        LumeVector<float> verts(vCount);
        for (int i = 1; i <= vCount; i++) {
            lua_rawgeti(L, 2, i);
            verts[i - 1] = (float)lua_tonumber(L, -1);
            lua_pop(L, 1);
        }
        glBindBuffer(GL_ARRAY_BUFFER, it->second.vbo);
        glBufferSubData(GL_ARRAY_BUFFER, offsetFloats * sizeof(float), verts.size() * sizeof(float), verts.data());
        glBindBuffer(GL_ARRAY_BUFFER, 0);
    }
    return 0;
}
static int l_gl_uniform_1f(lua_State* L) {
    int progId = (int)luaL_checkinteger(L, 1);
    const char* name = luaL_checkstring(L, 2);
    float v0 = (float)luaL_checknumber(L, 3);
    auto it = ModernGL::g_programs.find(progId);
    if (it != ModernGL::g_programs.end() && glUniform1f) {
        GLint loc = glGetUniformLocation(it->second, name);
        if (loc != -1) glUniform1f(loc, v0);
    }
    return 0;
}
static int l_gl_uniform_2f(lua_State* L) {
    int progId = (int)luaL_checkinteger(L, 1);
    const char* name = luaL_checkstring(L, 2);
    float v0 = (float)luaL_checknumber(L, 3);
    float v1 = (float)luaL_checknumber(L, 4);
    auto it = ModernGL::g_programs.find(progId);
    if (it != ModernGL::g_programs.end() && glUniform2f) {
        GLint loc = glGetUniformLocation(it->second, name);
        if (loc != -1) glUniform2f(loc, v0, v1);
    }
    return 0;
}
static int l_gl_uniform_3f(lua_State* L) {
    int progId = (int)luaL_checkinteger(L, 1);
    const char* name = luaL_checkstring(L, 2);
    float v0 = (float)luaL_checknumber(L, 3);
    float v1 = (float)luaL_checknumber(L, 4);
    float v2 = (float)luaL_checknumber(L, 5);
    auto it = ModernGL::g_programs.find(progId);
    if (it != ModernGL::g_programs.end() && glUniform3f) {
        GLint loc = glGetUniformLocation(it->second, name);
        if (loc != -1) glUniform3f(loc, v0, v1, v2);
    }
    return 0;
}
static int l_gl_uniform_mat4_array(lua_State* L) {
    int progId = (int)luaL_checkinteger(L, 1);
    const char* name = luaL_checkstring(L, 2);
    luaL_checktype(L, 3, LUA_TTABLE);
    int totalFloats = (int)luaL_len(L, 3);
    int matCount = totalFloats / 16;
    if (matCount <= 0) return 0;
    LumeVector<float> m(totalFloats);
    for (int i = 1; i <= totalFloats; i++) {
        lua_rawgeti(L, 3, i);
        m[i - 1] = (float)lua_tonumber(L, -1);
        lua_pop(L, 1);
    }
    auto it = ModernGL::g_programs.find(progId);
    if (it != ModernGL::g_programs.end()) {
        GLint loc = glGetUniformLocation(it->second, name);
        if (loc != -1) glUniformMatrix4fv(loc, matCount, GL_FALSE, m.data());
    }
    return 0;
}
namespace ScriptGL {
    static LumeVector<GLuint> g_userTextures;
    inline void trackTexture(GLuint texID) {
        if (texID) g_userTextures.push_back(texID);
    }
    inline void untrackTexture(GLuint texID) {
        for (size_t i = 0; i < g_userTextures.size(); ++i) {
            if (g_userTextures[i] == texID) {
                g_userTextures.erase(g_userTextures.begin() + i);
                break;
            }
        }
    }
    inline void clearTextures() {
        if (!PageViewportGL::makeCurrent()) return;
        for (GLuint id : g_userTextures) {
            if (id) glDeleteTextures(1, &id);
        }
        g_userTextures.clear();
        wglMakeCurrent(nullptr, nullptr);
    }
}
static int l_gl_load_cubemap(lua_State* L) {
    luaL_checktype(L, 1, LUA_TTABLE);
    if (luaL_len(L, 1) < 6) {
        lua_pushnil(L);
        return 1;
    }
    GLuint texID = 0;
    glGenTextures(1, &texID);
    glBindTexture(GL_TEXTURE_CUBE_MAP, texID);
    for (int i = 1; i <= 6; i++) {
        lua_rawgeti(L, 1, i);
        const char* path = lua_tostring(L, -1);
        wchar_t wpath[MAX_PATH];
        MultiByteToWideChar(CP_UTF8, 0, path ? path : "", -1, wpath, MAX_PATH);
        Gdiplus::Bitmap bmp(wpath);
        if (bmp.GetLastStatus() == Gdiplus::Ok) {
            int w = bmp.GetWidth(), h = bmp.GetHeight();
            LumeVector<unsigned char> px(w * h * 4);
            Gdiplus::Rect r(0, 0, w, h);
            Gdiplus::BitmapData bd;
            bmp.LockBits(&r, Gdiplus::ImageLockModeRead, PixelFormat32bppARGB, &bd);
            const unsigned char* src = (const unsigned char*)bd.Scan0;
            for (int y = 0; y < h; y++) {
                for (int x = 0; x < w; x++) {
                    int p = (y * w + x) * 4, sp = y * bd.Stride + x * 4;
                    px[p + 0] = src[sp + 2];
                    px[p + 1] = src[sp + 1];
                    px[p + 2] = src[sp + 0];
                    px[p + 3] = src[sp + 3];
                }
            }
            bmp.UnlockBits(&bd);
            glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + (i - 1), 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
        }
        lua_pop(L, 1);
    }
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, 0x812F, 0x812F);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, 0x8130, 0x812F);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, 0x812F);
    ScriptGL::trackTexture(texID);
    lua_pushinteger(L, texID);
    return 1;
}
static int l_gl_update_texture_rect(lua_State* L) {
    GLuint texID = (GLuint)luaL_checkinteger(L, 1);
    int x = (int)luaL_checkinteger(L, 2);
    int y = (int)luaL_checkinteger(L, 3);
    int w = (int)luaL_checkinteger(L, 4);
    int h = (int)luaL_checkinteger(L, 5);
    luaL_checktype(L, 6, LUA_TTABLE);
    int total = w * h * 4;
    LumeVector<unsigned char> px(total);
    int len = (int)luaL_len(L, 6);
    if (len > total) len = total;
    for (int i = 1; i <= len; i++) {
        lua_rawgeti(L, 6, i);
        px[i - 1] = (unsigned char)lua_tointeger(L, -1);
        lua_pop(L, 1);
    }
    glBindTexture(GL_TEXTURE_2D, texID);
    glTexSubImage2D(GL_TEXTURE_2D, 0, x, y, w, h, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
    return 0;
}
static int l_gl_create_texture_3d(lua_State* L) {
    int w = (int)luaL_checkinteger(L, 1);
    int h = (int)luaL_checkinteger(L, 2);
    int d = (int)luaL_checkinteger(L, 3);
    luaL_checktype(L, 4, LUA_TTABLE);
    int total = w * h * d * 4;
    LumeVector<unsigned char> px(total, 0);
    int len = (int)luaL_len(L, 4);
    if (len > total) len = total;
    for (int i = 1; i <= len; i++) {
        lua_rawgeti(L, 4, i);
        px[i - 1] = (unsigned char)lua_tointeger(L, -1);
        lua_pop(L, 1);
    }
    GLuint texID = 0;
    glGenTextures(1, &texID);
    glBindTexture(GL_TEXTURE_3D, texID);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    if (glTexImage3D) {
        glTexImage3D(GL_TEXTURE_3D, 0, GL_RGBA8, w, h, d, 0, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
    }
    lua_pushinteger(L, texID);
    return 1;
}
static int l_gl_create_compute_program(lua_State* L) {
    const char* cs_src = luaL_checkstring(L, 1);
    if (!glCreateShader || !glDispatchCompute) {
        lua_pushnil(L);
        return 1;
    }
    GLuint cs = glCreateShader(GL_COMPUTE_SHADER);
    glShaderSource(cs, 1, &cs_src, nullptr);
    glCompileShader(cs);
    GLint ok = 0;
    glGetShaderiv(cs, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[1024] = {};
        glGetShaderInfoLog(cs, 1024, nullptr, log);
        consoleLog(LumeString("[Compute Shader Error] ") + log);
        glDeleteShader(cs);
        lua_pushnil(L);
        return 1;
    }
    GLuint prog = glCreateProgram();
    glAttachShader(prog, cs);
    glLinkProgram(prog);
    glDeleteShader(cs);
    GLint linked = 0;
    glGetProgramiv(prog, GL_LINK_STATUS, &linked);
    if (!linked) {
        char log[1024] = {};
        glGetProgramInfoLog(prog, 1024, nullptr, log);
        consoleLog(LumeString("[Compute Link Error] ") + log);
        glDeleteProgram(prog);
        lua_pushnil(L);
        return 1;
    }
    int id = ModernGL::g_nextProgramId++;
    ModernGL::g_programs[id] = prog;
    lua_pushinteger(L, id);
    return 1;
}
static int l_gl_dispatch_compute(lua_State* L) {
    GLuint gx = (GLuint)luaL_checkinteger(L, 1);
    GLuint gy = (GLuint)luaL_optinteger(L, 2, 1);
    GLuint gz = (GLuint)luaL_optinteger(L, 3, 1);
    if (glDispatchCompute) {
        glDispatchCompute(gx, gy, gz);
    }
    return 0;
}
static int l_gl_memory_barrier(lua_State* L) {
    GLbitfield bits = (GLbitfield)luaL_optinteger(L, 1, GL_ALL_BARRIER_BITS);
    if (glMemoryBarrier) glMemoryBarrier(bits);
    return 0;
}
static int l_gl_create_ssbo(lua_State* L) {
    int bindingIndex = (int)luaL_checkinteger(L, 1);
    int floatCount = 0;
    LumeVector<float> data;
    if (lua_istable(L, 2)) {
        floatCount = (int)luaL_len(L, 2);
        data.resize(floatCount);
        for (int i = 1; i <= floatCount; i++) {
            lua_rawgeti(L, 2, i);
            data[i - 1] = (float)lua_tonumber(L, -1);
            lua_pop(L, 1);
        }
    }
    else {
        floatCount = (int)luaL_checkinteger(L, 2);
        data.resize(floatCount);
    }
    GLuint ssbo = 0;
    glGenBuffers(1, &ssbo);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, ssbo);
    glBufferData(GL_SHADER_STORAGE_BUFFER, floatCount * sizeof(float), data.data(), GL_DYNAMIC_DRAW);
    if (glBindBufferBase) {
        glBindBufferBase(GL_SHADER_STORAGE_BUFFER, bindingIndex, ssbo);
    }
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
    lua_pushinteger(L, ssbo);
    return 1;
}
static int l_gl_read_ssbo(lua_State* L) {
    GLuint ssbo = (GLuint)luaL_checkinteger(L, 1);
    int floatCount = (int)luaL_checkinteger(L, 2);
    if (!glGetBufferSubData || floatCount <= 0) return 0;
    LumeVector<float> data(floatCount);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, ssbo);
    glGetBufferSubData(GL_SHADER_STORAGE_BUFFER, 0, floatCount * sizeof(float), data.data());
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
    lua_createtable(L, floatCount, 0);
    for (int i = 0; i < floatCount; i++) {
        lua_pushnumber(L, data[i]);
        lua_rawseti(L, -2, i + 1);
    }
    return 1;
}
static void APIENTRY lume_gl_debug_callback(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar* message, const void* userParam) {
    (void)source; (void)type; (void)id; (void)severity; (void)length; (void)userParam;
    consoleLog(LumeString("[GL DEBUG] ") + message);
}
static int l_gl_enable_debug(lua_State* L) {
    if (glDebugMessageCallback) {
        glEnable(0x92E0);
        glEnable(0x8242);
        glDebugMessageCallback(lume_gl_debug_callback, nullptr);
        if (glDebugMessageControl) {
            glDebugMessageControl(0x1100, 0x1100, 0x1100, 0, nullptr, GL_TRUE);
        }
        consoleLog("[GL DEBUG] KHR Debug Output activated successfully!");
        lua_pushboolean(L, 1);
    }
    else {
        consoleLog("[GL DEBUG] glDebugMessageCallback not supported on this driver.");
        lua_pushboolean(L, 0);
    }
    return 1;
}
static int l_gl_update_buffer(lua_State* L) {
    GLuint buf = (GLuint)luaL_checkinteger(L, 1);
    GLenum target = (GLenum)luaL_optinteger(L, 2, 0x8A11);
    luaL_checktype(L, 3, LUA_TTABLE);
    int offsetFloats = (int)luaL_optinteger(L, 4, 0);
    int count = (int)luaL_len(L, 3);
    LumeVector<float> data(count);
    for (int i = 1; i <= count; i++) {
        lua_rawgeti(L, 3, i);
        data[i - 1] = (float)lua_tonumber(L, -1);
        lua_pop(L, 1);
    }
    glBindBuffer(target, buf);
    glBufferSubData(target, offsetFloats * sizeof(float), count * sizeof(float), data.data());
    glBindBuffer(target, 0);
    return 0;
}
static int l_gl_bind_buffer_base(lua_State* L) {
    GLenum target = (GLenum)luaL_checkinteger(L, 1);
    GLuint index = (GLuint)luaL_checkinteger(L, 2);
    GLuint buffer = (GLuint)luaL_checkinteger(L, 3);
    if (glBindBufferBase) glBindBufferBase(target, index, buffer);
    return 0;
}
static int l_gl_bind_buffer_range(lua_State* L) {
    GLenum target = (GLenum)luaL_checkinteger(L, 1);
    GLuint index = (GLuint)luaL_checkinteger(L, 2);
    GLuint buffer = (GLuint)luaL_checkinteger(L, 3);
    GLintptr offset = (GLintptr)luaL_checkinteger(L, 4);
    GLsizeiptr size = (GLsizeiptr)luaL_checkinteger(L, 5);
    if (glBindBufferRange) glBindBufferRange(target, index, buffer, offset, size);
    return 0;
}
static int l_gl_get_uniform_block_index(lua_State* L) {
    int progId = (int)luaL_checkinteger(L, 1);
    const char* name = luaL_checkstring(L, 2);
    auto it = ModernGL::g_programs.find(progId);
    if (it != ModernGL::g_programs.end() && glGetUniformBlockIndex) {
        GLuint idx = glGetUniformBlockIndex(it->second, name);
        lua_pushinteger(L, idx);
        return 1;
    }
    lua_pushinteger(L, 0xFFFFFFFF);
    return 1;
}
static int l_gl_uniform_block_binding(lua_State* L) {
    int progId = (int)luaL_checkinteger(L, 1);
    GLuint blockIdx = (GLuint)luaL_checkinteger(L, 2);
    GLuint binding = (GLuint)luaL_checkinteger(L, 3);
    auto it = ModernGL::g_programs.find(progId);
    if (it != ModernGL::g_programs.end() && glUniformBlockBinding) {
        glUniformBlockBinding(it->second, blockIdx, binding);
    }
    return 0;
}
static int l_gl_blend_func_separate(lua_State* L) {
    if (glBlendFuncSeparate) {
        glBlendFuncSeparate(
            (GLenum)luaL_checkinteger(L, 1),
            (GLenum)luaL_checkinteger(L, 2),
            (GLenum)luaL_checkinteger(L, 3),
            (GLenum)luaL_checkinteger(L, 4)
        );
    }
    return 0;
}
static int l_gl_blend_equation(lua_State* L) {
    if (glBlendEquation) glBlendEquation((GLenum)luaL_checkinteger(L, 1));
    return 0;
}
static int l_gl_blend_equation_separate(lua_State* L) {
    if (glBlendEquationSeparate) {
        glBlendEquationSeparate(
            (GLenum)luaL_checkinteger(L, 1),
            (GLenum)luaL_checkinteger(L, 2)
        );
    }
    return 0;
}
static int l_gl_patch_parameteri(lua_State* L) {
    if (glPatchParameteri) {
        glPatchParameteri((GLenum)luaL_checkinteger(L, 1), (GLint)luaL_checkinteger(L, 2));
    }
    return 0;
}
static int l_gl_create_sampler(lua_State* L) {
    if (!glGenSamplers) {
        lua_pushnil(L);
        return 1;
    }
    GLuint s = 0;
    glGenSamplers(1, &s);
    lua_pushinteger(L, s);
    return 1;
}
static int l_gl_bind_sampler(lua_State* L) {
    GLuint unit = (GLuint)luaL_checkinteger(L, 1);
    GLuint sampler = (GLuint)luaL_checkinteger(L, 2);
    if (glBindSampler) glBindSampler(unit, sampler);
    return 0;
}
static int l_gl_sampler_parameteri(lua_State* L) {
    GLuint sampler = (GLuint)luaL_checkinteger(L, 1);
    GLenum pname = (GLenum)luaL_checkinteger(L, 2);
    GLint param = (GLint)luaL_checkinteger(L, 3);
    if (glSamplerParameteri) glSamplerParameteri(sampler, pname, param);
    return 0;
}
static int l_gl_delete_sampler(lua_State* L) {
    GLuint sampler = (GLuint)luaL_checkinteger(L, 1);
    if (glDeleteSamplers && sampler) glDeleteSamplers(1, &sampler);
    return 0;
}
static int l_gl_tex_storage_2d(lua_State* L) {
    if (glTexStorage2D) {
        glTexStorage2D(
            (GLenum)luaL_checkinteger(L, 1),
            (GLsizei)luaL_checkinteger(L, 2),
            (GLenum)luaL_checkinteger(L, 3),
            (GLsizei)luaL_checkinteger(L, 4),
            (GLsizei)luaL_checkinteger(L, 5)
        );
    }
    return 0;
}
static int l_gl_tex_storage_3d(lua_State* L) {
    if (glTexStorage3D) {
        glTexStorage3D(
            (GLenum)luaL_checkinteger(L, 1),
            (GLsizei)luaL_checkinteger(L, 2),
            (GLenum)luaL_checkinteger(L, 3),
            (GLsizei)luaL_checkinteger(L, 4),
            (GLsizei)luaL_checkinteger(L, 5),
            (GLsizei)luaL_checkinteger(L, 6)
        );
    }
    return 0;
}
static int l_gl_tex_image_2d_multisample(lua_State* L) {
    if (glTexImage2DMultisample) {
        glTexImage2DMultisample(
            (GLenum)luaL_checkinteger(L, 1),
            (GLsizei)luaL_checkinteger(L, 2),
            (GLenum)luaL_checkinteger(L, 3),
            (GLsizei)luaL_checkinteger(L, 4),
            (GLsizei)luaL_checkinteger(L, 5),
            (GLboolean)lua_toboolean(L, 6)
        );
    }
    return 0;
}
static int l_mat4_transform(lua_State* L) {
    luaL_checktype(L, 1, LUA_TTABLE);
    float x = (float)luaL_optnumber(L, 2, 0.0f);
    float y = (float)luaL_optnumber(L, 3, 0.0f);
    float z = (float)luaL_optnumber(L, 4, 0.0f);
    float sx = (float)luaL_optnumber(L, 5, 1.0f);
    float sy = (float)luaL_optnumber(L, 6, 1.0f);
    float sz = (float)luaL_optnumber(L, 7, 1.0f);
    float ry = (float)luaL_optnumber(L, 8, 0.0f);
    float rx = (float)luaL_optnumber(L, 9, 0.0f);
    Mat4 vp;
    for (int i = 0; i < 16; i++) {
        lua_rawgeti(L, 1, i + 1);
        vp.m[i] = (float)lua_tonumber(L, -1);
        lua_pop(L, 1);
    }

    Mat4 m = Mat4::identity();
    if (ry != 0.0f) m = Mat4::multiply(m, Mat4::rotateY(ry));
    if (rx != 0.0f) m = Mat4::multiply(m, Mat4::rotateX(rx));
    m.m[0] *= sx;
    m.m[1] *= sx;
    m.m[2] *= sx;
    m.m[4] *= sy;
    m.m[5] *= sy;
    m.m[6] *= sy;
    m.m[8] *= sz;
    m.m[9] *= sz;
    m.m[10] *= sz;
    m.m[12] = x;
    m.m[13] = y;
    m.m[14] = z;
    Mat4 mvp = Mat4::multiply(vp, m);
    lua_createtable(L, 16, 0);
    for (int i = 0; i < 16; i++) {
        lua_pushnumber(L, mvp.m[i]);
        lua_rawseti(L, -2, i + 1);
    }
    return 1;
}
static int l_mat4_ortho(lua_State* L) {
    float l = (float)luaL_checknumber(L, 1);
    float r = (float)luaL_checknumber(L, 2);
    float b = (float)luaL_checknumber(L, 3);
    float t = (float)luaL_checknumber(L, 4);
    Mat4 m = {};
    m.m[0] = 2.0f / (r - l);
    m.m[5] = 2.0f / (t - b);
    m.m[10] = -1.0f;
    m.m[12] = -(r + l) / (r - l);
    m.m[13] = -(t + b) / (t - b);
    m.m[15] = 1.0f;
    lua_createtable(L, 16, 0);
    for (int i = 0; i < 16; i++) {
        lua_pushnumber(L, m.m[i]);
        lua_rawseti(L, -2, i + 1);
    }
    return 1;
}
static int l_mat4_perspective(lua_State* L) {
    float fov = (float)luaL_checknumber(L, 1);
    float aspect = (float)luaL_checknumber(L, 2);
    float znear = (float)luaL_checknumber(L, 3);
    float zfar = (float)luaL_checknumber(L, 4);
    Mat4 p = Mat4::perspective(fov, aspect, znear, zfar);
    lua_createtable(L, 16, 0);
    for (int i = 0; i < 16; i++) {
        lua_pushnumber(L, p.m[i]);
        lua_rawseti(L, -2, i + 1);
    }
    return 1;
}
static int l_mat4_lookat(lua_State* L) {
    Mat4 v = Mat4::lookAt(
        (float)luaL_checknumber(L, 1), (float)luaL_checknumber(L, 2), (float)luaL_checknumber(L, 3),
        (float)luaL_checknumber(L, 4), (float)luaL_checknumber(L, 5), (float)luaL_checknumber(L, 6),
        (float)luaL_optnumber(L, 7, 0.0f), (float)luaL_optnumber(L, 8, 1.0f), (float)luaL_optnumber(L, 9, 0.0f)
    );
    lua_createtable(L, 16, 0);
    for (int i = 0; i < 16; i++) {
        lua_pushnumber(L, v.m[i]);
        lua_rawseti(L, -2, i + 1);
    }
    return 1;
}
static int l_mat4_mul(lua_State* L) {
    luaL_checktype(L, 1, LUA_TTABLE);
    luaL_checktype(L, 2, LUA_TTABLE);
    Mat4 a, b;
    for (int i = 0; i < 16; i++) {
        lua_rawgeti(L, 1, i + 1); a.m[i] = (float)lua_tonumber(L, -1); lua_pop(L, 1);
        lua_rawgeti(L, 2, i + 1); b.m[i] = (float)lua_tonumber(L, -1); lua_pop(L, 1);
    }
    Mat4 res = Mat4::multiply(a, b);
    lua_createtable(L, 16, 0);
    for (int i = 0; i < 16; i++) {
        lua_pushnumber(L, res.m[i]);
        lua_rawseti(L, -2, i + 1);
    }
    return 1;
}
static int l_mat4_rotate_x(lua_State* L) {
    Mat4 r = Mat4::rotateX((float)luaL_checknumber(L, 1));
    lua_createtable(L, 16, 0);
    for (int i = 0; i < 16; i++) {
        lua_pushnumber(L, r.m[i]);
        lua_rawseti(L, -2, i + 1);
    }
    return 1;
}
static int l_mat4_rotate_y(lua_State* L) {
    Mat4 r = Mat4::rotateY((float)luaL_checknumber(L, 1));
    lua_createtable(L, 16, 0);
    for (int i = 0; i < 16; i++) {
        lua_pushnumber(L, r.m[i]);
        lua_rawseti(L, -2, i + 1);
    }
    return 1;
}
static int l_mat4_rotate_z(lua_State* L) {
    Mat4 r = Mat4::rotateZ((float)luaL_checknumber(L, 1));
    lua_createtable(L, 16, 0);
    for (int i = 0; i < 16; i++) {
        lua_pushnumber(L, r.m[i]);
        lua_rawseti(L, -2, i + 1);
    }
    return 1;
}
static int l_clipboard_set(lua_State* L) {
    const char* text = luaL_checkstring(L, 1);
    Plugins::hostClipboardSet(text);
    return 0;
}
static int l_set_cursor_visible(lua_State* L) {
    ShowCursor(lua_toboolean(L, 1) ? TRUE : FALSE);
    return 0;
}
static int l_gl_color_mask(lua_State* L) {
    glColorMask(
        lua_toboolean(L, 1) ? GL_TRUE : GL_FALSE,
        lua_toboolean(L, 2) ? GL_TRUE : GL_FALSE,
        lua_toboolean(L, 3) ? GL_TRUE : GL_FALSE,
        lua_toboolean(L, 4) ? GL_TRUE : GL_FALSE
    );
    return 0;
}
static int l_set_timer(lua_State* L) {
    int ms = (int)luaL_checkinteger(L, 1);
    if (ms < 15) ms = 15;
    luaL_checktype(L, 2, LUA_TFUNCTION);
    lua_pushvalue(L, 2);
    int ref = luaL_ref(L, LUA_REGISTRYINDEX);
    int tid = ++g_timerN;
    g_timerRefs[tid] = ref;
    SetTimer(g_mainWnd, tid, ms, NULL);
    lua_pushinteger(L, tid);
    return 1;
}
static int l_kill_timer(lua_State* L) {
    int id = (int)luaL_checkinteger(L, 1);
    KillTimer(g_mainWnd, id);
    auto it = g_timerRefs.find(id);
    if (it != g_timerRefs.end()) {
        if (g_L) luaL_unref(g_L, LUA_REGISTRYINDEX, it->second);
        g_timerRefs.erase(it);
    }
    return 0;
}
static int l_on_key_down(lua_State* L) {
    luaL_checktype(L, 1, LUA_TFUNCTION);
    if (g_keyDownRef != LUA_NOREF) luaL_unref(L, LUA_REGISTRYINDEX, g_keyDownRef);
    lua_pushvalue(L, 1);
    g_keyDownRef = luaL_ref(L, LUA_REGISTRYINDEX);
    return 0;
}
static int l_get_time(lua_State* L) {
    lua_pushnumber(L, getHighResTime());
    return 1;
}
static int l_get_window_size(lua_State* L) {
    RECT cr;
    GetClientRect(g_mainWnd, &cr);
    if (g_fullscreenCanvas) {
        lua_pushinteger(L, cr.right);
        lua_pushinteger(L, cr.bottom);
    }
    else {
        lua_pushinteger(L, cr.right);
        lua_pushinteger(L, cr.bottom - TOOLBAR_H - STATUS_H);
    }
    return 2;
}
void fireCanvasClick(const LumeString& canvasId, int x, int y, int button) {
    auto it = g_canvasClickRefs.find(canvasId);
    if (it == g_canvasClickRefs.end() || !g_L) return;
    lua_rawgeti(g_L, LUA_REGISTRYINDEX, it->second);
    lua_pushinteger(g_L, x);
    lua_pushinteger(g_L, y);
    lua_pushinteger(g_L, button);
    if (lua_pcall(g_L, 3, 0, 0) != 0) {
        OutputDebugStringA(lua_tostring(g_L, -1));
        lua_pop(g_L, 1);
    }
}
static int l_on_canvas_click(lua_State* L) {
    const char* id = luaL_checkstring(L, 1);
    luaL_checktype(L, 2, LUA_TFUNCTION);
    LumeString sid = id;
    auto it = g_canvasClickRefs.find(sid);
    if (it != g_canvasClickRefs.end()) luaL_unref(L, LUA_REGISTRYINDEX, it->second);
    lua_pushvalue(L, 2);
    g_canvasClickRefs[sid] = luaL_ref(L, LUA_REGISTRYINDEX);
    return 0;
}
static int l_gl_blend_func(lua_State* L) {
    glBlendFunc((GLenum)luaL_checkinteger(L, 1), (GLenum)luaL_checkinteger(L, 2));
    return 0;
}
static int l_gl_bind_texture(lua_State* L) {
    GLuint texID = (GLuint)luaL_checkinteger(L, 1);
    int unit = (int)luaL_optinteger(L, 2, 0);
    if (glActiveTexture) glActiveTexture(0x84C0 + unit);
    glBindTexture(GL_TEXTURE_2D, texID);
    return 0;
}
static int l_gl_uniform_1i(lua_State* L) {
    int progId = (int)luaL_checkinteger(L, 1);
    const char* name = luaL_checkstring(L, 2);
    int val = (int)luaL_checkinteger(L, 3);
    auto it = ModernGL::g_programs.find(progId);
    if (it != ModernGL::g_programs.end()) {
        GLint loc = glGetUniformLocation(it->second, name);
        if (loc != -1) glUniform1i(loc, val);
    }
    return 0;
}
static int l_gl_text_coord2f(lua_State* L) {
    (void)L;
    return 0;
}
static int l_gl_load_texture(lua_State* L) {
    const char* path = luaL_checkstring(L, 1);
    LumeString fullUrl = resolveUrl(path, g_curUrl);
    if (fullUrl.find("http://") != 0 && fullUrl.find("https://") != 0 && !isLocalAccessAllowed()) {
        lua_pushnil(L);
        return 1;
    }
    wchar_t wpath[MAX_PATH];
    MultiByteToWideChar(CP_UTF8, 0, path, -1, wpath, MAX_PATH);
    Gdiplus::Bitmap bmp(wpath);
    if (bmp.GetLastStatus() != Gdiplus::Ok) {
        lua_pushnil(L);
        return 1;
    }
    int w = bmp.GetWidth();
    int h = bmp.GetHeight();
    LumeVector<unsigned char> pixels(w * h * 4);
    Gdiplus::Rect rect(0, 0, w, h);
    Gdiplus::BitmapData bmpData;
    bmp.LockBits(&rect, Gdiplus::ImageLockModeRead, PixelFormat32bppARGB, &bmpData);
    const unsigned char* src = (const unsigned char*)bmpData.Scan0;
    int stride = bmpData.Stride;
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            int i = y * stride + x * 4;
            int p = (y * w + x) * 4;
            pixels[p + 0] = src[i + 2];
            pixels[p + 1] = src[i + 1];
            pixels[p + 2] = src[i + 0];
            pixels[p + 3] = src[i + 3];
        }
    }
    bmp.UnlockBits(&bmpData);
    GLuint texID = 0;
    glGenTextures(1, &texID);
    glBindTexture(GL_TEXTURE_2D, texID);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
    ScriptGL::trackTexture(texID);

    lua_pushinteger(L, texID);
    return 1;
}
namespace FastJson {
    enum Type {TYPE_NULL = 0, TYPE_BOOL, TYPE_NUMBER, TYPE_STRING, TYPE_ARRAY, TYPE_OBJECT};
    struct Node {
        Type type;
        char* key;
        Node* next;
        union {
            char* str_val;
            double num_val;
            bool bool_val;
            Node* child;
        };
    };
    struct ArenaChunk {
        ArenaChunk* next;
        size_t used;
        size_t cap;
        char data[1];
    };
    struct Doc {
        ArenaChunk* head = nullptr;
        Node* root = nullptr;
    };
    static void* Alloc(Doc* doc, size_t size) {
        size = (size + 7) & ~7;
        if (!doc->head || doc->head->used + size > doc->head->cap) {
            size_t cap = size > 65536 ? size : 65536;
            ArenaChunk* chunk = (ArenaChunk*)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, sizeof(ArenaChunk) + cap);
            if (!chunk) return nullptr;
            chunk->cap = cap;
            chunk->next = doc->head;
            doc->head = chunk;
        }
        void* ptr = doc->head->data + doc->head->used;
        doc->head->used += size;
        return ptr;
    }
    static void Free(Doc* doc) {
        while (doc->head) {
            ArenaChunk* next = doc->head->next;
            HeapFree(GetProcessHeap(), 0, doc->head);
            doc->head = next;
        }
        doc->head = nullptr;
        doc->root = nullptr;
    }
    static inline void SkipWS(const char** p) {
        while (**p == ' ' || **p == '\t' || **p == '\n' || **p == '\r') (*p)++;
    }
    static bool FastStrToD(const char** str, double* out) {
        const char* p = *str;
        double sign = 1.0;
        if (*p == '-') {
            sign = -1.0;
            p++;
        }
        else if (*p == '+') {
            p++;
        }
        double val = 0.0;
        bool has_digits = false;
        while (*p >= '0' && *p <= '9') {
            val = val * 10.0 + (*p - '0');
            p++;
            has_digits = true;
        }
        if (*p == '.') {
            p++;
            double frac = 1.0;
            while (*p >= '0' && *p <= '9') {
                frac *= 0.1;
                val += (*p - '0') * frac;
                p++;
                has_digits = true;
            }
        }
        if (!has_digits) return false;
        if (*p == 'e' || *p == 'E') {
            p++;
            double exp_sign = 1.0;
            if (*p == '-') {
                exp_sign = -1.0;
                p++;
            }
            else if (*p == '+') {
                p++;
            }
            int exp = 0;
            while (*p >= '0' && *p <= '9') {
                exp = exp * 10 + (*p - '0');
                p++;
            }
            double mult = 1.0, base = 10.0;
            while (exp > 0) {
                if (exp & 1) mult *= base;
                base *= base;
                exp >>= 1;
            }
            if (exp_sign < 0) val /= mult;
            else val *= mult;
        }
        *str = p;
        *out = sign * val;
        return true;
    }
    static char* ParseStr(Doc* doc, const char** p) {
        if (**p != '"') return nullptr;
        (*p)++;
        const char* start = *p;
        size_t len = 0;
        const char* scan = start;
        while (*scan && *scan != '"') {
            if (*scan == '\\') {
                scan++;
                if (!*scan) return nullptr;
            }
            scan++;
            len++;
        }
        if (*scan != '"') return nullptr;
        char* str = (char*)Alloc(doc, len + 1);
        if (!str) return nullptr;
        char* dst = str;
        while (*p < scan) {
            if (**p == '\\') {
                (*p)++;
                switch (**p) {
                case '"':  *dst++ = '"'; break;
                case '\\': *dst++ = '\\'; break;
                case '/':  *dst++ = '/'; break;
                case 'b':  *dst++ = '\b'; break;
                case 'f':  *dst++ = '\f'; break;
                case 'n':  *dst++ = '\n'; break;
                case 'r':  *dst++ = '\r'; break;
                case 't':  *dst++ = '\t'; break;
                default:   *dst++ = **p; break;
                }
                (*p)++;
            }
            else {
                *dst++ = *(*p)++;
            }
        }
        *dst = '\0';
        (*p)++;
        return str;
    }
    static Node* ParseVal(Doc* doc, const char** p, int depth);
    static Node* ParseArr(Doc* doc, const char** p, int depth) {
        if (depth > 256) return nullptr;
        Node* node = (Node*)Alloc(doc, sizeof(Node));
        if (!node) return nullptr;
        node->type = TYPE_ARRAY;
        node->child = nullptr;
        node->next = nullptr;
        (*p)++;
        SkipWS(p);
        if (**p == ']') {
            (*p)++;
            return node;
        }
        Node* current = nullptr;
        while (**p) {
            Node* child = ParseVal(doc, p, depth + 1);
            if (!child) return nullptr;

            if (!node->child) node->child = child;
            else current->next = child;
            current = child;

            SkipWS(p);
            if (**p == ']') {
                (*p)++;
                return node;
            }
            if (**p != ',') return nullptr;
            (*p)++;
            SkipWS(p);
        }
        return nullptr;
    }
    static Node* ParseObj(Doc* doc, const char** p, int depth) {
        if (depth > 256) return nullptr;
        Node* node = (Node*)Alloc(doc, sizeof(Node));
        if (!node) return nullptr;
        node->type = TYPE_OBJECT;
        node->child = nullptr;
        node->next = nullptr;
        (*p)++;
        SkipWS(p);
        if (**p == '}') {
            (*p)++;
            return node;
        }
        Node* current = nullptr;
        while (**p) {
            SkipWS(p);
            if (**p != '"') return nullptr;
            char* key = ParseStr(doc, p);
            if (!key) return nullptr;
            SkipWS(p);
            if (**p != ':') return nullptr;
            (*p)++;
            SkipWS(p);
            Node* child = ParseVal(doc, p, depth + 1);
            if (!child) return nullptr;
            child->key = key;
            if (!node->child) node->child = child;
            else current->next = child;
            current = child;
            SkipWS(p);
            if (**p == '}') {
                (*p)++;
                return node;
            }
            if (**p != ',') return nullptr;
            (*p)++;
        }
        return nullptr;
    }
    static Node* ParseVal(Doc* doc, const char** p, int depth) {
        SkipWS(p);
        char c = **p;
        if (!c) return nullptr;
        if (c == '"') {
            Node* n = (Node*)Alloc(doc, sizeof(Node));
            if (!n) return nullptr;
            n->type = TYPE_STRING;
            n->str_val = ParseStr(doc, p);
            return n->str_val ? n : nullptr;
        }
        if (c == '{') return ParseObj(doc, p, depth);
        if (c == '[') return ParseArr(doc, p, depth);

        if ((c >= '0' && c <= '9') || c == '-' || c == '+') {
            double val;
            if (!FastStrToD(p, &val)) return nullptr;
            Node* n = (Node*)Alloc(doc, sizeof(Node));
            if (!n) return nullptr;
            n->type = TYPE_NUMBER;
            n->num_val = val;
            return n;
        }
        if (strncmp(*p, "true", 4) == 0) {
            Node* n = (Node*)Alloc(doc, sizeof(Node));
            if (!n) return nullptr;
            n->type = TYPE_BOOL;
            n->bool_val = true;
            (*p) += 4;
            return n;
        }
        if (strncmp(*p, "false", 5) == 0) {
            Node* n = (Node*)Alloc(doc, sizeof(Node));
            if (!n) return nullptr;
            n->type = TYPE_BOOL;
            n->bool_val = false;
            (*p) += 5;
            return n;
        }
        if (strncmp(*p, "null", 4) == 0) {
            Node* n = (Node*)Alloc(doc, sizeof(Node));
            if (!n) return nullptr;
            n->type = TYPE_NULL;
            (*p) += 4;
            return n;
        }
        return nullptr;
    }
    static bool Parse(const char* json, Doc* out) {
        if (!json) return false;
        const char* p = json;
        out->head = nullptr;
        out->root = ParseVal(out, &p, 0);
        if (!out->root) {
            Free(out);
            return false;
        }
        return true;
    }
    static Node* GetObj(Node* obj, const char* key) {
        if (!obj || obj->type != TYPE_OBJECT) return nullptr;
        for (Node* c = obj->child; c; c = c->next) {
            if (c->key && fast_streq(c->key, key)) return c;
        }
        return nullptr;
    }
}
static void PushJsonToLua(lua_State* L, FastJson::Node* node) {
    if (!node) {
        lua_pushnil(L);
        return;
    }
    switch (node->type) {
        case FastJson::TYPE_NULL: lua_pushnil(L); break;
        case FastJson::TYPE_BOOL: lua_pushboolean(L, node->bool_val); break;
        case FastJson::TYPE_NUMBER: lua_pushnumber(L, node->num_val); break;
        case FastJson::TYPE_STRING: lua_pushstring(L, node->str_val); break;
        case FastJson::TYPE_ARRAY: {
            lua_newtable(L); int idx = 1;
            for (FastJson::Node* c = node->child; c; c = c->next) {
                PushJsonToLua(L, c);
                lua_rawseti(L, -2, idx++);
            }
            break;
        }
        case FastJson::TYPE_OBJECT: {
            lua_newtable(L);
            for (FastJson::Node* c = node->child; c; c = c->next) {
                if (c->key) {
                    PushJsonToLua(L, c);
                    lua_setfield(L, -2, c->key);
                }
            }
            break;
        }
    }
}
static int l_json_parse(lua_State* L) {
    const char* json_str = luaL_checkstring(L, 1);
    FastJson::Doc doc;
    if (FastJson::Parse(json_str, &doc)) {
        PushJsonToLua(L, doc.root);
        FastJson::Free(&doc);
        return 1;
    }
    lua_pushnil(L);
    lua_pushstring(L, "Invalid JSON format or depth limit exceeded");
    return 2;
}
static LumeString fetch_resource(const LumeString& fullUrl) {
    if (fullUrl.find("http://") == 0 || fullUrl.find("https://") == 0) {
        auto r = Net::fetch(Net::URL::parse(fullUrl));
        return r.ok ? r.body : "";
    }
    LumeString path = fullUrl;
    if (path.find("file://") == 0) path = path.substr(7);
    return fastReadFile(path);
}
static void bb_read_vec3(FastJson::Node* obj, const char* name, float* out, float def) {
    out[0] = out[1] = out[2] = def;
    FastJson::Node* arr = FastJson::GetObj(obj, name);
    if (arr && arr->type == FastJson::TYPE_ARRAY && arr->child) {
        FastJson::Node* c = arr->child; out[0] = (float)c->num_val; c = c->next;
        if (c) {
            out[1] = (float)c->num_val;
            c = c->next;
            if (c) out[2] = (float)c->num_val;
        }
    }
}
static void bb_read_uv(FastJson::Node* obj, const char* dir, float* uv, float rw, float rh) {
    uv[0] = 0; uv[1] = 0; uv[2] = 1; uv[3] = 1;
    FastJson::Node* faces = FastJson::GetObj(obj, "faces");
    if (!faces) return;
    FastJson::Node* face = FastJson::GetObj(faces, dir);
    if (!face) return;
    FastJson::Node* uv_arr = FastJson::GetObj(face, "uv");
    if (uv_arr && uv_arr->type == FastJson::TYPE_ARRAY && uv_arr->child) {
        FastJson::Node* c = uv_arr->child;
        uv[0] = (float)c->num_val / rw;
        c = c->next;
        if (c) {
            uv[1] = (float)c->num_val / rh;
            c = c->next;
            if (c) {
                uv[2] = (float)c->num_val / rw; c = c->next;
                if (c) uv[3] = (float)c->num_val / rh;
            }
        }
    }
}
static void bb_append_quad(LumeVector<float>& meshVerts, float* p1, float* p2, float* p3, float* p4, float* uv) {
    float v[30] = {
        p1[0], p1[1], p1[2], uv[0], uv[3],
        p2[0], p2[1], p2[2], uv[2], uv[3],
        p3[0], p3[1], p3[2], uv[2], uv[1],
        p1[0], p1[1], p1[2], uv[0], uv[3],
        p3[0], p3[1], p3[2], uv[2], uv[1],
        p4[0], p4[1], p4[2], uv[0], uv[1]
    };
    for (int i = 0; i < 30; i++) meshVerts.push_back(v[i]);
}
static int l_gl_load_bbmodel(lua_State* L) {
    const char* path = luaL_checkstring(L, 1);
    LumeString fullUrl = resolveUrl(path, g_curUrl);
    if (fullUrl.find("http://") != 0 && fullUrl.find("https://") != 0 && !isLocalAccessAllowed()) {
        lua_pushnil(L);
        return 1;
    }
    LumeString fileData = fetch_resource(fullUrl);
    if (fileData.empty()) {
        lua_pushnil(L);
        return 1;
    }
    FastJson::Doc doc;
    if (!FastJson::Parse(fileData.c_str(), &doc)) {
        lua_pushnil(L);
        return 1;
    }
    FastJson::Node* resNode = FastJson::GetObj(doc.root, "resolution");
    float resW = 16.0f, resH = 16.0f;
    if (resNode) {
        FastJson::Node* rw = FastJson::GetObj(resNode, "width");
        if (rw && rw->type == FastJson::TYPE_NUMBER) resW = (float)rw->num_val;
        FastJson::Node* rh = FastJson::GetObj(resNode, "height");
        if (rh && rh->type == FastJson::TYPE_NUMBER) resH = (float)rh->num_val;
    }
    LumeVector<float> meshVerts;
    FastJson::Node* elements = FastJson::GetObj(doc.root, "elements");
    if (elements && elements->type == FastJson::TYPE_ARRAY) {
        for (FastJson::Node* el = elements->child; el; el = el->next) {
            if (el->type != FastJson::TYPE_OBJECT) continue;
            float from[3], to[3];
            bb_read_vec3(el, "from", from, 0.0f);
            bb_read_vec3(el, "to", to, 0.0f);
            for (int j = 0; j < 3; j++) {
                from[j] /= 16.0f;
                to[j] /= 16.0f;
            }
            float uv[4];
            bb_read_uv(el, "north", uv, resW, resH);
            float n1[3] = {to[0], from[1], from[2]}, n2[3] = {from[0], from[1], from[2]}, n3[3] = {from[0], to[1], from[2]}, n4[3] = {to[0], to[1], from[2]};
            bb_append_quad(meshVerts, n1, n2, n3, n4, uv);
            bb_read_uv(el, "south", uv, resW, resH);
            float s1[3] = {from[0], from[1], to[2]}, s2[3] = {to[0], from[1], to[2]}, s3[3] = {to[0], to[1], to[2]}, s4[3] = {from[0], to[1], to[2]};
            bb_append_quad(meshVerts, s1, s2, s3, s4, uv);
            bb_read_uv(el, "up", uv, resW, resH);
            float u1[3] = {from[0], to[1], to[2]}, u2[3] = {to[0], to[1], to[2]}, u3[3] = {to[0], to[1], from[2]}, u4[3] = {from[0], to[1], from[2]};
            bb_append_quad(meshVerts, u1, u2, u3, u4, uv);
            bb_read_uv(el, "down", uv, resW, resH);
            float d1[3] = {from[0], from[1], from[2]}, d2[3] = {to[0], from[1], from[2]}, d3[3] = {to[0], from[1], to[2]}, d4[3] = {from[0], from[1], to[2]};
            bb_append_quad(meshVerts, d1, d2, d3, d4, uv);
            bb_read_uv(el, "east", uv, resW, resH);
            float e1[3] = {to[0], from[1], to[2]}, e2[3] = {to[0], from[1], from[2]}, e3[3] = {to[0], to[1], from[2]}, e4[3] = {to[0], to[1], to[2]};
            bb_append_quad(meshVerts, e1, e2, e3, e4, uv);
            bb_read_uv(el, "west", uv, resW, resH);
            float w1[3] = {from[0], from[1], from[2]}, w2[3] = {from[0], from[1], to[2]}, w3[3] = {from[0], to[1], to[2]}, w4[3] = {from[0], to[1], from[2]};
            bb_append_quad(meshVerts, w1, w2, w3, w4, uv);
        }
    }
    FastJson::Free(&doc);
    ModernGL::Mesh mesh = {};
    mesh.vertexCount = (int)(meshVerts.size() / 5);
    glGenVertexArrays(1, &mesh.vao);
    glGenBuffers(1, &mesh.vbo);
    glBindVertexArray(mesh.vao);
    glBindBuffer(GL_ARRAY_BUFFER, mesh.vbo);
    glBufferData(GL_ARRAY_BUFFER, meshVerts.size() * sizeof(float), meshVerts.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glBindVertexArray(0);
    int id = ModernGL::g_nextMeshId++;
    ModernGL::g_meshes[id] = mesh;
    lua_pushinteger(L, id);
    return 1;
}
static float obj_fast_atof(const char** ptr) {
    const char* p = *ptr;
    while (*p == ' ') p++;
    bool neg = (*p == '-');
    if (neg || *p == '+') p++;
    float res = 0.0f;
    while (*p >= '0' && *p <= '9') {
        res = res * 10.0f + (*p - '0');
        p++;
    }
    if (*p == '.') {
        p++;
        float frac = 1.0f;
        while (*p >= '0' && *p <= '9') {
            frac *= 0.1f;
            res += (*p - '0') * frac;
            p++;
        }
    }
    *ptr = p;
    return neg ? -res : res;
}
static inline void obj_push_vertex(LumeVector<float>& out, const LumeVector<float>& raw, int idx) {
    out.push_back(raw[idx * 3 + 0]);
    out.push_back(raw[idx * 3 + 1]);
    out.push_back(raw[idx * 3 + 2]);
}
static int l_gl_load_obj(lua_State* L) {
    const char* path = luaL_checkstring(L, 1);
    LumeString fullUrl = resolveUrl(path, g_curUrl);
    if (fullUrl.find("http://") != 0 && fullUrl.find("https://") != 0 && !isLocalAccessAllowed()) {
        lua_pushnil(L);
        return 1;
    }
    LumeString fileData = fastReadFile(fullUrl.c_str());
    if (fileData.empty()) {
        lua_pushnil(L);
        return 1;
    }
    LumeVector<float> raw_verts;
    LumeVector<float> final_triangles;
    size_t pos = 0;
    while (pos < fileData.length()) {
        size_t next = fileData.find('\n', pos);
        LumeString line = (next == LumeString::npos) ? fileData.substr(pos) : fileData.substr(pos, next - pos);
        pos = (next == LumeString::npos) ? fileData.length() : next + 1;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.length() >= 2 && line[0] == 'v' && line[1] == ' ') {
            const char* p = line.c_str() + 2;
            float x = obj_fast_atof(&p);
            float y = obj_fast_atof(&p);
            float z = obj_fast_atof(&p);
            raw_verts.push_back(x);
            raw_verts.push_back(y);
            raw_verts.push_back(z);
        }
        else if (line.length() >= 2 && line[0] == 'f' && line[1] == ' ') {
            LumeVector<int> face_verts;
            const char* p = line.c_str() + 2;
            int total_verts = (int)(raw_verts.size() / 3);
            while (*p) {
                while (*p == ' ') p++;
                if (!*p) break;
                int v = StrToIntA(p);
                if (v != 0) {
                    int idx = (v > 0) ? (v - 1) : (total_verts + v);
                    if (idx >= 0 && idx < total_verts) face_verts.push_back(idx);
                }
                while (*p && *p != ' ' && *p != '/') p++;
                while (*p && *p != ' ') p++;
            }
            if (face_verts.size() >= 3) {
                obj_push_vertex(final_triangles, raw_verts, face_verts[0]);
                obj_push_vertex(final_triangles, raw_verts, face_verts[1]);
                obj_push_vertex(final_triangles, raw_verts, face_verts[2]);
                if (face_verts.size() >= 4) {
                    obj_push_vertex(final_triangles, raw_verts, face_verts[0]);
                    obj_push_vertex(final_triangles, raw_verts, face_verts[2]);
                    obj_push_vertex(final_triangles, raw_verts, face_verts[3]);
                }
            }
        }
    }
    ModernGL::Mesh mesh = {};
    mesh.vertexCount = (int)(final_triangles.size() / 3);
    glGenVertexArrays(1, &mesh.vao);
    glGenBuffers(1, &mesh.vbo);
    glBindVertexArray(mesh.vao);
    glBindBuffer(GL_ARRAY_BUFFER, mesh.vbo);
    glBufferData(GL_ARRAY_BUFFER, final_triangles.size() * sizeof(float), final_triangles.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glBindVertexArray(0);
    int id = ModernGL::g_nextMeshId++;
    ModernGL::g_meshes[id] = mesh;
    lua_pushinteger(L, id);
    return 1;
}
static int l_load_ttf(lua_State* L) {
    const char* urlStr = luaL_checkstring(L, 1);
    LumeString fullUrl = resolveUrl(urlStr, g_curUrl);
    LumeString fontBytes = fetch_resource(fullUrl);
    if (fontBytes.empty()) {
        lua_pushboolean(L, 0);
        return 1;
    }
    DWORD numFonts = 0;
    HANDLE hFont = AddFontMemResourceEx((void*)fontBytes.data(), (DWORD)fontBytes.size(), 0, &numFonts);
    if (hFont) {
        FontCache::g_memFonts.push_back(hFont);
        lua_pushboolean(L, 1);
    }
    else lua_pushboolean(L, 0);
    return 1;
}
static int l_gl_delete_texture(lua_State* L) {
    GLuint texID = (GLuint)luaL_checkinteger(L, 1);
    ScriptGL::untrackTexture(texID);
    glDeleteTextures(1, &texID);
    return 0;
}
static int l_gl_tex_parameteri(lua_State* L) {
    glTexParameteri((GLenum)luaL_checkinteger(L, 1), (GLenum)luaL_checkinteger(L, 2), (GLint)luaL_checkinteger(L, 3));
    return 0;
}
static int l_gl_create_buffer(lua_State* L) {
    return l_gl_create_mesh(L);
}
static int l_gl_draw_buffer(lua_State* L) {
    return l_gl_draw_mesh(L);
}
static int l_gl_load_texture_mipmapped(lua_State* L) {
    const char* path = luaL_checkstring(L, 1);
    wchar_t wpath[MAX_PATH];
    MultiByteToWideChar(CP_UTF8, 0, path, -1, wpath, MAX_PATH);
    Gdiplus::Bitmap bmp(wpath);
    if (bmp.GetLastStatus() != Gdiplus::Ok) {
        lua_pushnil(L);
        return 1;
    }
    int w = bmp.GetWidth();
    int h = bmp.GetHeight();
    LumeVector<unsigned char> pixels(w * h * 4);
    Gdiplus::Rect rect(0, 0, w, h);
    Gdiplus::BitmapData bmpData;
    bmp.LockBits(&rect, Gdiplus::ImageLockModeRead, PixelFormat32bppARGB, &bmpData);
    const unsigned char* src = (const unsigned char*)bmpData.Scan0;
    int stride = bmpData.Stride;
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            int i = y * stride + x * 4;
            int p = (y * w + x) * 4;
            pixels[p + 0] = src[i + 2];
            pixels[p + 1] = src[i + 1];
            pixels[p + 2] = src[i + 0];
            pixels[p + 3] = src[i + 3];
        }
    }
    bmp.UnlockBits(&bmpData);
    GLuint texID = 0;
    glGenTextures(1, &texID);
    glBindTexture(GL_TEXTURE_2D, texID);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
    if (glGenerateMipmap) {
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    ScriptGL::trackTexture(texID);
    lua_pushinteger(L, texID);
    return 1;
}
static int l_gl_update_texture_sub(lua_State* L) {
    GLuint texID = (GLuint)luaL_optinteger(L, 1, 0);
    int w = (int)luaL_checkinteger(L, 2);
    int h = (int)luaL_checkinteger(L, 3);
    luaL_checktype(L, 4, LUA_TTABLE);
    LumeVector<unsigned char> pixels(w * h * 4, 0);
    int total = w * h * 4;
    int len = (int)luaL_len(L, 4);
    if (len > total) len = total;
    for (int i = 1; i <= len; i++) {
        lua_rawgeti(L, 4, i);
        pixels[i - 1] = (unsigned char)lua_tointeger(L, -1);
        lua_pop(L, 1);
    }
    if (texID == 0) {
        glGenTextures(1, &texID);
        glBindTexture(GL_TEXTURE_2D, texID);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, 0x812F);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, 0x812F);
    }
    else {
        glBindTexture(GL_TEXTURE_2D, texID);
    }
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
    lua_pushinteger(L, texID);
    return 1;
}
static int l_gl_print(lua_State* L) {
    const char* text = luaL_checkstring(L, 1);
    float x = (float)luaL_checknumber(L, 2);
    float y = (float)luaL_checknumber(L, 3);
    int sz = (int)luaL_optinteger(L, 5, 16);
    const char* fontName = luaL_optstring(L, 6, "Segoe UI");
    float r = (float)luaL_optnumber(L, 7, 1.0f);
    float g = (float)luaL_optnumber(L, 8, 1.0f);
    float b = (float)luaL_optnumber(L, 9, 1.0f);
    float a = (float)luaL_optnumber(L, 10, 1.0f);
    CoreText::render(text, x, y, sz, fontName, r, g, b, a);
    return 0;
}
static int l_gl_clear_color(lua_State* L) {
    float r = (float)luaL_checknumber(L, 1);
    float g = (float)luaL_checknumber(L, 2);
    float b = (float)luaL_checknumber(L, 3);
    float a = (float)luaL_optnumber(L, 4, 1.0f);
    glClearColor(r, g, b, a);
    return 0;
}
static int l_gl_clear_depth(lua_State* L) {
    double depth = (double)luaL_checknumber(L, 1);
    glClearDepth(depth);
    return 0;
}
static int l_gl_read_pixels(lua_State* L) {
    int x = (int)luaL_checkinteger(L, 1);
    int y = (int)luaL_checkinteger(L, 2);
    int w = (int)luaL_checkinteger(L, 3);
    int h = (int)luaL_checkinteger(L, 4);
    if (w <= 0 || h <= 0) return 0;
    LumeVector<unsigned char> px(w * h * 4);
    glReadPixels(x, y, w, h, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
    lua_createtable(L, w * h * 4, 0);
    for (int i = 0; i < w * h * 4; ++i) {
        lua_pushinteger(L, px[i]);
        lua_rawseti(L, -2, i + 1);
    }
    return 1;
}
static int l_gl_set_texture_filter(lua_State* L) {
    GLuint tex = (GLuint)luaL_checkinteger(L, 1);
    GLenum minF = (GLenum)luaL_checkinteger(L, 2);
    GLenum magF = (GLenum)luaL_optinteger(L, 3, minF);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, minF);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, magF);
    return 0;
}
static int l_gl_set_texture_wrap(lua_State* L) {
    GLuint tex = (GLuint)luaL_checkinteger(L, 1);
    GLenum wrapS = (GLenum)luaL_checkinteger(L, 2);
    GLenum wrapT = (GLenum)luaL_optinteger(L, 3, wrapS);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrapS);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrapT);
    return 0;
}
static int l_gl_bind_default_fbo(lua_State* L) {
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    return 0;
}
static int l_vec3_normalize(lua_State* L) {
    Vec3 v = {(float)luaL_checknumber(L, 1), (float)luaL_checknumber(L, 2), (float)luaL_checknumber(L, 3)};
    v = Vec3::normalize(v);
    lua_pushnumber(L, v.x);
    lua_pushnumber(L, v.y);
    lua_pushnumber(L, v.z);
    return 3;
}
static int l_vec3_cross(lua_State* L) {
    Vec3 a = {(float)luaL_checknumber(L, 1), (float)luaL_checknumber(L, 2), (float)luaL_checknumber(L, 3)};
    Vec3 b = {(float)luaL_checknumber(L, 4), (float)luaL_checknumber(L, 5), (float)luaL_checknumber(L, 6)};
    Vec3 c = Vec3::cross(a, b);
    lua_pushnumber(L, c.x);
    lua_pushnumber(L, c.y);
    lua_pushnumber(L, c.z);
    return 3;
}
static int l_vec3_dot(lua_State* L) {
    Vec3 a = {(float)luaL_checknumber(L, 1), (float)luaL_checknumber(L, 2), (float)luaL_checknumber(L, 3)};
    Vec3 b = {(float)luaL_checknumber(L, 4), (float)luaL_checknumber(L, 5), (float)luaL_checknumber(L, 6)};
    lua_pushnumber(L, Vec3::dot(a, b));
    return 1;
}
static int l_quat_from_euler(lua_State* L) {
    float p = (float)luaL_checknumber(L, 1);
    float y = (float)luaL_checknumber(L, 2);
    float r = (float)luaL_checknumber(L, 3);
    Quat q = Quat::fromEuler(p, y, r);
    lua_pushnumber(L, q.x);
    lua_pushnumber(L, q.y);
    lua_pushnumber(L, q.z);
    lua_pushnumber(L, q.w);
    return 4;
}
static int l_quat_to_mat4(lua_State* L) {
    Quat q = {
        (float)luaL_checknumber(L, 1),
        (float)luaL_checknumber(L, 2),
        (float)luaL_checknumber(L, 3),
        (float)luaL_checknumber(L, 4)
    };
    Mat4 m = q.toMat4();
    lua_createtable(L, 16, 0);
    for (int i = 0; i < 16; i++) {
        lua_pushnumber(L, m.m[i]);
        lua_rawseti(L, -2, i + 1);
    }
    return 1;
}
static int l_download_async(lua_State* L) {
    LumeString url = luaL_checkstring(L, 1);
    LumeString fname = luaL_checkstring(L, 2);
    AsyncNet::startDownload(url, fname);
    return 0;
}
static int l_download_status(lua_State* L) {
    LumeString url = luaL_checkstring(L, 1);
    LumeLockGuard<LumeMutex> lock(AsyncNet::g_dlMutex);
    auto it = AsyncNet::g_downloads.find(url);
    if (it != AsyncNet::g_downloads.end()) {
        lua_pushinteger(L, it->second.status);
        lua_pushstring(L, it->second.localPath.c_str());
        lua_pushinteger(L, (lua_Integer)it->second.downloadedBytes);
        lua_pushinteger(L, (lua_Integer)it->second.totalBytes);
        return 4;
    }
    lua_pushinteger(L, -404);
    return 1;
}
static int l_load_lua(lua_State* L) {
    const char* url = luaL_checkstring(L, 1);
    LumeString fullUrl = resolveUrl(url, g_curUrl);
    if (fullUrl.find("http://") != 0 && fullUrl.find("https://") != 0 && !isLocalAccessAllowed()) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "SECURITY_ERROR");
        return 2;
    }
    LumeString luaCode = fetch_resource(fullUrl);
    if (luaCode.empty()) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "File not found or network error");
        return 2;
    }
    if (luaL_dostring(L, luaCode.c_str()) != 0) {
        const char* errMsg = lua_tostring(L, -1);
        lua_pushboolean(L, 0);
        lua_pushstring(L, errMsg);
        return 2;
    }
    lua_pushboolean(L, 1);
    return 1;
}
static int l_wasm_load(lua_State* L) {
    const char* url = luaL_checkstring(L, 1);
    LumeString fullUrl = resolveUrl(url, g_curUrl);
    if (fullUrl.find("http://") != 0 && fullUrl.find("https://") != 0 && !isLocalAccessAllowed()) {
        lua_pushnil(L);
        lua_pushstring(L, "SECURITY_ERROR");
        return 2;
    }
    LumeString wasmBytes = fetch_resource(fullUrl);
    if (wasmBytes.empty()) {
        lua_pushnil(L);
        lua_pushstring(L, "File not found");
        return 2;
    }

    int id = WasmEngine::load(wasmBytes);
    if (id < 0) {
        lua_pushnil(L);
        lua_pushstring(L, "Invalid WASM format");
        return 2;
    }
    lua_pushinteger(L, id); return 1;
}
static int l_wasm_load_raw(lua_State* L) {
    size_t len;
    const char* data = luaL_checklstring(L, 1, &len);
    LumeString bytes(data, len);
    int id = WasmEngine::load(bytes);
    if (id < 0) {
        lua_pushnil(L);
        lua_pushstring(L, "Failed to parse RAW WASM module");
        return 2;
    }
    lua_pushinteger(L, id); return 1;
}
static int l_wasm_call(lua_State* L) {
    int id = (int)luaL_checkinteger(L, 1);
    const char* funcName = luaL_checkstring(L, 2);
    auto it = WasmEngine::instances.find(id);
    if (it == WasmEngine::instances.end()) return 0;
    IM3Function func;
    M3Result res = m3_FindFunction(&func, it->second.runtime, funcName);
    if (res) {
        lua_pushstring(L, res);
        lua_error(L);
        return 0;
    }
    int numArgs = m3_GetArgCount(func);
    LumeVector<uint64_t> argValues(numArgs, 0);
    LumeVector<const void*> argPtrs(numArgs, nullptr);
    for (int i = 0; i < numArgs; ++i) {
        int luaArgIdx = 3 + i;
        switch (m3_GetArgType(func, i)) {
        case c_m3Type_i32: {
            int32_t v = (int32_t)luaL_optinteger(L, luaArgIdx, 0);
            CopyMemory(&argValues[i], &v, 4);
            break;
        }
        case c_m3Type_i64: {
            int64_t v = (int64_t)luaL_optinteger(L, luaArgIdx, 0);
            CopyMemory(&argValues[i], &v, 8);
            break;
        }
        case c_m3Type_f32: {
            float v = (float)luaL_optnumber(L, luaArgIdx, 0.0);
            CopyMemory(&argValues[i], &v, 4);
            break;
        }
        case c_m3Type_f64: {
            double v = (double)luaL_optnumber(L, luaArgIdx, 0.0);
            CopyMemory(&argValues[i], &v, 8);
            break;
        }
        default:
            break;
        }
        argPtrs[i] = &argValues[i];
    }
    res = m3_Call(func, numArgs, argPtrs.data());
    if (res) {
        lua_pushstring(L, res);
        lua_error(L);
        return 0;
    }
    int numRets = m3_GetRetCount(func);
    if (numRets == 0) return 0;
    LumeVector<uint64_t> retValues(numRets, 0);
    LumeVector<const void*> retPtrs(numRets, nullptr);
    for (int i = 0; i < numRets; ++i) retPtrs[i] = &retValues[i];
    res = m3_GetResults(func, numRets, retPtrs.data());
    if (res) return 0;
    int pushed = 0;
    for (int i = 0; i < numRets; ++i) {
        switch (m3_GetRetType(func, i)) {
        case c_m3Type_i32:
            lua_pushinteger(L, *(int32_t*)&retValues[i]);
            pushed++;
            break;
        case c_m3Type_i64:
            lua_pushinteger(L, *(int64_t*)&retValues[i]);
            pushed++;
            break;
        case c_m3Type_f32:
            lua_pushnumber(L, *(float*)&retValues[i]);
            pushed++;
            break;
        case c_m3Type_f64:
            lua_pushnumber(L, *(double*)&retValues[i]); pushed++; break;
        default:
            break;
        }
    }
    return pushed;
}
static int l_remove_node(lua_State* L) {
    const char* id = luaL_checkstring(L, 1);
    if (!id || !*id) return 0;
    if (Plugins::g_activeCustomEngine && Plugins::g_activeCustomPageContext && Plugins::g_activeCustomEngine->remove_node) {
        if (Plugins::g_activeCustomEngine->remove_node(Plugins::g_activeCustomPageContext, id)) {
            invalidateContent();
            lua_pushboolean(L, 1);
            return 1;
        }
    }
    if (Plugins::g_activeProtocol && Plugins::g_activeCustomPageContext && Plugins::g_activeProtocol->remove_node) {
        if (Plugins::g_activeProtocol->remove_node(Plugins::g_activeCustomPageContext, id)) {
            invalidateContent();
            lua_pushboolean(L, 1);
            return 1;
        }
    }
    if (g_doc.root) {
        HTP::g_domIdMap.erase(id);
        Bindings::g_texts.erase(id);
        if (removeNodeRecursive(g_doc.root, id)) {
            invalidateDOM();
            lua_pushboolean(L, 1);
            return 1;
        }
    }
    lua_pushboolean(L, 0);
    return 1;
}

static int s_autoIdGen = 1000;
void walkAndCall(lua_State* L, int callbackIdx, LumeSharedPtr<HTP::Elem> node) {
    if (!node) return;
    const char* curId = node->props.get("id");
    LumeString idStr;
    if (!curId || !*curId) {
        idStr = "_auto_elem_" + lume_to_string(s_autoIdGen++);
        node->props.d.push_back({ "id", idStr });
        HTP::g_domIdMap[idStr] = node;
        curId = idStr.c_str();
    }
    lua_pushvalue(L, callbackIdx);
    lua_newtable(L);
    lua_pushstring(L, curId);
    lua_setfield(L, -2, "id");
    lua_pushstring(L, node->tag.c_str());
    lua_setfield(L, -2, "tag");
    lua_newtable(L);
    for (const auto& p : node->props.d) {
        lua_pushstring(L, p.second.c_str());
        lua_setfield(L, -2, p.first.c_str());
    }
    lua_setfield(L, -2, "props");
    if (lua_pcall(L, 1, 0, 0) != 0) {
        consoleLog(LumeString("[WalkDOM Error] ") + lua_tostring(L, -1));
        lua_pop(L, 1);
        return;
    }
    auto childrenCopy = node->children;
    for (auto& child : childrenCopy) {
        walkAndCall(L, callbackIdx, child);
    }
}
static int l_walk_dom(lua_State* L) {
    luaL_checktype(L, 1, LUA_TFUNCTION);
    if (Plugins::g_activeCustomEngine && Plugins::g_activeCustomPageContext && Plugins::g_activeCustomEngine->get_root_node) {
        HTP_NodeHandle foreignRoot = Plugins::g_activeCustomEngine->get_root_node(Plugins::g_activeCustomPageContext);
        if (foreignRoot) {
            walkAndCall(L, 1, LumeSharedPtr<HTP::Elem>((HTP::Elem*)foreignRoot));
            return 0;
        }
    }
    if (Plugins::g_activeProtocol && Plugins::g_activeCustomPageContext && Plugins::g_activeProtocol->get_root_node) {
        HTP_NodeHandle foreignRoot = Plugins::g_activeProtocol->get_root_node(Plugins::g_activeCustomPageContext);
        if (foreignRoot) {
            walkAndCall(L, 1, LumeSharedPtr<HTP::Elem>((HTP::Elem*)foreignRoot));
            return 0;
        }
    }
    if (g_doc.root) {
        walkAndCall(L, 1, g_doc.root);
    }
    return 0;
}
void registerGLConstants(lua_State* L) {
    struct {const char* n; int v;} cs[] = {
        {"GL_GEOMETRY_SHADER", 0x8DD9},
        {"GL_TESS_CONTROL_SHADER", 0x8E88},
        {"GL_TESS_EVALUATION_SHADER", 0x8E87},
        {"GL_UNIFORM_BUFFER", 0x8A11},
        {"GL_PATCHES", 0x000E},
        {"GL_PATCH_VERTICES", 0x8E72},
        {"GL_POINTS",GL_POINTS},{"GL_LINES",GL_LINES},{"GL_LINE_STRIP",GL_LINE_STRIP},{"GL_LINE_LOOP",GL_LINE_LOOP},
        {"GL_TRIANGLES",GL_TRIANGLES},{"GL_TRIANGLE_STRIP",GL_TRIANGLE_STRIP},{"GL_TRIANGLE_FAN",GL_TRIANGLE_FAN},
        {"GL_QUADS",GL_QUADS},{"GL_POLYGON",GL_POLYGON},{"GL_MODELVIEW",GL_MODELVIEW},{"GL_PROJECTION",GL_PROJECTION},
        {"GL_DEPTH_TEST",GL_DEPTH_TEST},{"GL_BLEND",GL_BLEND},{"GL_LINE_SMOOTH",GL_LINE_SMOOTH},
        {"GL_LIGHTING",0x0B50},{"GL_LIGHT0",0x4000},{"GL_COLOR_MATERIAL",0x0B57},{"GL_CULL_FACE",0x0B44},
        {"VK_LEFT",VK_LEFT},{"VK_RIGHT",VK_RIGHT},{"VK_UP",VK_UP},{"VK_DOWN",VK_DOWN},
        {"VK_W",0x57},{"VK_A",0x41},{"VK_S",0x53},{"VK_D",0x44},
        {"VK_SPACE",VK_SPACE},{"VK_SHIFT",VK_SHIFT},{"VK_CONTROL",VK_CONTROL},
        {"VK_ESCAPE",VK_ESCAPE},{"VK_RETURN",VK_RETURN},
        {"VK_Q",0x51},{"VK_E",0x45},{"VK_R",0x52},{"VK_F",0x46},
        {"VK_LBUTTON",VK_LBUTTON},{"VK_RBUTTON",VK_RBUTTON},{"VK_F11",VK_F11},{"VK_P",0x50},
        {"GL_SRC_ALPHA", 0x0302},
        {"GL_ONE_MINUS_SRC_ALPHA", 0x0303},
        {"GL_ONE", 1},
        {"GL_ZERO", 0},
        {"GL_REPEAT", 0x2901},
        {"GL_CLAMP_TO_EDGE", 0x812F},
        {"GL_MIRRORED_REPEAT", 0x8370},
        {"GL_BACK", 0x0405},
        {"GL_FRONT", 0x0404},
        {"GL_FRONT_AND_BACK", 0x0408},
        {"GL_CCW", 0x0901},
        {"GL_CW", 0x0900},
        {"GL_LESS", 0x0201},
        {"GL_LEQUAL", 0x0203},
        {"GL_ALWAYS", 0x0207},
        {"GL_LINE", 0x1B01},
        {"GL_FILL", 0x1B02},
        {"GL_SCISSOR_TEST", 0x0C11},
        {"GL_TEXTURE_CUBE_MAP", 0x8513},
        {"GL_TEXTURE_3D", 0x806F},
        {"GL_SHADER_STORAGE_BARRIER_BIT", 0x2000},
        {"GL_ALL_BARRIER_BITS", (int)0xFFFFFFFF},
        {"GL_TEXTURE_2D", 0x0DE1},
        {"GL_COLOR_BUFFER_BIT", 0x00004000},
        {"GL_DEPTH_BUFFER_BIT", 0x00000100},
        {"GL_STENCIL_BUFFER_BIT", 0x00000400},
        {"GL_TEXTURE0", 0x84C0},
        {"GL_TEXTURE1", 0x84C1},
        {"GL_TEXTURE2", 0x84C2},
        {"GL_TEXTURE3", 0x84C3},
        {"GL_TEXTURE_MIN_FILTER", 0x2801},
        {"GL_TEXTURE_MAG_FILTER", 0x2800},
        {"GL_NEAREST", 0x2600},
        {"GL_LINEAR", 0x2601},
        {"GL_POSITION", 0x1203},
        {"GL_AMBIENT", 0x1200},
        {"GL_DIFFUSE", 0x1201},
        {"GL_SPECULAR", 0x1202},
        {"GL_SHININESS", 0x1601},
        {"GL_FRONT", 0x0404},
        {"GL_BACK", 0x0405},
        {"GL_FRONT_AND_BACK", 0x0408},
        {"GL_LIGHT1", 0x4001},
        {"GL_LIGHT2", 0x4002},
        {"GL_FOG", 0x0B60},
        {"GL_FOG_COLOR", 0x0B66},
        {"GL_FOG_DENSITY", 0x0B62},
        {"GL_FOG_START", 0x0B63},
        {"GL_FOG_END", 0x0B64},
        {"GL_FOG_MODE", 0x0B65},
        {"GL_EXP", 0x0800},
        {"GL_EXP2", 0x0801},
        {"GL_S", 0x2000},
        {"GL_T", 0x2001},
        {"GL_R", 0x2002},
        {"GL_Q", 0x2003},
        {"GL_TEXTURE_GEN_MODE", 0x2500},
        {"GL_OBJECT_LINEAR", 0x2401},
        {"GL_SPHERE_MAP", 0x2402},
        {"GL_RENDER", 0x1C00},
        {"GL_SELECT", 0x1C01},
        {"GL_FEEDBACK", 0x1C02},
        {nullptr,0}
    };
    for (int i = 0; cs[i].n; i++) {
        lua_pushinteger(L, cs[i].v);
        lua_setglobal(L, cs[i].n);
    }
}
static int lume_lua_panic_handler(lua_State* L) {
    const char* msg = lua_tostring(L, -1);
    consoleLog(LumeString("[FATAL LUA PANIC] ") + (msg ? msg : "Unknown fatal error"));
    if (g_tabs.size() > 1) {
        PostMessage(g_mainWnd, WM_APP + 100, (WPARAM)g_tabIdx, 0);
    }
    else {
        LumeString* homeUrl = new LumeString("about:home");
        PostMessage(g_mainWnd, WM_NAVIGATE_DEFERRED, (WPARAM)homeUrl, 0);
    }
    RaiseException(LUA_PANIC_CODE, 0, 0, nullptr);
    return 0;
}
void init() {
    if (g_L) lua_close(g_L);
    g_L = luaL_newstate();
    lua_atpanic(g_L, lume_lua_panic_handler);
    luaL_requiref(g_L, "_G", luaopen_base, 1); lua_pop(g_L, 1);
    luaL_requiref(g_L, "table", luaopen_table, 1); lua_pop(g_L, 1);
    luaL_requiref(g_L, "string", luaopen_string, 1); lua_pop(g_L, 1);
    luaL_requiref(g_L, "math", luaopen_math, 1); lua_pop(g_L, 1);
    luaL_requiref(g_L, "os", luaopen_os, 1);
    lua_pushnil(g_L); lua_setfield(g_L, -2, "execute");
    lua_pushnil(g_L); lua_setfield(g_L, -2, "remove");
    lua_pushnil(g_L); lua_setfield(g_L, -2, "rename");
    lua_pushnil(g_L); lua_setfield(g_L, -2, "exit");
    lua_pushnil(g_L); lua_setfield(g_L, -2, "getenv");
    lua_pop(g_L, 1);
    lua_register(g_L, "set_prop", l_set_prop);
    lua_register(g_L, "get_node_prop", l_get_node_prop);
    lua_register(g_L, "set_inner_htp", l_set_inner_htp);
    lua_register(g_L, "set_text", l_set_text);
    lua_register(g_L, "get_text", l_get_text);
    lua_register(g_L, "get_slider", l_get_slider);
    lua_register(g_L, "set_slider", l_set_slider);
    lua_register(g_L, "get_toggle", l_get_toggle);
    lua_register(g_L, "set_toggle", l_set_toggle);
    lua_register(g_L, "set_offset_y", l_set_offset_y);
    lua_register(g_L, "get_offset_y", l_get_offset_y);
    lua_register(g_L, "set_shimmer", l_set_shimmer);
    lua_register(g_L, "get_input", l_get_input);
    lua_register(g_L, "set_input", l_set_input);
    lua_register(g_L, "on_click", l_on_click);
    lua_register(g_L, "on_right_click", l_on_right_click);
    lua_register(g_L, "on_key_down", l_on_key_down);
    lua_register(g_L, "on_canvas_click", l_on_canvas_click);
    lua_register(g_L, "is_key_pressed", l_is_key_pressed);
    lua_register(g_L, "is_key_released", l_is_key_released);
    lua_register(g_L, "key_down", l_key_down);
    lua_register(g_L, "get_mouse_pos", l_get_mouse);
    lua_register(g_L, "get_canvas_mouse", l_get_canvas_mouse);
    lua_register(g_L, "get_mouse_delta", l_get_mouse_delta);
    lua_register(g_L, "get_mouse_wheel", l_get_mouse_wheel);
    lua_register(g_L, "capture_mouse", l_capture_mouse);
    lua_register(g_L, "release_mouse", l_release_mouse);
    lua_register(g_L, "is_mouse_captured", l_is_mouse_captured);
    lua_register(g_L, "fullscreen_canvas", l_fullscreen_canvas);
    lua_register(g_L, "is_fullscreen", l_is_fullscreen);
    lua_register(g_L, "window_active", l_window_active);
    lua_register(g_L, "navigate", l_navigate);
    lua_register(g_L, "alert", l_alert);
    lua_register(g_L, "refresh", l_refresh);
    lua_register(g_L, "set_timer", l_set_timer);
    lua_register(g_L, "kill_timer", l_kill_timer);
    lua_register(g_L, "get_time", l_get_time);
    lua_register(g_L, "get_window_size", l_get_window_size);
    lua_register(g_L, "http_request", l_http);
    lua_register(g_L, "download_async", l_download_async);
    lua_register(g_L, "download_status", l_download_status);
    lua_register(g_L, "json_parse", l_json_parse);
    lua_register(g_L, "load_lua", l_load_lua);
    lua_register(g_L, "wasm_load", l_wasm_load);
    lua_register(g_L, "wasm_load_raw", l_wasm_load_raw);
    lua_register(g_L, "wasm_call", l_wasm_call);
    lua_register(g_L, "is_loaded_plugin", l_is_loaded_plugin);
    lua_register(g_L, "gl_available", l_gl_available);
    lua_register(g_L, "gl_begin_render", l_gl_begin);
    lua_register(g_L, "gl_end_render", l_gl_end);
    lua_register(g_L, "gl_refresh", l_gl_refresh);
    lua_register(g_L, "gl_viewport", l_gl_viewport);
    lua_register(g_L, "gl_scissor", l_gl_scissor);
    lua_register(g_L, "gl_clear", l_gl_clear);
    lua_register(g_L, "gl_clear_color", l_gl_clear_color);
    lua_register(g_L, "gl_clear_depth", l_gl_clear_depth);
    lua_register(g_L, "gl_read_pixels", l_gl_read_pixels);
    lua_register(g_L, "gl_set_texture_filter", l_gl_set_texture_filter);
    lua_register(g_L, "gl_set_texture_wrap", l_gl_set_texture_wrap);
    lua_register(g_L, "gl_bind_default_fbo", l_gl_bind_default_fbo);
    lua_register(g_L, "vec3_normalize", l_vec3_normalize);
    lua_register(g_L, "vec3_cross", l_vec3_cross);
    lua_register(g_L, "vec3_dot", l_vec3_dot);
    lua_register(g_L, "quat_from_euler", l_quat_from_euler);
    lua_register(g_L, "quat_to_mat4", l_quat_to_mat4);
    lua_register(g_L, "gl_enable", l_gl_enable);
    lua_register(g_L, "gl_disable", l_gl_disable);
    lua_register(g_L, "gl_depth_func", l_gl_depth_func);
    lua_register(g_L, "gl_depth_mask", l_gl_depth_mask);
    lua_register(g_L, "gl_cull_face", l_gl_cull_face);
    lua_register(g_L, "gl_front_face", l_gl_front_face);
    lua_register(g_L, "gl_polygon_mode", l_gl_polygon_mode);
    lua_register(g_L, "gl_blend_func", l_gl_blend_func);
    lua_register(g_L, "gl_blend_func_separate", l_gl_blend_func_separate);
    lua_register(g_L, "gl_blend_equation", l_gl_blend_equation);
    lua_register(g_L, "gl_blend_equation_separate", l_gl_blend_equation_separate);
    lua_register(g_L, "gl_patch_parameteri", l_gl_patch_parameteri);
    lua_register(g_L, "gl_enable_debug", l_gl_enable_debug);
    lua_register(g_L, "gl_create_program", l_gl_create_program);
    lua_register(g_L, "gl_use_program", l_gl_use_program);
    lua_register(g_L, "gl_delete_program", l_gl_delete_program);
    lua_register(g_L, "gl_create_compute_program", l_gl_create_compute_program);
    lua_register(g_L, "gl_dispatch_compute", l_gl_dispatch_compute);
    lua_register(g_L, "gl_uniform_1i", l_gl_uniform_1i);
    lua_register(g_L, "gl_uniform_1f", l_gl_uniform_1f);
    lua_register(g_L, "gl_uniform_2f", l_gl_uniform_2f);
    lua_register(g_L, "gl_uniform_3f", l_gl_uniform_3f);
    lua_register(g_L, "gl_uniform_4f", l_gl_uniform_4f);
    lua_register(g_L, "gl_uniform_mat4", l_gl_uniform_mat4);
    lua_register(g_L, "gl_uniform_mat4_array", l_gl_uniform_mat4_array);
    lua_register(g_L, "gl_get_uniform_block_index", l_gl_get_uniform_block_index);
    lua_register(g_L, "gl_uniform_block_binding", l_gl_uniform_block_binding);
    lua_register(g_L, "gl_create_mesh", l_gl_create_mesh);
    lua_register(g_L, "gl_create_buffer", l_gl_create_buffer);
    lua_register(g_L, "gl_update_mesh_sub", l_gl_update_mesh_sub);
    lua_register(g_L, "gl_draw_mesh", l_gl_draw_mesh);
    lua_register(g_L, "gl_draw_buffer", l_gl_draw_buffer);
    lua_register(g_L, "gl_draw_mesh_instanced", l_gl_draw_mesh_instanced);
    lua_register(g_L, "gl_delete_mesh", l_gl_delete_mesh);
    lua_register(g_L, "gl_create_ssbo", l_gl_create_ssbo);
    lua_register(g_L, "gl_read_ssbo", l_gl_read_ssbo);
    lua_register(g_L, "gl_bind_buffer_base", l_gl_bind_buffer_base);
    lua_register(g_L, "gl_bind_buffer_range", l_gl_bind_buffer_range);
    lua_register(g_L, "gl_update_buffer", l_gl_update_buffer);
    lua_register(g_L, "gl_memory_barrier", l_gl_memory_barrier);
    lua_register(g_L, "gl_active_texture", l_gl_active_texture);
    lua_register(g_L, "gl_bind_texture", l_gl_bind_texture);
    lua_register(g_L, "gl_load_texture", l_gl_load_texture);
    lua_register(g_L, "gl_load_texture_mipmapped", l_gl_load_texture_mipmapped);
    lua_register(g_L, "gl_load_cubemap", l_gl_load_cubemap);
    lua_register(g_L, "gl_create_texture_3d", l_gl_create_texture_3d);
    lua_register(g_L, "gl_update_texture_sub", l_gl_update_texture_sub);
    lua_register(g_L, "gl_update_texture_rect", l_gl_update_texture_rect);
    lua_register(g_L, "gl_tex_parameteri", l_gl_tex_parameteri);
    lua_register(g_L, "gl_tex_storage_2d", l_gl_tex_storage_2d);
    lua_register(g_L, "gl_tex_storage_3d", l_gl_tex_storage_3d);
    lua_register(g_L, "gl_tex_image_2d_multisample", l_gl_tex_image_2d_multisample);
    lua_register(g_L, "gl_delete_texture", l_gl_delete_texture);
    lua_register(g_L, "gl_create_sampler", l_gl_create_sampler);
    lua_register(g_L, "gl_bind_sampler", l_gl_bind_sampler);
    lua_register(g_L, "gl_sampler_parameteri", l_gl_sampler_parameteri);
    lua_register(g_L, "gl_delete_sampler", l_gl_delete_sampler);
    lua_register(g_L, "gl_create_fbo", l_gl_create_fbo);
    lua_register(g_L, "gl_bind_fbo", l_gl_bind_fbo);
    lua_register(g_L, "gl_delete_fbo", l_gl_delete_fbo);
    lua_register(g_L, "gl_load_bbmodel", l_gl_load_bbmodel);
    lua_register(g_L, "gl_load_obj", l_gl_load_obj);
    lua_register(g_L, "gl_print", l_gl_print);
    lua_register(g_L, "mat4_transform", l_mat4_transform);
    lua_register(g_L, "mat4_ortho", l_mat4_ortho);
    lua_register(g_L, "mat4_perspective", l_mat4_perspective);
    lua_register(g_L, "mat4_lookat", l_mat4_lookat);
    lua_register(g_L, "mat4_mul", l_mat4_mul);
    lua_register(g_L, "mat4_rotate_x", l_mat4_rotate_x);
    lua_register(g_L, "mat4_rotate_y", l_mat4_rotate_y);
    lua_register(g_L, "mat4_rotate_z", l_mat4_rotate_z);
    lua_register(g_L, "clipboard_set", l_clipboard_set);
    lua_register(g_L, "set_cursor_visible", l_set_cursor_visible);
    lua_register(g_L, "gl_color_mask", l_gl_color_mask);
    lua_register(g_L, "load_ttf", l_load_ttf);
    lua_register(g_L, "walk_dom", l_walk_dom);
    lua_register(g_L, "remove_node", l_remove_node);
    registerGLConstants(g_L);
    Plugins::initAllPlugins(g_L);
}
void exec(const char* code) {
    if (!code || !*code) return;
    if (!g_L) init();
    __try {
        if (luaL_dostring(g_L, code) != 0) {
            const char* e = lua_tostring(g_L, -1);
            const char* msg = e ? e : "Unknown error";
            OutputDebugStringA(msg);
            OutputDebugStringA("\n");
            consoleLog(LumeString("[LUA ERROR] ") + msg);
            lua_pop(g_L, 1);
        }
    }
    __except (GetExceptionCode() == LUA_PANIC_CODE ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {
    }
}
inline void exec(const LumeString& code) {
    exec(code.c_str());
}
void reset() {
    for (auto cb : Plugins::g_onResetCallbacks) {
        cb();
    }
    Plugins::g_onResetCallbacks.clear();
    Plugins::g_frameCallbacks.clear();
    releaseMouse();
    if (g_fullscreenCanvas) exitFullscreenCanvas();
    for (auto& kv : g_timerRefs) {
        KillTimer(g_mainWnd, kv.first);
        if (g_L) luaL_unref(g_L, LUA_REGISTRYINDEX, kv.second);
    }
    for (auto& kv : g_canvasClickRefs) {
        if (g_L) luaL_unref(g_L, LUA_REGISTRYINDEX, kv.second);
    }
    CustomShaders::clear();
    g_canvasClickRefs.clear();
    g_timerRefs.clear();
    g_mouseWheelDelta = 0;
    g_mouseDeltaX = 0;
    ParticleFX::g_emitters.clear();
    if (g_keyDownRef != LUA_NOREF && g_L) luaL_unref(g_L, LUA_REGISTRYINDEX, g_keyDownRef);
    g_keyDownRef = LUA_NOREF;
    Bindings::reset();
    GLCanvas::destroyAll();
    ImageCache::clear();
    WasmEngine::clear();
    ModernGL::clear();
    clearAllFBOs();
    ScriptGL::clearTextures();
    CoreText::clear();
    GLModelCache::clear();
    GradientText::cleanupBuffers();
    if (g_L) {
        lua_close(g_L);
        g_L = nullptr;
    }
}
}
#ifdef g_doc
#undef g_doc
#endif
#ifdef g_curUrl
#undef g_curUrl
#endif
struct PendingPage {
    LumeString body;
    LumeString url;
    bool error = false;
    int navId = 0;
    bool isHistoryNav = false;
};
LumeVector<PendingPage> g_pendingPages;
LumeMutex g_pageMutex;
namespace HTP {
    LumeMap<LumeString, LumeSharedPtr<HTP::Elem>> g_domIdMap;
}
HTP::Doc g_doc;
LumeString g_curUrl;
LumeVector<LumeString> g_hist;
int g_histPos = -1;
int g_currentNavId = 0;
bool extractFlag(LumeString& url, const char* flag) {
    while (!url.empty() && (url.back() == ' ' || url.back() == '\t' || url.back() == '\r' || url.back() == '\n')) {
        url.pop_back();
    }
    size_t flagLen = 0;
    while (flag[flagLen]) flagLen++;
    if (url.length() >= flagLen) {
        size_t pos = url.length() - flagLen;
        bool match = true;
        for (size_t i = 0; i < flagLen; ++i) {
            char c1 = url[pos + i];
            char c2 = flag[i];
            if (c1 >= 'A' && c1 <= 'Z') c1 += 32;
            if (c2 >= 'A' && c2 <= 'Z') c2 += 32;
            if (c1 != c2) { match = false; break; }
        }
        if (match) {
            url.erase(pos, flagLen);
            while (!url.empty() && (url.back() == ' ' || url.back() == '\t')) url.pop_back();
            return true;
        }
    }
    return false;
}
LumeString resolveUrl(const LumeString& url, const LumeString& baseUrl) {
    LumeString target = url;
    bool baseIsRemote = (baseUrl.find("http://") == 0 || baseUrl.find("https://") == 0);
    if (target.find("file://") == 0) {
        LumeString pathPart = target.substr(7);
        if (pathPart.find(':') == LumeString::npos && pathPart.find('/') != 0 && pathPart.find('\\') != 0) {
            target = pathPart;
        }
        else {
            return target;
        }
    }
    if (baseIsRemote) {
        if (target.find("file://") == 0 || (target.length() >= 2 && target[1] == ':')) {
            return "about:blank";
        }
    }
    else if (target.find("://") != LumeString::npos) {
        return target;
    }
    if (target.length() >= 2 && target[1] == ':') return "file://" + target;
    if (target.find("about:") == 0) return target;
    LumeString base = baseUrl;
    bool hasFilePrefix = false;
    if (base.find("file://") == 0) {
        hasFilePrefix = true;
        base = base.substr(7);
    }
    if (hasFilePrefix || base.find('\\') != LumeString::npos || (base.length() >= 2 && base[1] == ':')) {
        char baseBuf[MAX_PATH];
        lstrcpynA(baseBuf, base.c_str(), MAX_PATH);
        for (int i = 0; baseBuf[i]; i++) if (baseBuf[i] == '/') baseBuf[i] = '\\';
        PathRemoveFileSpecA(baseBuf);
        char targetBuf[MAX_PATH];
        lstrcpynA(targetBuf, target.c_str(), MAX_PATH);
        for (int i = 0; targetBuf[i]; i++) if (targetBuf[i] == '/') targetBuf[i] = '\\';
        char out[MAX_PATH];
        PathCombineA(out, baseBuf, targetBuf);
        LumeString result = out;
        if (hasFilePrefix) return "file://" + result;
        return result;
    }
    wchar_t outW[2048];
    DWORD lenW = 2048;
    LumeWString wBase = utf8_to_wstring(base);
    LumeWString wUrl = utf8_to_wstring(target);
    if (UrlCombineW(wBase.c_str(), wUrl.c_str(), outW, &lenW, 0) == S_OK) {
        return wstring_to_utf8(outW);
    }
    return "http://" + target;
}
namespace MathParser {
    inline void skipWS(const char*& p) {
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') p++;
    }
    double evalExpr(const char*& p, double x);
    inline double evalFactor(const char*& p, double x) {
        skipWS(p);
        bool neg = false;
        while (*p == '+' || *p == '-') {
            if (*p == '-') neg = !neg;
            p++;
            skipWS(p);
        }
        double res = 0.0;
        if (*p == '(') {
            p++;
            res = evalExpr(p, x);
            skipWS(p);
            if (*p == ')') p++;
        }
        else if (*p == 'x' || *p == 'X' || *p == 't' || *p == 'T') {
            res = x;
            p++;
        }
        else if ((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z')) {
            char fn[16] = {};
            int fi = 0;
            while (((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z')) && fi < 15) {
                char c = *p++;
                if (c >= 'A' && c <= 'Z') c += 32;
                fn[fi++] = c;
            }
            fn[fi] = 0;
            skipWS(p);
            double arg = 0.0;
            if (*p == '(') {
                p++;
                arg = evalExpr(p, x);
                skipWS(p);
                if (*p == ')') p++;
            }
            if (fast_streq(fn, "sin"))       res = ::sin(arg);
            else if (fast_streq(fn, "cos"))  res = ::cos(arg);
            else if (fast_streq(fn, "tan"))  res = ::tan(arg);
            else if (fast_streq(fn, "abs"))  res = lume_abs(arg);
            else if (fast_streq(fn, "sqrt")) res = (arg >= 0.0 ? ::sqrt(arg) : 0.0);
            else if (fast_streq(fn, "pi"))   res = 3.14159265358979323846;
        }
        else if ((*p >= '0' && *p <= '9') || *p == '.') {
            double val = 0.0;
            while (*p >= '0' && *p <= '9') {
                val = val * 10.0 + (*p - '0');
                p++;
            }
            if (*p == '.') {
                p++;
                double frac = 1.0;
                while (*p >= '0' && *p <= '9') {
                    frac *= 0.1;
                    val += (*p - '0') * frac;
                    p++;
                }
            }
            res = val;
            while ((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z')) p++;
        }
        else {
            if (*p && *p != ')' && *p != '+' && *p != '-' && *p != '*' && *p != '/') {
                p++;
            }
        }
        return neg ? -res : res;
    }
    inline double evalPower(const char*& p, double x) {
        double left = evalFactor(p, x);
        skipWS(p);
        if (*p == '^') {
            p++;
            double right = evalPower(p, x);
            return ::pow(left, right);
        }
        return left;
    }
    inline double evalTerm(const char*& p, double x) {
        double left = evalPower(p, x);
        skipWS(p);
        while (*p == '*' || *p == '/') {
            char op = *p++;
            double right = evalPower(p, x);
            if (op == '*') left *= right;
            else if (op == '/') left = (right != 0.0) ? (left / right) : 0.0;
            skipWS(p);
        }
        return left;
    }
    inline double evalExpr(const char*& p, double x) {
        double left = evalTerm(p, x);
        skipWS(p);
        while (*p == '+' || *p == '-') {
            char op = *p++;
            double right = evalTerm(p, x);
            if (op == '+') left += right;
            else if (op == '-') left -= right;
            skipWS(p);
        }
        return left;
    }
    inline double evaluate(const char* expr, double x) {
        if (!expr || !*expr) return 0.0;
        const char* p = expr;
        return evalExpr(p, x);
    }
}
namespace AARenderer {
    struct AASurface {
        HDC dc = nullptr;
        HBITMAP bmp = nullptr;
        HBITMAP oldBmp = nullptr;
        BYTE* bits = nullptr;
        int w = 0, h = 0;
        void ensure(HDC ref, int reqW, int reqH) {
            if (w >= reqW && h >= reqH) return;
            if (dc) {
                SelectObject(dc, oldBmp);
                DeleteObject(bmp);
                DeleteDC(dc);
            }
            w = (reqW + 127) & ~127;
            h = (reqH + 127) & ~127;
            BITMAPINFO bmi = {};
            bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bmi.bmiHeader.biWidth = w;
            bmi.bmiHeader.biHeight = -h;
            bmi.bmiHeader.biPlanes = 1;
            bmi.bmiHeader.biBitCount = 32;
            bmi.bmiHeader.biCompression = BI_RGB;
            dc = CreateCompatibleDC(ref);
            bmp = CreateDIBSection(dc, &bmi, DIB_RGB_COLORS, (void**)&bits, NULL, 0);
            oldBmp = (HBITMAP)SelectObject(dc, bmp);
        }
    };
    static AASurface g_surf;
    inline void cleanup() {
        if (g_surf.dc) {
            SelectObject(g_surf.dc, g_surf.oldBmp);
            DeleteObject(g_surf.bmp);
            DeleteDC(g_surf.dc);
            g_surf.dc = nullptr;
            g_surf.w = 0;
            g_surf.h = 0;
        }
    }
    inline void drawAALineSegment(BYTE* bits, int bufW, int bufH, float x0, float y0, float x1, float y1, HTP::Color col, float thickness) {
        float dx = x1 - x0;
        float dy = y1 - y0;
        float lenSq = dx * dx + dy * dy;
        float radius = thickness * 0.5f;
        float pad = radius + 1.5f;
        int minX = (int)(x0 < x1 ? x0 - pad : x1 - pad);
        int maxX = (int)(x0 > x1 ? x0 + pad : x1 + pad);
        int minY = (int)(y0 < y1 ? y0 - pad : y1 - pad);
        int maxY = (int)(y0 > y1 ? y0 + pad : y1 + pad);
        if (minX < 0) minX = 0;
        if (minY < 0) minY = 0;
        if (maxX >= bufW) maxX = bufW - 1;
        if (maxY >= bufH) maxY = bufH - 1;
        BYTE cr = (BYTE)col.r;
        BYTE cg = (BYTE)col.g;
        BYTE cb = (BYTE)col.b;
        for (int py = minY; py <= maxY; py++) {
            BYTE* row = bits + (py * bufW + minX) * 4;
            for (int px = minX; px <= maxX; px++, row += 4) {
                float px_f = (float)px + 0.5f;
                float py_f = (float)py + 0.5f;
                float t = 0.0f;
                if (lenSq > 0.0001f) {
                    t = ((px_f - x0) * dx + (py_f - y0) * dy) / lenSq;
                    if (t < 0.0f) t = 0.0f;
                    else if (t > 1.0f) t = 1.0f;
                }
                float cx = x0 + t * dx;
                float cy = y0 + t * dy;
                float dist = (float)::sqrt((double)((px_f - cx) * (px_f - cx) + (py_f - cy) * (py_f - cy)));
                float d = dist - (radius - 0.5f);
                if (d < 1.0f) {
                    float alpha_f = (d <= 0.0f) ? 1.0f : (1.0f - d);
                    int alpha = (int)(alpha_f * 255.0f);
                    if (alpha > 0) {
                        int inv = 255 - alpha;
                        row[0] = (BYTE)((cb * alpha + row[0] * inv) >> 8);
                        row[1] = (BYTE)((cg * alpha + row[1] * inv) >> 8);
                        row[2] = (BYTE)((cr * alpha + row[2] * inv) >> 8);
                    }
                }
            }
        }
    }
}
namespace CustomShaders {
    struct ShaderPass {
        GLuint prog = 0;
        GLuint vao = 0;
        GLuint vbo = 0;
        GLint uOrtho = -1;
        GLint uRes = -1;
        GLint uTime = -1;
        GLint uMouse = -1;
        GLint uScroll = -1;
        GLint uRadius = -1;
        GLint uBox = -1;
        GLint uOpacity = -1;
        bool valid = false;
    };
    static LumeMap<LumeString, ShaderPass> g_shaders;
    static const char* kShaderVS =
        "#version 330 core\n"
        "layout(location = 0) in vec2 aPos;\n"
        "uniform mat4 uOrtho;\n"
        "uniform vec4 u_box;\n"
        "out vec2 vLocalPos;\n"
        "void main() {\n"
        "    gl_Position = uOrtho * vec4(aPos, 0.0, 1.0);\n"
        "    vLocalPos = aPos - u_box.xy;\n"
        "}\n";
    inline ShaderPass compileShader(const LumeString& userCode) {
        ShaderPass pass = {};
        if (userCode.empty() || !glCreateShader) return pass;
        LumeString fsSrc =
            "#version 330 core\n"
            "in vec2 vLocalPos;\n"
            "out vec4 FragColor;\n"
            "uniform vec2 u_resolution;\n"
            "uniform float u_time;\n"
            "uniform vec2 u_mouse;\n"
            "uniform float u_scroll;\n"
            "uniform float u_radius;\n"
            "uniform float u_opacity;\n"
            "uniform vec4 u_box;\n"
            "#define iResolution vec3(u_resolution, 1.0)\n"
            "#define iTime u_time\n"
            "#define iMouse vec4(u_mouse, 0.0, 0.0)\n"
            "float roundedBoxSDF(vec2 p, vec2 b, float r) {\n"
            "    vec2 q = abs(p) - b + vec2(r);\n"
            "    return min(max(q.x, q.y), 0.0) + length(max(q, 0.0)) - r;\n"
            "}\n"
            + userCode + "\n"
            "void main() {\n"
            "    if (u_radius > 0.0) {\n"
            "        vec2 halfSize = u_box.zw * 0.5;\n"
            "        float dist = roundedBoxSDF(vLocalPos - halfSize, halfSize, u_radius);\n"
            "        if (dist > 0.5) discard;\n"
            "    }\n"
            "    vec4 col = vec4(0.0);\n"
            "    vec2 fc = vec2(vLocalPos.x, u_resolution.y - vLocalPos.y);\n"
            "    mainImage(col, fc);\n"
            "    float alpha = col.a * u_opacity;\n"
            "    if (u_radius > 0.0) {\n"
            "        vec2 halfSize = u_box.zw * 0.5;\n"
            "        float dist = roundedBoxSDF(vLocalPos - halfSize, halfSize, u_radius);\n"
            "        alpha *= clamp(0.5 - dist, 0.0, 1.0);\n"
            "    }\n"
            "    FragColor = vec4(col.rgb, alpha);\n"
            "}\n";
        GLuint vs = glCreateShader(GL_VERTEX_SHADER);
        const char* vsPtr = kShaderVS;
        glShaderSource(vs, 1, &vsPtr, nullptr);
        glCompileShader(vs);
        GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
        const char* fsPtr = fsSrc.c_str();
        glShaderSource(fs, 1, &fsPtr, nullptr);
        glCompileShader(fs);
        GLint ok = 0;
        glGetShaderiv(fs, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            char log[1024] = {};
            glGetShaderInfoLog(fs, 1024, nullptr, log);
            consoleLog(LumeString("[Custom Shader Error] ") + log);
            glDeleteShader(vs);
            glDeleteShader(fs);
            return pass;
        }
        pass.prog = glCreateProgram();
        glAttachShader(pass.prog, vs);
        glAttachShader(pass.prog, fs);
        glLinkProgram(pass.prog);
        glDeleteShader(vs);
        glDeleteShader(fs);
        pass.uOrtho = glGetUniformLocation(pass.prog, "uOrtho");
        pass.uRes = glGetUniformLocation(pass.prog, "u_resolution");
        pass.uTime = glGetUniformLocation(pass.prog, "u_time");
        pass.uMouse = glGetUniformLocation(pass.prog, "u_mouse");
        pass.uScroll = glGetUniformLocation(pass.prog, "u_scroll");
        pass.uRadius = glGetUniformLocation(pass.prog, "u_radius");
        pass.uBox = glGetUniformLocation(pass.prog, "u_box");
        pass.uOpacity = glGetUniformLocation(pass.prog, "u_opacity");
        glGenVertexArrays(1, &pass.vao);
        glGenBuffers(1, &pass.vbo);
        glBindVertexArray(pass.vao);
        glBindBuffer(GL_ARRAY_BUFFER, pass.vbo);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
        pass.valid = true;
        return pass;
    }
    inline ShaderPass& get(const LumeString& code) {
        auto it = g_shaders.find(code);
        if (it != g_shaders.end()) return it->second;
        g_shaders[code] = compileShader(code);
        return g_shaders[code];
    }
    void clear() {
        if (!PageViewportGL::makeCurrent()) return;
        for (auto& kv : g_shaders) {
            if (kv.second.prog) glDeleteProgram(kv.second.prog);
            if (kv.second.vao) glDeleteVertexArrays(1, &kv.second.vao);
            if (kv.second.vbo) glDeleteBuffers(1, &kv.second.vbo);
        }
        g_shaders.clear();
        wglMakeCurrent(nullptr, nullptr);
    }
}
namespace SVGParser {
    struct Point { float x, y; };
    struct SubPath {
        LumeVector<Point> pts;
        bool closed = false;
    };
    inline void skipSep(const char*& p) {
        while (*p && (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n' || *p == ',')) p++;
    }
    inline float parseNum(const char*& p) {
        skipSep(p);
        bool neg = false;
        if (*p == '-') {
            neg = true;
            p++;
        }
        else if (*p == '+') {
            p++;
        }
        float val = 0.0f;
        while (*p >= '0' && *p <= '9') {
            val = val * 10.0f + (float)(*p - '0');
            p++;
        }
        if (*p == '.') {
            p++;
            float frac = 0.1f;
            while (*p >= '0' && *p <= '9') {
                val += (float)(*p - '0') * frac;
                frac *= 0.1f;
                p++;
            }
        }
        if (*p == 'e' || *p == 'E') {
            p++;
            bool eNeg = false;
            if (*p == '-') {
                eNeg = true;
                p++;
            }
            else if (*p == '+') p++;
            int exp = 0;
            while (*p >= '0' && *p <= '9') {
                exp = exp * 10 + (*p - '0');
                p++;
            }
            float mult = 1.0f;
            for (int i = 0; i < exp; ++i) mult *= 10.0f;
            val = eNeg ? (val / mult) : (val * mult);
        }
        return neg ? -val : val;
    }
    inline float l_clamp(float v, float lo, float hi) {
        return v < lo ? lo : (v > hi ? hi : v);
    }
    inline float l_acos(float x) {
        x = l_clamp(x, -1.0f, 1.0f);
        float neg = (x < 0.0f) ? 1.0f : 0.0f;
        x = fabsf(x);
        float ret = -0.0187293f;
        ret = ret * x + 0.0742610f;
        ret = ret * x - 0.2121144f;
        ret = ret * x + 1.5707288f;
        ret = ret * sqrtf(1.0f - x);
        ret = ret - 2.0f * neg * ret;
        return neg * 3.1415926535f + ret;
    }
    inline float calcVectorAngle(float ux, float uy, float vx, float vy) {
        float dot = ux * vx + uy * vy;
        float len = sqrtf((ux * ux + uy * uy) * (vx * vx + vy * vy));
        if (len <= 0.00001f) return 0.0f;
        float a = l_acos(dot / len);
        return ((ux * vy - uy * vx) < 0.0f) ? -a : a;
    }
    inline void addSvgArc(LumeVector<Point>& pts, float x1, float y1, float x2, float y2, float rx, float ry, float phi, bool fa, bool fs) {
        if (rx <= 0.001f || ry <= 0.001f) {
            pts.push_back({x2, y2});
            return;
        }
        float dx = (x1 - x2) * 0.5f, dy = (y1 - y2) * 0.5f;
        float cosPhi = cosf(phi), sinPhi = sinf(phi);
        float x1p = cosPhi * dx + sinPhi * dy, y1p = -sinPhi * dx + cosPhi * dy;
        float rxSq = rx * rx, rySq = ry * ry;
        float x1pSq = x1p * x1p, y1pSq = y1p * y1p;
        float radCheck = x1pSq / rxSq + y1pSq / rySq;
        if (radCheck > 1.0f) {
            float s = sqrtf(radCheck);
            rx *= s; ry *= s;
            rxSq = rx * rx; rySq = ry * ry;
        }
        float sign = (fa == fs) ? -1.0f : 1.0f;
        float sq = (rxSq * rySq - rxSq * y1pSq - rySq * x1pSq) / (rxSq * y1pSq + rySq * x1pSq);
        if (sq < 0.0f) sq = 0.0f;
        float coef = sign * sqrtf(sq);
        float cxp = coef * ((rx * y1p) / ry);
        float cyp = coef * (-(ry * x1p) / rx);
        float cx = cosPhi * cxp - sinPhi * cyp + (x1 + x2) * 0.5f;
        float cy = sinPhi * cxp + cosPhi * cyp + (y1 + y2) * 0.5f;
        float theta1 = calcVectorAngle(1.0f, 0.0f, (x1p - cxp) / rx, (y1p - cyp) / ry);
        float dtheta = calcVectorAngle((x1p - cxp) / rx, (y1p - cyp) / ry, (-x1p - cxp) / rx, (-y1p - cyp) / ry);
        if (!fs && dtheta > 0.0f) dtheta -= 6.2831853f;
        else if (fs && dtheta < 0.0f) dtheta += 6.2831853f;
        int segs = (int)(fabsf(dtheta) / 0.785398f) + 1;
        if (segs < 2) segs = 2;
        if (segs > 16) segs = 16;
        for (int i = 1; i <= segs; ++i) {
            float th = theta1 + dtheta * ((float)i / (float)segs);
            float px = cosPhi * (rx * cosf(th)) - sinPhi * (ry * sinf(th)) + cx;
            float py = sinPhi * (rx * cosf(th)) + cosPhi * (ry * sinf(th)) + cy;
            pts.push_back({px, py});
        }
    }
    inline void evalCubic(LumeVector<Point>& pts, Point p0, Point p1, Point p2, Point p3, int steps = 6) {
        for (int i = 1; i <= steps; ++i) {
            float t = (float)i / (float)steps;
            float it = 1.0f - t;
            float x = it * it * it * p0.x + 3.0f * it * it * t * p1.x + 3.0f * it * t * t * p2.x + t * t * t * p3.x;
            float y = it * it * it * p0.y + 3.0f * it * it * t * p1.y + 3.0f * it * t * t * p2.y + t * t * t * p3.y;
            pts.push_back({x, y});
        }
    }
    inline void updateBounds(float x, float y, float& minX, float& minY, float& maxX, float& maxY) {
        if (x < minX) minX = x;
        if (x > maxX) maxX = x;
        if (y < minY) minY = y;
        if (y > maxY) maxY = y;
    }
    inline void parsePath(const char* d, LumeVector<SubPath>& outPaths, float& minX, float& minY, float& maxX, float& maxY) {
        if (!d || !*d) return;
        const char* p = d;
        float curX = 0, curY = 0;
        float startX = 0, startY = 0;
        Point lastCubicControl = {0, 0};
        char lastCmd = 0;
        minX = 1e9f; minY = 1e9f; maxX = -1e9f; maxY = -1e9f;
        SubPath curPath;
        while (*p) {
            skipSep(p);
            if (!*p) break;
            char c = *p;
            if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {
                lastCmd = c;
                p++;
            }
            bool rel = (lastCmd >= 'a' && lastCmd <= 'z');
            char cmd = rel ? (char)(lastCmd - 32) : lastCmd;
            if (cmd == 'M') {
                if (!curPath.pts.empty()) {
                    outPaths.push_back(curPath);
                    curPath.pts.clear();
                    curPath.closed = false;
                }
                float x = parseNum(p);
                float y = parseNum(p);
                curX = rel ? (curX + x) : x;
                curY = rel ? (curY + y) : y;
                startX = curX; startY = curY;
                curPath.pts.push_back({curX, curY});
                updateBounds(curX, curY, minX, minY, maxX, maxY);
                lastCmd = rel ? 'l' : 'L';
            }
            else if (cmd == 'L') {
                float x = parseNum(p);
                float y = parseNum(p);
                curX = rel ? (curX + x) : x;
                curY = rel ? (curY + y) : y;
                curPath.pts.push_back({curX, curY});
                updateBounds(curX, curY, minX, minY, maxX, maxY);
            }
            else if (cmd == 'H') {
                float x = parseNum(p);
                curX = rel ? (curX + x) : x;
                curPath.pts.push_back({curX, curY});
                updateBounds(curX, curY, minX, minY, maxX, maxY);
            }
            else if (cmd == 'V') {
                float y = parseNum(p);
                curY = rel ? (curY + y) : y;
                curPath.pts.push_back({curX, curY});
                updateBounds(curX, curY, minX, minY, maxX, maxY);
            }
            else if (cmd == 'C') {
                float x1 = parseNum(p), y1 = parseNum(p);
                float x2 = parseNum(p), y2 = parseNum(p);
                float x  = parseNum(p), y  = parseNum(p);
                Point p0 = {curX, curY};
                Point p1 = {rel ? (curX + x1) : x1, rel ? (curY + y1) : y1};
                Point p2 = {rel ? (curX + x2) : x2, rel ? (curY + y2) : y2};
                Point p3 = {rel ? (curX + x)  : x,  rel ? (curY + y)  : y};
                evalCubic(curPath.pts, p0, p1, p2, p3);
                curX = p3.x; curY = p3.y;
                lastCubicControl = p2;
                updateBounds(curX, curY, minX, minY, maxX, maxY);
                updateBounds(p1.x, p1.y, minX, minY, maxX, maxY);
                updateBounds(p2.x, p2.y, minX, minY, maxX, maxY);
            }
            else if (cmd == 'S') {
                Point p1 = {curX * 2.0f - lastCubicControl.x, curY * 2.0f - lastCubicControl.y};
                float x2 = parseNum(p), y2 = parseNum(p);
                float x  = parseNum(p), y  = parseNum(p);
                Point p0 = {curX, curY};
                Point p2 = {rel ? (curX + x2) : x2, rel ? (curY + y2) : y2};
                Point p3 = {rel ? (curX + x)  : x,  rel ? (curY + y)  : y};
                evalCubic(curPath.pts, p0, p1, p2, p3);
                curX = p3.x; curY = p3.y;
                lastCubicControl = p2;
                updateBounds(curX, curY, minX, minY, maxX, maxY);
                updateBounds(p2.x, p2.y, minX, minY, maxX, maxY);
            }
            else if (cmd == 'A') {
                float rx = fabsf(parseNum(p));
                float ry = fabsf(parseNum(p));
                float rot = parseNum(p) * 0.01745329f;
                float largeArc = parseNum(p);
                float sweep = parseNum(p);
                float x = parseNum(p);
                float y = parseNum(p);
                float targetX = rel ? (curX + x) : x;
                float targetY = rel ? (curY + y) : y;

                addSvgArc(curPath.pts, curX, curY, targetX, targetY, rx, ry, rot, largeArc > 0.5f, sweep > 0.5f);
                curX = targetX; curY = targetY;
                updateBounds(curX, curY, minX, minY, maxX, maxY);
            }
            else if (cmd == 'Z') {
                curPath.closed = true;
                curX = startX; curY = startY;
                outPaths.push_back(curPath);
                curPath.pts.clear();
                curPath.closed = false;
            }
            else {
                p++;
            }
        }
        if (!curPath.pts.empty()) {
            outPaths.push_back(curPath);
        }
    }
}
static LumeMap<LumeString, GLuint> s_glTexCache;
inline GLuint getGLTextureForImage(const LumeString& url, Gdiplus::Image* img) {
    if (url.empty() || !img) return 0;
    auto it = s_glTexCache.find(url);
    if (it != s_glTexCache.end()) return it->second;
    int w = img->GetWidth();
    int h = img->GetHeight();
    if (w <= 0 || h <= 0) return 0;
    Gdiplus::Bitmap* bmp = (Gdiplus::Bitmap*)img;
    Gdiplus::Rect rect(0, 0, w, h);
    Gdiplus::BitmapData data;
    if (bmp->LockBits(&rect, Gdiplus::ImageLockModeRead, PixelFormat32bppARGB, &data) == Gdiplus::Ok) {
        GLuint tid = 0;
        glGenTextures(1, &tid);
        glBindTexture(GL_TEXTURE_2D, tid);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        LumeVector<unsigned char> px(w * h * 4);
        const unsigned char* src = (const unsigned char*)data.Scan0;
        for (int y = 0; y < h; y++) {
            for (int x = 0; x < w; x++) {
                int s_idx = y * data.Stride + x * 4;
                int d_idx = (y * w + x) * 4;
                px[d_idx + 0] = src[s_idx + 2];
                px[d_idx + 1] = src[s_idx + 1];
                px[d_idx + 2] = src[s_idx + 0];
                px[d_idx + 3] = src[s_idx + 3];
            }
        }
        bmp->UnlockBits(&data);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
        s_glTexCache[url] = tid;
        return tid;
    }
    return 0;
}
namespace Render {
    struct Hit {
        RECT r;
        LumeString url, action, elemId;
        const HTP::Elem* targetElem = nullptr;
        bool isInput = false, isBtn = false, isGLCanvas = false;
        bool isExternal = false;
        LumeString canvasId;
        int canvasW = 0, canvasH = 0;
        int zIndex = 0;
        bool autoCapture = true;
        void* customData = nullptr;
    };
    enum CmdType : uint8_t {
        CMD_ROUND_RECT,
        CMD_TEXT,
        CMD_LINK,
        CMD_BUTTON,
        CMD_INPUT,
        CMD_GL_CANVAS,
        CMD_DIVIDER,
        CMD_ITEM,
        CMD_IMAGE,
        CMD_LINE_GRAPH,
        CMD_SHAPE,
        CMD_SLIDER,
        CMD_TOGGLE,
        CMD_PARTICLES,
        CMD_SHADER,
        CMD_ICON,
        CMD_CUSTOM_TAG
    };
    struct RenderCmd {
        CmdType type;
        int zIndex = 0;
        int top = 0;
        int bottom = 0;
        int x = 0, y = 0, w = 0, h = 0;
        int fontSize = 15;
        HTP::Color col1, col2;
        int param1 = 0, param2 = 0;
        float floatParam = 0.0f;
        HFONT font = nullptr;
        LumeString text;
        LumeSharedPtr<Gdiplus::Image> img;
        LumeSharedPtr<HTP::Elem> elem;
        LumeVector<POINT> points;
        CustomTagHandler customHandler;
    };
    class Engine {
    private:
        LumeVector<RenderCmd> renderQueue;
        LumeVector<int> blockHeights;
        struct TH_Entry {uint64_t k; int v; bool occ;};
        TH_Entry* th_tab = nullptr; size_t th_cap = 0, th_sz = 0;
        struct TS_Entry {uint64_t k; SIZE v; bool occ;};
        TS_Entry* ts_tab = nullptr; size_t ts_cap = 0, ts_sz = 0;
        struct Est_Entry {const HTP::Elem* k; int v; bool occ;};
        Est_Entry* est_tab = nullptr; size_t est_cap = 0, est_sz = 0;
        void clear_th() {
            if (th_tab && th_cap > 0) {
                ZeroMemory(th_tab, th_cap * sizeof(TH_Entry));
                th_sz = 0;
            }
        }
        void clear_ts() {
            if (ts_tab && ts_cap > 0) {
                ZeroMemory(ts_tab, ts_cap * sizeof(TS_Entry));
                ts_sz = 0;
            }
        }
        void clear_est() {
            if (est_tab && est_cap > 0) {
                ZeroMemory(est_tab, est_cap * sizeof(Est_Entry));
                est_sz = 0;
            }
        }
        int* get_th(uint64_t k) {
            if (!th_cap) return nullptr;
            size_t idx = (k ^ (k >> 32)) & (th_cap - 1);
            while (th_tab[idx].occ) {
                if (th_tab[idx].k == k) return &th_tab[idx].v;
                idx = (idx + 1) & (th_cap - 1);
            }
            return nullptr;
        }
        void set_th(uint64_t k, int v) {
            if (th_sz >= th_cap / 2) {
                size_t oCap = th_cap; TH_Entry* oTab = th_tab;
                th_cap = oCap == 0 ? 16 : oCap * 2;
                th_tab = (TH_Entry*)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, th_cap * sizeof(TH_Entry));
                th_sz = 0;
                if (oTab) {
                    for (size_t j = 0; j < oCap; ++j) if (oTab[j].occ) set_th(oTab[j].k, oTab[j].v);
                    HeapFree(GetProcessHeap(), 0, oTab);
                }
            }
            size_t idx = (k ^ (k >> 32)) & (th_cap - 1);
            while (th_tab[idx].occ) {
                if (th_tab[idx].k == k) {
                    th_tab[idx].v = v;
                    return;
                }
                idx = (idx + 1) & (th_cap - 1);
            }
            th_tab[idx] = {k, v, true}; th_sz++;
        }
        SIZE* get_ts(uint64_t k) {
            if (!ts_cap) return nullptr;
            size_t idx = (k ^ (k >> 32)) & (ts_cap - 1);
            while (ts_tab[idx].occ) {
                if (ts_tab[idx].k == k) return &ts_tab[idx].v;
                idx = (idx + 1) & (ts_cap - 1);
            }
            return nullptr;
        }
        void set_ts(uint64_t k, SIZE v) {
            if (ts_sz >= ts_cap / 2) {
                size_t oCap = ts_cap; TS_Entry* oTab = ts_tab;
                ts_cap = oCap == 0 ? 16 : oCap * 2;
                ts_tab = (TS_Entry*)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, ts_cap * sizeof(TS_Entry));
                ts_sz = 0;
                if (oTab) {
                    for (size_t j = 0; j < oCap; ++j) if (oTab[j].occ) set_ts(oTab[j].k, oTab[j].v);
                    HeapFree(GetProcessHeap(), 0, oTab);
                }
            }
            size_t idx = (k ^ (k >> 32)) & (ts_cap - 1);
            while (ts_tab[idx].occ) {
                if (ts_tab[idx].k == k) {
                    ts_tab[idx].v = v;
                    return;
                }
                idx = (idx + 1) & (ts_cap - 1);
            }
            ts_tab[idx] = {k, v, true};
            ts_sz++;
        }
        int* get_est(const HTP::Elem* k) {
            if (!est_cap) return nullptr;
            uint64_t ptr = (uint64_t)k;
            size_t idx = (ptr ^ (ptr >> 32)) & (est_cap - 1);
            while (est_tab[idx].occ) {
                if (est_tab[idx].k == k) return &est_tab[idx].v;
                idx = (idx + 1) & (est_cap - 1);
            }
            return nullptr;
        }
        void set_est(const HTP::Elem* k, int v) {
            if (est_sz >= est_cap / 2) {
                size_t oCap = est_cap; Est_Entry* oTab = est_tab;
                est_cap = oCap == 0 ? 16 : oCap * 2;
                est_tab = (Est_Entry*)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, est_cap * sizeof(Est_Entry));
                est_sz = 0;
                if (oTab) {
                    for (size_t j = 0; j < oCap; ++j) if (oTab[j].occ) set_est(oTab[j].k, oTab[j].v);
                    HeapFree(GetProcessHeap(), 0, oTab);
                }
            }
            uint64_t ptr = (uint64_t)k;
            size_t idx = (ptr ^ (ptr >> 32)) & (est_cap - 1);
            while (est_tab[idx].occ) {
                if (est_tab[idx].k == k) {
                    est_tab[idx].v = v;
                    return;
                }
                idx = (idx + 1) & (est_cap - 1);
            }
            est_tab[idx] = {k, v, true}; est_sz++;
        }
        int scrollY = 0, contentH = 0, curY = 0;
        int viewportH = 0;
        struct GLCache {LumeString id; int x, y, w, h;};
        LumeVector<GLCache> glCanvases;
        LumeVector<Hit> docHits;
        LumeVector<Hit>* pH = nullptr;
        inline const char* getRefPtr(const HTP::Props& p, const char* k) const {
            return p.get(k, "");
        }
        uint64_t hashText(const char* str, int w, HFONT f) {
            uint64_t h = 2166136261u;
            while (*str) {
                h ^= (uint8_t)*str++;
                h *= 16777619u;
            }
            h ^= (uint64_t)w; h *= 16777619u;
            h ^= (uint64_t)(uintptr_t)f;
            return h;
        }
        void fillRR(HDC dc, int x, int y, int w, int h, HTP::Color c, int rad = 5) {
            HBRUSH b = CreateSolidBrush(c.cr());
            HPEN p = CreatePen(PS_SOLID, 1, c.cr());
            auto ob = SelectObject(dc, b);
            auto op = SelectObject(dc, p);
            RoundRect(dc, x, y, x + w, y + h, rad, rad);
            SelectObject(dc, ob);
            SelectObject(dc, op);
            DeleteObject(b);
            DeleteObject(p);
        }
        void registerHit(const LumeSharedPtr<HTP::Elem>& e, int hx, int hy, int hw, int hh, int hz) {
            if (!pH || !e || hw <= 0 || hh <= 0) return;
            const char* pUrl = getRefPtr(e->props, "url");
            const char* pAct = getRefPtr(e->props, "action");
            const char* pId = getRefPtr(e->props, "id");
            const char* pCur = getRefPtr(e->props, "cursor");
            bool hasUrl = (pUrl[0] != '\0');
            bool hasAct = (pAct[0] != '\0');
            bool hasLuaClick = (pId && pId[0] != '\0' && Bindings::g_clicks.find(pId) != Bindings::g_clicks.end());
            bool isPointer = fast_streq(pCur, "pointer");
            bool hasStylesState = (e->props.hover.size() > 0 || e->props.active.size() > 0);
            if (hasUrl || hasAct || hasLuaClick || isPointer || hasStylesState) {
                Hit h;
                h.r = { hx, hy, hx + hw, hy + hh };
                LumeString u = hasUrl ? pUrl : pAct;
                if (!u.empty()) h.url = resolveUrl(u, g_curUrl);
                h.action = pAct;
                h.elemId = pId ? pId : "";
                h.targetElem = e.get();
                h.isBtn = true;
                h.zIndex = hz;
                pH->push_back(h);
            }
        }
        int estH(const LumeSharedPtr<HTP::Elem>& e) {
            if (!e) return 0;
            int* cached = get_est(e.get());
            if (cached) return *cached;
            int res = 20;
            switch (e->type) {
            case HTP::EType::TEXT: case HTP::EType::ITEM:
                res = e->props.getInt("size", 16) + 8;
                break;
            case HTP::EType::LINK:
                res = e->props.getInt("size", 16) + 8;
                break;
            case HTP::EType::BUTTON:
                res = e->props.getInt("height", 35) + 8;
                break;
            case HTP::EType::INPUT_FIELD:
                res = e->props.getInt("height", 28) + 8;
                break;
            case HTP::EType::DIVIDER:
                res = e->props.getInt("margin", 10) * 2 + e->props.getInt("thickness", 1);
                break;
            case HTP::EType::IMAGE:
                res = e->props.getInt("height", 100) + 8;
                break;
            case HTP::EType::BR:
                res = e->props.getInt("size", 16);
                break;
            case HTP::EType::CANVAS: case HTP::EType::GL_CANVAS:
                res = e->props.getInt("height", 200) + 8;
                break;
            case HTP::EType::SCRIPT:
            case HTP::EType::STYLE:
                res = 0;
                break;
            case HTP::EType::BLOCK: case HTP::EType::COLUMN: {
                int h = e->props.getInt("padding", 10) * 2 + e->props.getInt("margin", 5) * 2;
                for (auto& c : e->children) h += estH(c);
                res = h;
                break;
            }
            case HTP::EType::ROW: {
                int m = 0;
                for (auto& c : e->children) m = lume_max(m, estH(c));
                res = m + e->props.getInt("margin", 5) * 2;
                break;
            }
            case HTP::EType::LIST: {
                int h = 0;
                for (auto& c : e->children) h += estH(c);
                res = h;
                break;
            }
            case HTP::EType::LINE:
                res = e->props.getInt("height", 80) + e->props.getInt("margin", 5) * 2;
                break;
            case HTP::EType::SHAPE:
                res = e->props.getInt("height", 100) + e->props.getInt("margin", 5) * 2;
                break;
            case HTP::EType::SLIDER:
                res = e->props.getInt("height", 24) + e->props.getInt("margin", 4) * 2;
                break;
            case HTP::EType::TOGGLE:
                res = e->props.getInt("height", 24) + e->props.getInt("margin", 4) * 2;
                break;
            case HTP::EType::PARTICLES:
                res = e->props.getInt("height", 150);
                break;
            case HTP::EType::SHADER:
                res = e->props.getBool("floating", false) ? 0 : (e->props.getInt("height", 200) + e->props.getInt("margin", 0) * 2);
                break;
            case HTP::EType::UNKNOWN: {
                auto it = Plugins::g_customTags.find(e->tag);
                if (it != Plugins::g_customTags.end() && it->second.estimate_height) {
                    res = it->second.estimate_height((HTP_NodeHandle)e.get());
                }
                break;
            }
            default:
                break;
            }
            set_est(e.get(), res);
            return res;
        }
        int estW(const LumeSharedPtr<HTP::Elem>& e, int mw) {
            if (!e) return mw;
            int w = e->props.getDimension("width", mw, 0);
            if (w > 0) return w;
            switch (e->type) {
            case HTP::EType::BUTTON:
                return 120;
            case HTP::EType::INPUT_FIELD:
                return 250;
            case HTP::EType::IMAGE:
                return 100;
            case HTP::EType::CANVAS: case HTP::EType::GL_CANVAS:
                return 400;
            case HTP::EType::ROW: {
                int rowW = 0, gap = e->props.getInt("gap", 10), nc = 0;
                for (auto& c : e->children) {
                    rowW += estW(c, mw);
                    nc++;
                }
                if (nc > 1) rowW += gap * (nc - 1);
                return rowW + e->props.getInt("margin", 5) * 2 + e->props.getInt("padding", 0) * 2;
            }
            case HTP::EType::COLUMN: {
                int maxW = 0;
                for (auto& c : e->children) {
                    int cw = estW(c, mw);
                    if (cw > maxW) maxW = cw;
                }
                return maxW + e->props.getInt("padding", 5) * 2;
            }
            case HTP::EType::BLOCK: {
                int maxW = 0;
                for (auto& c : e->children) {
                    int cw = estW(c, mw);
                    if (cw > maxW) maxW = cw;
                }
                return maxW + e->props.getInt("padding", 10) * 2 + e->props.getInt("margin", 5) * 2;
            }
            case HTP::EType::LINE:
                return mw;
            case HTP::EType::SHAPE:
                return e->props.getDimension("width", mw, 100);
            case HTP::EType::SLIDER:
                return e->props.getDimension("width", mw, 200);
            case HTP::EType::TOGGLE:
                return 48;
            case HTP::EType::PARTICLES:
                return mw;
            case HTP::EType::UNKNOWN: {
                auto it = Plugins::g_customTags.find(e->tag);
                if (it != Plugins::g_customTags.end() && it->second.estimate_width) {
                    return it->second.estimate_width((HTP_NodeHandle)e.get(), mw);
                }
                return mw;
            }
            default: return mw;
            }
        }
        void draw(HDC refDC, const LumeSharedPtr<HTP::Elem>& e, int x, int y, int mw, const LumeString& parentAlign = "") {
            if (!e) return;
            const char* pAlign = getRefPtr(e->props, "align");
            LumeString currentAlign = (pAlign[0] == '\0') ? parentAlign : pAlign;
            switch (e->type) {
            case HTP::EType::PAGE: {
                int cy = y;
                for (auto& c : e->children) {
                    draw(refDC, c, x, cy, mw);
                    cy = curY;
                }
                break;
            }
            case HTP::EType::SCRIPT:
            case HTP::EType::STYLE:
                curY = y;
                break;
            case HTP::EType::ROW: {
                int mar = e->props.getInt("margin", 0), pad = e->props.getInt("padding", 0), gap = e->props.getInt("gap", 6);
                int nc = 0, fw = 0, fc = 0;
                int totalContentWidth = 0;
                for (auto& c : e->children) {
                    nc++;
                    int w = c->props.getInt("width", 0);
                    if (w > 0) {
                        fw += w;
                        totalContentWidth += w;
                    }
                    else {
                        fc++;
                    }
                }
                int totalGaps = (nc > 1) ? gap * (nc - 1) : 0;
                totalContentWidth += totalGaps;
                int avail = mw - mar * 2 - pad * 2;
                if (avail < 1) avail = 1;
                int flexW = 0;
                if (fc > 0 && avail > (fw + totalGaps)) {
                    flexW = (avail - fw - totalGaps) / fc;
                }
                if (flexW < 10 && fc > 0) flexW = 10;
                int cx = x + mar + pad;
                if (fc == 0) {
                    if (currentAlign == "center" && totalContentWidth < avail) {
                        cx = x + mar + pad + (avail - totalContentWidth) / 2;
                    }
                    else if (currentAlign == "right" && totalContentWidth < avail) {
                        cx = x + mar + pad + (avail - totalContentWidth);
                    }
                }
                int ry = y + mar, maxH = 0;
                for (auto& c : e->children) {
                    int cw = c->props.getInt("width", 0);
                    if (cw == 0) cw = (flexW > 0) ? flexW : estW(c, 100);
                    int sv = curY;
                    curY = ry;
                    draw(refDC, c, cx, ry, cw, "left");
                    int ch = curY - ry;
                    if (ch > maxH) maxH = ch;
                    cx += cw + gap;
                    curY = sv;
                }
                curY = ry + maxH + mar;
                break;
            }
            case HTP::EType::COLUMN: {
                int pad = e->props.getInt("padding", 5), rad = e->props.getInt("border-radius", 4), z = e->props.getInt("z-index", 0);
                const char* pBg = getRefPtr(e->props, "background");
                int heightIdx = (int)blockHeights.size();
                blockHeights.push_back(0);
                int startY = y;
                size_t colCmdIdx = (size_t)-1;
                if (pBg[0] != '\0') {
                    colCmdIdx = renderQueue.size();
                    RenderCmd cmd;
                    cmd.type = CMD_ROUND_RECT;
                    cmd.zIndex = z;
                    cmd.top = startY;
                    cmd.bottom = startY;
                    cmd.x = x;
                    cmd.y = startY;
                    cmd.w = mw;
                    cmd.col1 = HTP::Color::fromHex(pBg);
                    cmd.param1 = heightIdx;
                    cmd.param2 = rad;
                    cmd.floatParam = (float)e->props.getInt("shadow", 0);
                    cmd.elem = e;
                    renderQueue.push_back(cmd);
                }
                curY = y + pad;
                for (auto& c : e->children) {
                    int cmw = mw - pad * 2;
                    if (cmw < 1) cmw = 1;
                    int cx = x + pad, cwToPass = cmw;
                    if (c->type != HTP::EType::BLOCK && c->type != HTP::EType::ROW) {
                        int ew = estW(c, cmw);
                        if (ew < cmw) {
                            if (currentAlign == "center") {
                                cx += (cmw - ew) / 2;
                                cwToPass = ew;
                            }
                            else if (currentAlign == "right") {
                                cx += (cmw - ew);
                                cwToPass = ew;
                            }
                        }
                    }
                    draw(refDC, c, cx, curY, cwToPass, currentAlign);
                }
                blockHeights[heightIdx] = (curY - y) + pad;
                if (colCmdIdx != (size_t)-1) {
                    renderQueue[colCmdIdx].bottom = startY + blockHeights[heightIdx];
                }
                registerHit(e, x, startY, mw, blockHeights[heightIdx], z);
                curY += pad;
                break;
            }
            case HTP::EType::BLOCK: {
                int pad = e->props.getInt("padding", 10), mar = e->props.getInt("margin", 5);
                int rad = e->props.getInt("border-radius", 0);
                int z = e->props.getInt("z-index", 0);
                int bw = e->props.getInt("border-width", 0);
                int targetW = e->props.getDimension("width", mw - mar * 2, 0);
                int blockW = (targetW > 0) ? targetW : (mw - mar * 2);
                if (blockW > mw - mar * 2) blockW = mw - mar * 2;
                int blockX = x + mar;
                if (currentAlign == "center" && blockW < (mw - mar * 2)) {
                    blockX = x + mar + (mw - mar * 2 - blockW) / 2;
                }
                else if (currentAlign == "right" && blockW < (mw - mar * 2)) {
                    blockX = x + mw - mar - blockW;
                }
                const char* pBg = getRefPtr(e->props, "background");
                const char* pGrad = getRefPtr(e->props, "gradient");
                bool hasBg = (pBg[0] != '\0' || pGrad[0] != '\0' || bw > 0);
                int heightIdx = (int)blockHeights.size();
                blockHeights.push_back(0);
                int startY = y + mar;
                size_t blkCmdIdx = (size_t)-1;
                if (hasBg) {
                    blkCmdIdx = renderQueue.size();
                    RenderCmd cmd;
                    cmd.type = CMD_ROUND_RECT;
                    cmd.zIndex = z;
                    cmd.top = startY;
                    cmd.bottom = startY;
                    cmd.x = blockX;
                    cmd.y = startY;
                    cmd.w = blockW;
                    cmd.col1 = (pBg[0] != '\0') ? HTP::Color::fromHex(pBg) : HTP::Color{ 0, 0, 0, 0 };
                    cmd.param1 = heightIdx;
                    cmd.param2 = rad;
                    cmd.floatParam = (float)e->props.getInt("shadow", 0);
                    cmd.elem = e;
                    renderQueue.push_back(cmd);
                }
                curY = startY + pad + bw;
                int innerW = blockW - (pad + bw) * 2;
                if (innerW < 1) innerW = 1;
                for (auto& c : e->children) {
                    int cx = blockX + pad + bw, cwToPass = innerW;
                    if (currentAlign == "center") {
                        int ew = estW(c, innerW);
                        if (ew < innerW) {
                            cx += (innerW - ew) / 2; cwToPass = ew;
                        }
                    }
                    else if (currentAlign == "right") {
                        int ew = estW(c, innerW);
                        if (ew < innerW) {
                            cx += (innerW - ew); cwToPass = ew;
                        }
                    }
                    draw(refDC, c, cx, curY, cwToPass, currentAlign);
                }
                blockHeights[heightIdx] = (curY - startY) + pad + bw;
                if (blkCmdIdx != (size_t)-1) {
                    renderQueue[blkCmdIdx].bottom = startY + blockHeights[heightIdx];
                }
                registerHit(e, blockX, startY, blockW, blockHeights[heightIdx], z);
                const char* checkBlockId = e->props.get("id");
                if (pH && (e->props.hover.size() > 0 || e->props.active.size() > 0 || (checkBlockId && checkBlockId[0] != '\0'))) {
                    const char* curBlockId = e->props.get("id");
                    if (!curBlockId || !curBlockId[0]) {
                        static int s_blkGen = 5000;
                        LumeString bId = "_blk_" + lume_to_string(s_blkGen++);
                        e->props.set("id", bId);
                        curBlockId = e->props.get("id");
                    }
                    Hit h;
                    h.r = { x + mar, startY, x + mar + (mw - mar * 2), startY + blockHeights[heightIdx] };
                    h.elemId = curBlockId;
                    h.zIndex = z;
                    pH->push_back(h);
                }
                curY += pad + mar;
                break;
            }
            case HTP::EType::TEXT: {
                const char* pId = getRefPtr(e->props, "id");
                const char* pCt = getRefPtr(e->props, "content");
                if (pId[0] != '\0') {
                    auto i = Bindings::g_texts.find(pId);
                    if (i != Bindings::g_texts.end()) pCt = i->second.c_str();
                    else {
                        Bindings::g_texts[pId] = pCt;
                        pCt = Bindings::g_texts[pId].c_str();
                    }
                }
                int sz = e->props.getInt("size", 16);
                auto col = e->props.getColor("color", {255, 255, 255});
                const char* pGrad = getRefPtr(e->props, "gradient");
                int offset_y = 0; float shimmer = 0.0f;
                if (pId[0] != '\0') {
                    auto oi = Bindings::g_offsets_y.find(pId);
                    if (oi != Bindings::g_offsets_y.end()) offset_y = oi->second;
                    auto si = Bindings::g_shimmer_offsets.find(pId);
                    if (si != Bindings::g_shimmer_offsets.end()) shimmer = si->second;
                }
                int z = e->props.getInt("z-index", 0);
                const char* pFontName = getRefPtr(e->props, "font");
                HFONT f = FontCache::get(sz, e->props.getBool("bold"), e->props.getBool("italic"), (pFontName[0] == '\0') ? "Segoe UI" : pFontName);
                int drawY = y + offset_y;
                int th = 0;
                UINT dtFormat = DT_WORDBREAK;
                dtFormat |= DT_EDITCONTROL;
                if (currentAlign == "center") dtFormat |= DT_CENTER;
                else if (currentAlign == "right") dtFormat |= DT_RIGHT;
                uint64_t mKey = hashText(pCt, mw, f);
                int* tIt = get_th(mKey);
                if (tIt) {
                    th = *tIt;
                }
                else {
                    auto of = SelectObject(refDC, f);
                    RECT rcCalc = {x, 0, x + mw, 10000};
                    DrawTextU(refDC, pCt, -1, &rcCalc, dtFormat | DT_CALCRECT);
                    th = rcCalc.bottom - rcCalc.top;
                    SelectObject(refDC, of);
                    set_th(mKey, th);
                }
                int textBottom = drawY + ((pGrad[0] == '\0') ? th : sz) + 4;
                RenderCmd cmd;
                cmd.type = CMD_TEXT;
                cmd.zIndex = z;
                cmd.top = drawY; cmd.bottom = textBottom;
                cmd.x = x; cmd.y = drawY; cmd.w = mw; cmd.h = th;
                cmd.fontSize = sz;
                cmd.col1 = col;
                cmd.font = f;
                cmd.text = pCt;
                cmd.param1 = (int)dtFormat;
                cmd.param2 = (pGrad[0] != '\0') ? 1 : 0;
                if (cmd.param2) cmd.col2 = HTP::Color::fromHex(pGrad);
                cmd.floatParam = shimmer;
                cmd.elem = e;
                renderQueue.push_back(cmd);
                registerHit(e, x, drawY, mw, th, z);
                curY = y + ((pGrad[0] == '\0') ? th : sz) + 4;
                break;
            }
            case HTP::EType::LINK: {
                const char* pCt = getRefPtr(e->props, "content");
                if (pCt[0] == '\0') pCt = "[link]";
                int sz = e->props.getInt("size", 16);
                auto col = e->props.getColor("color", {10, 189, 227});
                int z = e->props.getInt("z-index", 0);
                HFONT f = FontCache::get(sz);
                int th = 0;
                uint64_t mKey = hashText(pCt, mw, f);
                int* tIt = get_th(mKey);
                if (tIt) {
                    th = *tIt;
                }
                else {
                    auto of = SelectObject(refDC, f);
                    RECT rcCalc = { x, 0, x + mw, 10000 };
                    DrawTextU(refDC, pCt, -1, &rcCalc, DT_WORDBREAK | DT_CALCRECT);
                    th = rcCalc.bottom - rcCalc.top;
                    SelectObject(refDC, of);
                    set_th(mKey, th);
                }
                int drawY = y;
                LumeString url = resolveUrl(getRefPtr(e->props, "url"), g_curUrl);
                RenderCmd cmd;
                cmd.type = CMD_LINK;
                cmd.zIndex = z;
                cmd.top = drawY;
                cmd.bottom = drawY + th + 6;
                cmd.x = x;
                cmd.y = drawY;
                cmd.w = mw;
                cmd.h = th;
                cmd.fontSize = sz;
                cmd.font = f;
                cmd.col1 = col;
                cmd.text = pCt;
                cmd.param1 = DT_WORDBREAK;
                renderQueue.push_back(cmd);
                if (pH) {
                    Hit h;
                    h.r = { x, drawY, x + mw, drawY + th };
                    h.url = url;
                    h.targetElem = e.get();
                    h.isExternal = e->props.getBool("external", false);
                    h.zIndex = z;
                    pH->push_back(h);
                }
                curY = y + th + 6;
                break;
            }
            case HTP::EType::BUTTON: {
                int bw = e->props.getDimension("width", mw, 120);
                int bh = e->props.getInt("height", 35);
                int by = y;
                const char* pId = getRefPtr(e->props, "id"), * pCt = getRefPtr(e->props, "content");
                if (pCt[0] == '\0') pCt = "Button";
                const char* pAct = getRefPtr(e->props, "action");
                const char* pOnClick = getRefPtr(e->props, "on_click");
                const char* pUrl = getRefPtr(e->props, "url");
                LumeString finalAction = (pOnClick[0] != '\0') ? pOnClick : pAct;
                LumeString url = (pUrl[0] == '\0' && (pAct[0] != '\0' && finalAction.find(':') == LumeString::npos)) ? pAct : pUrl;
                if (!url.empty()) url = resolveUrl(url, g_curUrl);
                int sz = e->props.getInt("size", 14), rad = e->props.getInt("border-radius", 6), z = e->props.getInt("z-index", 0);
                auto bg = e->props.getColor("background", {233, 69, 96});
                auto col = e->props.getColor("color", {255, 255, 255});
                int offset_y = e->props.getInt("offset-y", 0);
                by += offset_y;
                RenderCmd cmd;
                cmd.type = CMD_BUTTON;
                cmd.zIndex = z;
                cmd.top = by; cmd.bottom = by + bh + 8;
                cmd.x = x; cmd.y = by; cmd.w = bw; cmd.h = bh;
                cmd.fontSize = sz;
                cmd.col1 = bg; cmd.col2 = col;
                cmd.param1 = rad;
                cmd.floatParam = (float)e->props.getInt("shadow", 0);
                cmd.font = FontCache::get(sz, true);
                cmd.text = pCt;
                cmd.elem = e;
                renderQueue.push_back(cmd);
                if (pH) {
                    Hit h; h.r = {x, by, x + bw, by + bh};
                    h.url = url;
                    h.action = finalAction;
                    h.elemId = e->props.get("id");
                    h.targetElem = e.get();
                    h.isExternal = e->props.getBool("external", false);
                    h.isBtn = true; h.zIndex = z;
                    pH->push_back(h);
                }
                curY = y + bh + 8;
                break;
            }
            case HTP::EType::INPUT_FIELD: {
                bool isMulti = e->props.getBool("multiline", false);
                int ih = e->props.getInt("height", isMulti ? 80 : 28);
                int iy = y;
                int iw = e->props.getDimension("width", mw, 250);
                int z = e->props.getInt("z-index", 0);
                const char* pId = getRefPtr(e->props, "id"), * pPh = getRefPtr(e->props, "placeholder");
                LumeString id = (pId[0] == '\0') ? ("inp_" + lume_to_string(y)) : pId;
                auto& inp = Bindings::g_inputs[id];
                if (inp.placeholder.empty() && pPh[0] != '\0') inp.placeholder = pPh;
                inp.x = x;
                inp.y = iy;
                inp.w = iw;
                inp.h = ih;
                inp.multiline = isMulti;
                RenderCmd cmd;
                cmd.type = CMD_INPUT;
                cmd.zIndex = z;
                cmd.top = iy;
                cmd.bottom = iy + ih + 8;
                cmd.x = x;
                cmd.y = iy;
                cmd.w = iw;
                cmd.h = ih;
                cmd.text = id;
                cmd.param1 = isMulti ? 1 : 0;
                renderQueue.push_back(cmd);
                if (pH) {
                    Hit h; h.r = {x, iy, x + iw, iy + ih};
                    h.elemId = id; h.isInput = true; h.zIndex = z;
                    pH->push_back(h);
                }
                curY = y + ih + 8;
                break;
            }
            case HTP::EType::GL_CANVAS: {
                int ch = e->props.getInt("height", 200);
                int cw = e->props.getDimension("width", mw, 400);
                int cy = y, z = e->props.getInt("z-index", 0);
                const char* pId = getRefPtr(e->props, "id");
                LumeString id = (pId[0] == '\0') ? ("glcv_" + lume_to_string(y)) : pId;
                auto bdr = e->props.getColor("border-color", {80, 80, 100});
                bool autoCapture = e->props.getBool("capture", true);
                RenderCmd cmd;
                cmd.type = CMD_GL_CANVAS;
                cmd.zIndex = z;
                cmd.top = cy; cmd.bottom = cy + ch + 8;
                cmd.x = x;
                cmd.y = cy;
                cmd.w = cw;
                cmd.h = ch;
                cmd.col1 = bdr;
                cmd.text = id;
                renderQueue.push_back(cmd);
                glCanvases.push_back({id, x, cy, cw, ch});
                if (pH) {
                    Hit h; h.r = {x, cy, x + cw, cy + ch};
                    h.isGLCanvas = true; h.canvasId = id;
                    h.canvasW = cw; h.canvasH = ch; h.zIndex = z;
                    h.autoCapture = autoCapture;
                    pH->push_back(h);
                }
                GLCanvas::ensure(id, cw, ch);
                curY = y + ch + 8;
                break;
            }
            case HTP::EType::DIVIDER: {
                int t = e->props.getInt("thickness", 1), m = e->props.getInt("margin", 10), drawY = y + m, z = e->props.getInt("z-index", 0);
                auto col = e->props.getColor("color", {60, 60, 80});
                RenderCmd cmd;
                cmd.type = CMD_DIVIDER;
                cmd.zIndex = z;
                cmd.top = drawY;
                cmd.bottom = drawY + t + m * 2;
                cmd.x = x;
                cmd.y = drawY;
                cmd.w = mw;
                cmd.param1 = t;
                cmd.col1 = col;
                renderQueue.push_back(cmd);
                curY = y + m * 2 + t;
                break;
            }
            case HTP::EType::LINE: {
                int lw = e->props.getDimension("width", mw, mw);
                if (lw <= 0) lw = 100;
                int lh = e->props.getInt("height", 60);
                if (lh <= 0) lh = 10;
                int mar = e->props.getInt("margin", 5);
                int thick = e->props.getInt("thickness", 2);
                int z = e->props.getInt("z-index", 0);
                int step = e->props.getInt("step", 1);
                if (step < 1) step = 1;
                bool floating = e->props.getBool("floating", false);
                int offX = e->props.getInt("offset-x", 0);
                int offY = e->props.getInt("offset-y", 0);
                auto col = e->props.getColor("color", {0, 240, 255});
                const char* formula = getRefPtr(e->props, "formula");
                const char* polar = getRefPtr(e->props, "polar");
                const char* paramX = getRefPtr(e->props, "param-x");
                const char* paramY = getRefPtr(e->props, "param-y");
                const char* waveType = getRefPtr(e->props, "wave");
                const char* mode = getRefPtr(e->props, "mode");
                float amp = (float)e->props.getInt("amplitude", lh / 3);
                float freq = (float)e->props.getInt("freq-scale", 5) * 0.01f;
                float phase = (float)e->props.getInt("phase", 0) * 0.1f;
                int drawX = x + offX;
                int drawY = y + mar + offY;
                int originY = e->props.getInt("origin-y", lh / 2);
                int centerX = drawX + lw / 2;
                int centerY = drawY + lh / 2;
                RenderCmd cmd;
                cmd.type = CMD_LINE_GRAPH;
                cmd.zIndex = z;
                cmd.top = drawY - (int)amp;
                cmd.bottom = drawY + lh + (int)amp + mar;
                cmd.x = drawX;
                cmd.y = drawY;
                cmd.w = lw;
                cmd.h = lh;
                cmd.col1 = col;
                cmd.param1 = thick;
                if (polar[0] != '\0') {
                    float tMax = 6.2831853f;
                    int rotations = e->props.getInt("rotations", 1);
                    if (rotations > 1) tMax *= rotations;
                    float tStep = 0.015f * (float)step;
                    cmd.points.reserve((size_t)(tMax / tStep) + 10);
                    for (float t = 0.0f; t <= tMax + tStep; t += tStep) {
                        double r = MathParser::evaluate(polar, (double)t);
                        int px = centerX + (int)(r * ::cos((double)t));
                        int py = centerY - (int)(r * ::sin((double)t));
                        cmd.points.push_back({px, py});
                    }
                }
                else if (paramX[0] != '\0' && paramY[0] != '\0') {
                    float tMax = 6.2831853f * (float)e->props.getInt("rotations", 1);
                    float tStep = 0.02f * (float)step;
                    cmd.points.reserve((size_t)(tMax / tStep) + 10);
                    for (float t = 0.0f; t <= tMax + tStep; t += tStep) {
                        double rx = MathParser::evaluate(paramX, (double)t);
                        double ry = MathParser::evaluate(paramY, (double)t);
                        cmd.points.push_back({centerX + (int)rx, centerY - (int)ry});
                    }
                }
                else if (fast_streq(mode, "box")) {
                    cmd.points.reserve((lw / step) * 2 + (lh / step) * 2 + 10);
                    for (int px = 0; px <= lw; px += step) {
                        float damp = ::sin((float)px / (float)lw * 3.14159265f);
                        int sy = drawY - (int)(::sin(px * freq + phase) * (amp * damp));
                        cmd.points.push_back({drawX + px, sy});
                    }
                    for (int py = 0; py <= lh; py += step) {
                        float damp = ::sin((float)py / (float)lh * 3.14159265f);
                        int sx = drawX + lw + (int)(::sin(py * freq + phase) * (amp * damp));
                        cmd.points.push_back({sx, drawY + py});
                    }
                    for (int px = lw; px >= 0; px -= step) {
                        float damp = ::sin((float)px / (float)lw * 3.14159265f);
                        int sy = drawY + lh + (int)(::sin(px * freq + phase) * (amp * damp));
                        cmd.points.push_back({drawX + px, sy});
                    }
                    for (int py = lh; py >= 0; py -= step) {
                        float damp = ::sin((float)py / (float)lh * 3.14159265f);
                        int sx = drawX - (int)(::sin(py * freq + phase) * (amp * damp));
                        cmd.points.push_back({sx, drawY + py});
                    }
                }
                else {
                    cmd.points.reserve((lw / step) + 4);
                    if (waveType[0] != '\0') {
                        int periodPx = (int)(6.2831853f / (freq > 0.0001f ? freq : 0.05f));
                        if (periodPx < 4) periodPx = 4;
                        for (int px = 0; px <= lw; px += step) {
                            float yVal = 0.0f;
                            float angle = px * freq + phase;
                            if (fast_streq(waveType, "sin")) yVal = ::sin(angle) * amp;
                            else if (fast_streq(waveType, "cos")) yVal = ::cos(angle) * amp;
                            else if (fast_streq(waveType, "saw")) {
                                int modX = (px + (int)(phase * 20.0f)) % periodPx;
                                if (modX < 0) modX += periodPx;
                                yVal = (((float)modX / (float)periodPx) * 2.0f - 1.0f) * amp;
                            }
                            else if (fast_streq(waveType, "square")) yVal = (::sin(angle) >= 0.0f ? amp : -amp);
                            cmd.points.push_back({drawX + px, drawY + originY - (int)yVal});
                        }
                    }
                    else if (formula[0] != '\0') {
                        for (int px = 0; px <= lw; px += step) {
                            double yVal = MathParser::evaluate(formula, (double)px);
                            if (yVal > 20000.0) yVal = 20000.0;
                            else if (yVal < -20000.0) yVal = -20000.0;
                            cmd.points.push_back({drawX + px, drawY + originY - (int)yVal});
                        }
                    }
                }
                renderQueue.push_back(static_cast<RenderCmd&&>(cmd));
                registerHit(e, drawX, drawY, lw, lh, z);
                if (!floating) curY = drawY + lh + mar;
                break;
            }
            case HTP::EType::ITEM: {
                const char* pCt = getRefPtr(e->props, "content");
                int sz = e->props.getInt("size", 14), by = y + sz / 2 - 2, z = e->props.getInt("z-index", 0), drawY = y;
                HFONT f = FontCache::get(sz); int th = 0;
                uint64_t mKey = hashText(pCt, mw, f);
                int* tIt = get_th(mKey);
                if (tIt) th = *tIt;
                else {
                    auto of = SelectObject(refDC, f);
                    RECT rcCalc = {x, 0, x + mw, 200};
                    DrawTextU(refDC, pCt, -1, &rcCalc, DT_WORDBREAK | DT_CALCRECT);
                    th = rcCalc.bottom - rcCalc.top;
                    SelectObject(refDC, of);
                    set_th(mKey, th);
                }
                auto col = e->props.getColor("color", {200, 200, 200});
                RenderCmd cmd;
                cmd.type = CMD_ITEM;
                cmd.zIndex = z;
                cmd.top = drawY; cmd.bottom = drawY + th + 4;
                cmd.x = x; cmd.y = drawY; cmd.w = mw; cmd.h = th;
                cmd.col1 = col;
                cmd.param1 = by;
                cmd.font = f;
                cmd.text = pCt;
                renderQueue.push_back(cmd);
                curY = y + th + 4;
                break;
            }
            case HTP::EType::LIST: {
                int cy = y;
                for (auto& c : e->children) {
                    draw(refDC, c, x + 20, cy, mw - 20);
                    cy = curY;
                }
                break;
            }
            case HTP::EType::BR:
                curY = y + e->props.getInt("size", 16);
                break;
            case HTP::EType::SHAPE: {
                int sw = e->props.getDimension("width", mw, 100);
                int sh = e->props.getInt("height", 100);
                int mar = e->props.getInt("margin", 5);
                int bWidth = e->props.getInt("border-width", 0);
                int z = e->props.getInt("z-index", 0);
                int step = e->props.getInt("step", 2);
                if (step < 1) step = 1;
                auto bgCol = e->props.getColor("background", {59, 130, 246});
                auto bdrCol = e->props.getColor("border-color", {255, 255, 255});
                const char* polar = getRefPtr(e->props, "polar");
                int sides = e->props.getInt("sides", 0);
                int drawX = x;
                int drawY = y + mar;
                int cx = drawX + sw / 2;
                int cy = drawY + sh / 2;
                int radius = sw < sh ? sw / 2 - bWidth - 2 : sh / 2 - bWidth - 2;
                RenderCmd cmd;
                cmd.type = CMD_SHAPE;
                cmd.zIndex = z;
                cmd.top = drawY; cmd.bottom = drawY + sh + mar;
                cmd.x = drawX; cmd.y = drawY; cmd.w = sw; cmd.h = sh;
                cmd.col1 = bgCol;
                cmd.col2 = bdrCol;
                cmd.param1 = bWidth;
                if (polar[0] != '\0') {
                    float tMax = 6.2831853f * (float)e->props.getInt("rotations", 1);
                    float tStep = 0.02f * (float)step;
                    for (float t = 0.0f; t <= tMax + tStep; t += tStep) {
                        double r = MathParser::evaluate(polar, (double)t);
                        int px = cx + (int)(r * ::cos((double)t));
                        int py = cy - (int)(r * ::sin((double)t));
                        cmd.points.push_back({px, py});
                    }
                }
                else if (sides >= 3) {
                    float stepAngle = 6.2831853f / (float)sides;
                    float rot = (float)e->props.getInt("rotate", 0) * 0.01745329f;
                    for (int i = 0; i <= sides; i++) {
                        float a = (float)i * stepAngle + rot;
                        int px = cx + (int)(::cos((double)a) * (double)radius);
                        int py = cy + (int)(::sin((double)a) * (double)radius);
                        cmd.points.push_back({px, py});
                    }
                }
                renderQueue.push_back(static_cast<RenderCmd&&>(cmd));
                registerHit(e, drawX, drawY, sw, sh, z);
                curY = drawY + sh + mar;
                break;
            }
            case HTP::EType::SLIDER: {
                int sw = e->props.getDimension("width", mw, 200);
                int sh = 24;
                int mar = e->props.getInt("margin", 4);
                int z = e->props.getInt("z-index", 0);
                const char* pId = getRefPtr(e->props, "id");
                LumeString id = (pId[0] != '\0') ? pId : ("slider_" + lume_to_string(y));
                auto& sl = Bindings::g_sliders[id];
                sl.x = x; sl.y = y + mar; sl.w = sw; sl.h = sh;
                if (sl.maxVal == 0.0f) {
                    sl.minVal = (float)e->props.getInt("min", 0);
                    sl.maxVal = (float)e->props.getInt("max", 100);
                    sl.val = (float)e->props.getInt("value", (int)sl.minVal);
                }
                RenderCmd cmd;
                cmd.type = CMD_SLIDER;
                cmd.zIndex = z;
                cmd.top = sl.y; cmd.bottom = sl.y + sh + mar;
                cmd.x = sl.x; cmd.y = sl.y; cmd.w = sw; cmd.h = sh;
                cmd.col1 = e->props.getColor("color", {56, 189, 248});
                cmd.col2 = e->props.getColor("track-bg", {39, 39, 42});
                cmd.text = id;
                renderQueue.push_back(cmd);
                if (pH) {
                    Hit h; h.r = {sl.x, sl.y, sl.x + sw, sl.y + sh};
                    h.elemId = id; h.action = "slider"; h.zIndex = z;
                    pH->push_back(h);
                }
                curY = sl.y + sh + mar;
                break;
            }
            case HTP::EType::TOGGLE: {
                int tw = 44, th = 24;
                int mar = e->props.getInt("margin", 4);
                int z = e->props.getInt("z-index", 0);
                const char* pId = getRefPtr(e->props, "id");
                LumeString id = (pId[0] != '\0') ? pId : ("toggle_" + lume_to_string(y));
                if (Bindings::g_toggles.find(id) == Bindings::g_toggles.end()) {
                    Bindings::g_toggles[id] = e->props.getBool("state", false);
                }
                RenderCmd cmd;
                cmd.type = CMD_TOGGLE;
                cmd.zIndex = z;
                cmd.top = y + mar; cmd.bottom = y + mar + th + mar;
                cmd.x = x; cmd.y = y + mar; cmd.w = tw; cmd.h = th;
                cmd.col1 = e->props.getColor("color", {16, 185, 129});
                cmd.col2 = e->props.getColor("bg", {39, 39, 42});
                cmd.text = id;
                renderQueue.push_back(cmd);
                if (pH) {
                    Hit h; h.r = {x, y + mar, x + tw, y + mar + th};
                    h.elemId = id; h.action = "toggle"; h.zIndex = z;
                    pH->push_back(h);
                }
                curY = y + mar + th + mar;
                break;
            }
            case HTP::EType::PARTICLES: {
                hasParticles = true;
                int pw = mw;
                int ph = e->props.getInt("height", 180);
                int z = e->props.getInt("z-index", 0);
                const char* pId = getRefPtr(e->props, "id");
                LumeString id = (pId[0] != '\0') ? pId : ("parts_" + lume_to_string(y));
                RenderCmd cmd;
                cmd.type = CMD_PARTICLES;
                cmd.zIndex = z;
                cmd.top = y; cmd.bottom = y + ph;
                cmd.x = x; cmd.y = y; cmd.w = pw; cmd.h = ph;
                cmd.elem = e;
                renderQueue.push_back(cmd);
                curY = y + ph;
                break;
            }
            case HTP::EType::IMAGE: {
                int ih = e->props.getInt("height", 100);
                int iw = e->props.getDimension("width", mw, 100);
                int z = e->props.getInt("z-index", 0);
                int drawY = y;
                const char* pSrc = getRefPtr(e->props, "src");
                const char* pAlt = getRefPtr(e->props, "alt");
                if (pAlt[0] == '\0') pAlt = "[image]";
                auto bdr = e->props.getColor("border-color", {80, 80, 100});
                auto imgSp = (pSrc[0] != '\0') ? ImageCache::get(resolveUrl(pSrc, g_curUrl)) : nullptr;
                RenderCmd cmd;
                cmd.type = CMD_IMAGE;
                cmd.zIndex = z;
                cmd.top = drawY; cmd.bottom = drawY + ih + 8;
                cmd.x = x; cmd.y = drawY; cmd.w = iw; cmd.h = ih;
                cmd.col1 = bdr;
                cmd.img = imgSp;
                cmd.text = pAlt;
                cmd.elem = e;
                renderQueue.push_back(cmd);
                registerHit(e, x, drawY, iw, ih, z);
                curY = y + ih + 8;
                break;
            }
            case HTP::EType::SHADER: {
                hasParticles = true;
                bool isFixed = e->props.getBool("fixed", false);
                int sw = isFixed ? mw : e->props.getDimension("width", mw, mw);
                int sh = isFixed ? 600 : e->props.getDimension("height", 600, 200);
                int mar = isFixed ? 0 : e->props.getInt("margin", 0);
                int rad = isFixed ? 0 : e->props.getInt("border-radius", 0);
                int z = isFixed ? e->props.getInt("z-index", -1) : e->props.getInt("z-index", 0);
                bool floating = isFixed ? true : e->props.getBool("floating", false);
                int offX = e->props.getInt("offset-x", 0);
                int offY = e->props.getInt("offset-y", 0);
                int drawX = isFixed ? 0 : (x + offX);
                int drawY = isFixed ? 0 : (y + mar + offY);
                float opacity = (float)e->props.getInt("opacity", 100) * 0.01f;
                const char* opStr = e->props.get("opacity", nullptr);
                if (opStr && opStr[0] == '0' && opStr[1] == '.') {
                    opacity = (float)MathParser::evaluate(opStr, 0.0);
                }
                RenderCmd cmd;
                cmd.type = CMD_SHADER;
                cmd.zIndex = z;
                cmd.top = drawY;
                cmd.bottom = drawY + sh + mar;
                cmd.x = drawX;
                cmd.y = drawY;
                cmd.w = sw;
                cmd.h = sh;
                cmd.param1 = rad;
                cmd.floatParam = opacity;
                cmd.elem = e;
                renderQueue.push_back(cmd);
                if (!floating) {
                    curY = drawY + sh + mar;
                }
                break;
            }
            case HTP::EType::ICON: {
                int isz = e->props.getInt("size", 18);
                const char* dStr = getRefPtr(e->props, "d");
                if (dStr[0] == '\0') dStr = getRefPtr(e->props, "svg");
                LumeString finalD = dStr;
                size_t dPos = finalD.find("d=\"");
                if (dPos == LumeString::npos) dPos = finalD.find("d='");
                if (dPos != LumeString::npos) {
                    dPos += 3;
                    size_t dEnd = finalD.find(finalD[dPos - 1], dPos);
                    if (dEnd != LumeString::npos) {
                        finalD = finalD.substr(dPos, dEnd - dPos);
                    }
                }
                RenderCmd cmd;
                cmd.type = CMD_ICON;
                cmd.x = x; cmd.y = y; cmd.w = isz; cmd.h = isz;
                cmd.col1 = e->props.getColor("color", { 255, 255, 255 });
                cmd.text = finalD;
                cmd.elem = e;
                renderQueue.push_back(cmd);
                curY = y + isz;
                break;
            }
            case HTP::EType::UNKNOWN: {
                auto it = Plugins::g_customTags.find(e->tag);
                if (it != Plugins::g_customTags.end()) {
                    int z = e->props.getInt("z-index", 0);
                    int eh = estH(e);
                    int ew = estW(e, mw);
                    int drawY = y;
                    if (it->second.render) {
                        RenderCmd cmd;
                        cmd.type = CMD_CUSTOM_TAG;
                        cmd.zIndex = z;
                        cmd.top = drawY;
                        cmd.bottom = drawY + eh;
                        cmd.x = x; cmd.y = drawY; cmd.w = ew; cmd.h = eh;
                        cmd.elem = e;
                        cmd.customHandler = it->second;
                        renderQueue.push_back(cmd);
                    }
                    if (pH && it->second.on_click) {
                        Hit h; h.r = { x, drawY, x + ew, drawY + eh };
                        h.elemId = e->tag;
                        h.customData = e.get();
                        h.canvasId = (const char*)e.get();
                        h.zIndex = z;
                        pH->push_back(h);
                    }
                    curY = y + eh;
                }
                else {
                    int cy = y;
                    for (auto& c : e->children) {
                        draw(refDC, c, x, cy, mw, currentAlign);
                        cy = curY;
                    }
                }
                break;
            }
            default:
                break;
            }
            if (curY > contentH) contentH = curY;
        }
        void executeCmd(HDC dc, const RenderCmd& cmd) {
            switch (cmd.type) {
            case CMD_ROUND_RECT: {
                int actualH = (cmd.param1 >= 0 && cmd.param1 < (int)blockHeights.size())
                    ? blockHeights[cmd.param1] : cmd.h;
                fillRR(dc, cmd.x, cmd.y, cmd.w, actualH, cmd.col1, cmd.param2);
                break;
            }
            case CMD_TEXT: {
                if (cmd.param2) {
                    int drawX = cmd.x;
                    if (cmd.param1 & DT_CENTER || cmd.param1 & DT_RIGHT) {
                        SIZE ts;
                        HFONT of = (HFONT)SelectObject(dc, cmd.font);
                        GetTextExtentPoint32U(dc, cmd.text.c_str(), (int)cmd.text.length(), &ts);
                        SelectObject(dc, of);
                        if (cmd.param1 & DT_CENTER) drawX = cmd.x + (cmd.w - ts.cx) / 2;
                        else if (cmd.param1 & DT_RIGHT) drawX = cmd.x + (cmd.w - ts.cx);
                    }
                    GradientText::draw(dc, cmd.text.c_str(), cmd.font, drawX, cmd.y, cmd.col1, cmd.col2, cmd.floatParam);
                }
                else {
                    HFONT of = (HFONT)SelectObject(dc, cmd.font);
                    SetTextColor(dc, cmd.col1.cr());
                    SetBkMode(dc, TRANSPARENT);
                    RECT rcDraw = {cmd.x, cmd.y, cmd.x + cmd.w, cmd.y + cmd.h};
                    DrawTextU(dc, cmd.text.c_str(), -1, &rcDraw, (UINT)cmd.param1);
                    SelectObject(dc, of);
                }
                break;
            }
            case CMD_LINK: {
                HFONT of = (HFONT)SelectObject(dc, cmd.font);
                SetTextColor(dc, cmd.col1.cr());
                SetBkMode(dc, TRANSPARENT);
                RECT rc = {cmd.x, cmd.y, cmd.x + cmd.w, cmd.y + cmd.h};
                DrawTextU(dc, cmd.text.c_str(), -1, &rc, 0);
                HPEN p = CreatePen(PS_SOLID, 1, cmd.col1.cr());
                HPEN op = (HPEN)SelectObject(dc, p);
                MoveToEx(dc, cmd.x, cmd.y + cmd.h - 1, 0);
                LineTo(dc, cmd.x + cmd.w, cmd.y + cmd.h - 1);
                SelectObject(dc, op);
                DeleteObject(p);
                SelectObject(dc, of);
                break;
            }
            case CMD_BUTTON: {
                fillRR(dc, cmd.x, cmd.y, cmd.w, cmd.h, cmd.col1, cmd.param1);
                HFONT of = (HFONT)SelectObject(dc, cmd.font);
                SetTextColor(dc, cmd.col2.cr());
                SetBkMode(dc, TRANSPARENT);
                RECT rc = {cmd.x, cmd.y, cmd.x + cmd.w, cmd.y + cmd.h};
                DrawTextU(dc, cmd.text.c_str(), -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                SelectObject(dc, of);
                break;
            }
            case CMD_INPUT: {
                bool foc = (Bindings::g_focusId == cmd.text);
                auto& inp = Bindings::g_inputs[cmd.text];
                bool isMulti = (cmd.param1 != 0);
                HBRUSH br = CreateSolidBrush(foc ? RGB(50, 50, 80) : RGB(40, 40, 60));
                HPEN pn = CreatePen(PS_SOLID, foc ? 2 : 1, foc ? RGB(10, 189, 227) : RGB(100, 100, 140));
                auto ob = SelectObject(dc, br);
                auto op = SelectObject(dc, pn);
                RoundRect(dc, cmd.x, cmd.y, cmd.x + cmd.w, cmd.y + cmd.h, 4, 4);
                SelectObject(dc, ob);
                SelectObject(dc, op);
                DeleteObject(br);
                DeleteObject(pn);
                int save = SaveDC(dc);
                IntersectClipRect(dc, cmd.x + 4, cmd.y + 4, cmd.x + cmd.w - 4, cmd.y + cmd.h - 4);
                auto of = SelectObject(dc, FontCache::get(14));
                SetBkMode(dc, TRANSPARENT);
                int fontH = 16;
                int curX = 0, curYPos = 0;
                if (foc) {
                    Bindings::getXYFromCursor(dc, inp.text, inp.cursor, isMulti, curX, curYPos);
                    if (curX - inp.scrollX > cmd.w - 16) inp.scrollX = curX - (cmd.w - 16);
                    if (curX - inp.scrollX < 0) inp.scrollX = curX;
                    if (curYPos - inp.scrollY > cmd.h - fontH - 8) inp.scrollY = curYPos - (cmd.h - fontH - 8);
                    if (curYPos - inp.scrollY < 0) inp.scrollY = curYPos;
                }
                else {
                    if (!isMulti) inp.scrollX = 0;
                    inp.scrollY = 0;
                }
                int drawX = cmd.x + 6 - inp.scrollX;
                int drawY = cmd.y + 4 - inp.scrollY;
                auto drawLine = [&](int ly, const char* str, int len, int lineStartIdx) {
                    if (foc && inp.selStart != -1 && inp.selStart != inp.cursor) {
                        int s = lume_max(lineStartIdx, lume_min(inp.cursor, inp.selStart));
                        int e = lume_max(lineStartIdx, lume_min(lineStartIdx + len, lume_max(inp.cursor, inp.selStart)));
                        if (s < e) {
                            SIZE pre = {0, 0}, sel = {0, 0};
                            GetTextExtentPoint32U(dc, str, s - lineStartIdx, &pre);
                            GetTextExtentPoint32U(dc, str + (s - lineStartIdx), e - s, &sel);
                            RECT sr = {drawX + pre.cx, drawY + ly, drawX + pre.cx + sel.cx, drawY + ly + fontH};
                            HBRUSH selBr = CreateSolidBrush(RGB(0, 120, 215));
                            FillRect(dc, &sr, selBr);
                            DeleteObject(selBr);
                        }
                    }
                    RECT rc = {drawX, drawY + ly, cmd.x + cmd.w, drawY + ly + fontH};
                    DrawTextU(dc, str, len, &rc, DT_SINGLELINE | DT_NOCLIP);
                    if (foc && inp.cursor >= lineStartIdx && inp.cursor <= lineStartIdx + len) {
                        SIZE pre = {0, 0};
                        GetTextExtentPoint32U(dc, str, inp.cursor - lineStartIdx, &pre);
                        HPEN cpen = CreatePen(PS_SOLID, 1, RGB(255, 255, 255));
                        auto ocp = SelectObject(dc, cpen);
                        MoveToEx(dc, drawX + pre.cx, drawY + ly, 0);
                        LineTo(dc, drawX + pre.cx, drawY + ly + fontH);
                        SelectObject(dc, ocp);
                        DeleteObject(cpen);
                    }
                };
                if (inp.text.empty() && !inp.placeholder.empty()) {
                    SetTextColor(dc, RGB(120, 120, 140));
                    drawLine(0, inp.placeholder.c_str(), (int)inp.placeholder.length(), 0);
                }
                else {
                    SetTextColor(dc, RGB(230, 230, 240));
                    int currentY = 0, lineStart = 0;
                    for (int i = 0; i <= (int)inp.text.length(); i++) {
                        if (i == (int)inp.text.length() || inp.text[i] == '\n') {
                            drawLine(currentY, inp.text.c_str() + lineStart, i - lineStart, lineStart);
                            currentY += fontH;
                            lineStart = i + 1;
                        }
                    }
                }
                SelectObject(dc, of);
                RestoreDC(dc, save);
                break;
            }
            case CMD_GL_CANVAS: {
                HPEN p = CreatePen(PS_SOLID, 1, cmd.col1.cr());
                auto op = SelectObject(dc, p);
                auto ob = SelectObject(dc, GetStockObject(NULL_BRUSH));
                Rectangle(dc, cmd.x - 1, cmd.y - 1, cmd.x + cmd.w + 1, cmd.y + cmd.h + 1);
                SelectObject(dc, ob);
                SelectObject(dc, op);
                DeleteObject(p);
                if (!GLLoader::available()) {
                    HBRUSH fb = CreateSolidBrush(RGB(40, 40, 60));
                    RECT fr = {cmd.x, cmd.y, cmd.x + cmd.w, cmd.y + cmd.h};
                    FillRect(dc, &fr, fb);
                    DeleteObject(fb);
                    auto of = SelectObject(dc, FontCache::get(14));
                    SetTextColor(dc, RGB(150, 150, 170));
                    SetBkMode(dc, TRANSPARENT);
                    RECT rc = {cmd.x, cmd.y, cmd.x + cmd.w, cmd.y + cmd.h};
                    DrawTextU(dc, "GPU Disabled", -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                    SelectObject(dc, of);
                }
                break;
            }
            case CMD_DIVIDER: {
                HPEN p = CreatePen(PS_SOLID, cmd.param1, cmd.col1.cr());
                auto op = SelectObject(dc, p);
                MoveToEx(dc, cmd.x, cmd.y, 0);
                LineTo(dc, cmd.x + cmd.w, cmd.y);
                SelectObject(dc, op);
                DeleteObject(p);
                break;
            }
            case CMD_LINE_GRAPH: {
                if (cmd.points.size() >= 2) {
                    int minX = cmd.points[0].x, maxX = cmd.points[0].x;
                    int minY = cmd.points[0].y, maxY = cmd.points[0].y;
                    for (size_t i = 1; i < cmd.points.size(); ++i) {
                        if (cmd.points[i].x < minX) minX = cmd.points[i].x;
                        if (cmd.points[i].x > maxX) maxX = cmd.points[i].x;
                        if (cmd.points[i].y < minY) minY = cmd.points[i].y;
                        if (cmd.points[i].y > maxY) maxY = cmd.points[i].y;
                    }
                    int pad = cmd.param1 + 3;
                    minX -= pad; minY -= pad;
                    maxX += pad; maxY += pad;
                    int bw = maxX - minX + 1;
                    int bh = maxY - minY + 1;
                    if (bw > 0 && bh > 0 && bw < 4000 && bh < 4000) {
                        AARenderer::g_surf.ensure(dc, bw, bh);
                        BitBlt(AARenderer::g_surf.dc, 0, 0, bw, bh, dc, minX, minY, SRCCOPY);
                        float thick = (float)cmd.param1;
                        for (size_t i = 0; i < cmd.points.size() - 1; ++i) {
                            float lx0 = (float)(cmd.points[i].x - minX);
                            float ly0 = (float)(cmd.points[i].y - minY);
                            float lx1 = (float)(cmd.points[i + 1].x - minX);
                            float ly1 = (float)(cmd.points[i + 1].y - minY);
                            AARenderer::drawAALineSegment(AARenderer::g_surf.bits, AARenderer::g_surf.w, bh, lx0, ly0, lx1, ly1, cmd.col1, thick);
                        }
                        BitBlt(dc, minX, minY, bw, bh, AARenderer::g_surf.dc, 0, 0, SRCCOPY);
                    }
                }
                break;
            }
            case CMD_ITEM: {
                HBRUSH b = CreateSolidBrush(cmd.col1.cr());
                HPEN pn = CreatePen(PS_SOLID, 1, cmd.col1.cr());
                auto ob = SelectObject(dc, b);
                auto op = SelectObject(dc, pn);
                Ellipse(dc, cmd.x - 12, cmd.param1, cmd.x - 4, cmd.param1 + 6);
                SelectObject(dc, ob);
                SelectObject(dc, op);
                DeleteObject(b);
                DeleteObject(pn);
                auto of2 = SelectObject(dc, cmd.font);
                SetTextColor(dc, cmd.col1.cr());
                SetBkMode(dc, TRANSPARENT);
                RECT rcDraw = {cmd.x, cmd.y, cmd.x + cmd.w, cmd.y + cmd.h};
                DrawTextU(dc, cmd.text.c_str(), -1, &rcDraw, DT_WORDBREAK);
                SelectObject(dc, of2);
                break;
            }
            case CMD_SHAPE: {
                if (cmd.points.size() >= 3) {
                    HBRUSH br = CreateSolidBrush(cmd.col1.cr());
                    HPEN pn = (cmd.param1 > 0) ? CreatePen(PS_SOLID, cmd.param1, cmd.col2.cr()) : (HPEN)GetStockObject(NULL_PEN);
                    auto ob = SelectObject(dc, br);
                    auto op = SelectObject(dc, pn);
                    Polygon(dc, cmd.points.data(), (int)cmd.points.size());
                    SelectObject(dc, ob);
                    SelectObject(dc, op);
                    DeleteObject(br);
                    if (cmd.param1 > 0) DeleteObject(pn);
                }
                break;
            }
            case CMD_SLIDER: {
                auto& sl = Bindings::g_sliders[cmd.text];
                float norm = (sl.val - sl.minVal) / (sl.maxVal - sl.minVal);
                if (norm < 0.0f) norm = 0.0f; if (norm > 1.0f) norm = 1.0f;
                int trackH = 6;
                int trackY = cmd.y + (cmd.h - trackH) / 2;
                HBRUSH bgBr = CreateSolidBrush(cmd.col2.cr());
                RECT rTrack = {cmd.x, trackY, cmd.x + cmd.w, trackY + trackH};
                FillRect(dc, &rTrack, bgBr);
                DeleteObject(bgBr);
                int fillW = (int)((float)cmd.w * norm);
                HBRUSH actBr = CreateSolidBrush(cmd.col1.cr());
                RECT rFill = {cmd.x, trackY, cmd.x + fillW, trackY + trackH};
                FillRect(dc, &rFill, actBr);
                DeleteObject(actBr);
                int thumbR = 8;
                int thumbX = cmd.x + fillW;
                int thumbY = cmd.y + cmd.h / 2;
                HBRUSH thBr = CreateSolidBrush(RGB(255, 255, 255));
                HPEN thPn = CreatePen(PS_SOLID, 2, cmd.col1.cr());
                auto ob = SelectObject(dc, thBr);
                auto op = SelectObject(dc, thPn);
                Ellipse(dc, thumbX - thumbR, thumbY - thumbR, thumbX + thumbR, thumbY + thumbR);
                SelectObject(dc, ob);
                SelectObject(dc, op);
                DeleteObject(thBr);
                DeleteObject(thPn);
                break;
            }
            case CMD_TOGGLE: {
                bool state = Bindings::g_toggles[cmd.text];
                HBRUSH pillBr = CreateSolidBrush(state ? cmd.col1.cr() : cmd.col2.cr());
                HPEN pillPn = CreatePen(PS_SOLID, 1, state ? cmd.col1.cr() : cmd.col2.cr());
                auto ob = SelectObject(dc, pillBr);
                auto op = SelectObject(dc, pillPn);
                RoundRect(dc, cmd.x, cmd.y, cmd.x + cmd.w, cmd.y + cmd.h, cmd.h, cmd.h);
                SelectObject(dc, ob);
                SelectObject(dc, op);
                DeleteObject(pillBr);
                DeleteObject(pillPn);
                int circleR = (cmd.h - 6) / 2;
                int circleX = state ? (cmd.x + cmd.w - circleR - 4) : (cmd.x + circleR + 4);
                int circleY = cmd.y + cmd.h / 2;
                HBRUSH cBr = CreateSolidBrush(RGB(255, 255, 255));
                ob = SelectObject(dc, cBr);
                Ellipse(dc, circleX - circleR, circleY - circleR, circleX + circleR, circleY + circleR);
                SelectObject(dc, ob);
                DeleteObject(cBr);
                break;
            }
            case CMD_PARTICLES: {
                break;
            }
            case CMD_IMAGE: {
                if (cmd.img && cmd.img.get()) {
                    Gdiplus::Graphics g(dc);
                    g.DrawImage(cmd.img.get(), cmd.x, cmd.y, cmd.w, cmd.h);
                    HPEN p = CreatePen(PS_SOLID, 1, cmd.col1.cr());
                    auto op = SelectObject(dc, p);
                    auto ob = SelectObject(dc, GetStockObject(NULL_BRUSH));
                    Rectangle(dc, cmd.x, cmd.y, cmd.x + cmd.w, cmd.y + cmd.h);
                    SelectObject(dc, ob);
                    SelectObject(dc, op);
                    DeleteObject(p);
                }
                else {
                    HBRUSH b = CreateSolidBrush(RGB(50, 50, 70));
                    HPEN p = CreatePen(PS_SOLID, 1, cmd.col1.cr());
                    auto ob = SelectObject(dc, b);
                    auto op = SelectObject(dc, p);
                    Rectangle(dc, cmd.x, cmd.y, cmd.x + cmd.w, cmd.y + cmd.h);
                    SelectObject(dc, ob);
                    SelectObject(dc, op);
                    DeleteObject(b);
                    DeleteObject(p);
                    auto of = SelectObject(dc, FontCache::get(12));
                    SetTextColor(dc, RGB(150, 150, 170));
                    SetBkMode(dc, TRANSPARENT);
                    RECT rc = {cmd.x + 4, cmd.y + 4, cmd.x + cmd.w - 4, cmd.y + cmd.h - 4};
                    DrawTextU(dc, cmd.text.c_str(), -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                    SelectObject(dc, of);
                }
                break;
            }
            case CMD_CUSTOM_TAG: {
                if (cmd.customHandler.render && cmd.elem) {
                    SAFE_PLUGIN_CALL(
                        cmd.customHandler.render(dc, (HTP_NodeHandle)cmd.elem.get(), cmd.x, cmd.y, cmd.w, cmd.h, getScroll()),
                        "Crash intercepted in custom tag render!"
                    );
                }
                break;
            }
        }
    }
    public:
        bool hasParticles = false;
        int lastW = 0;
        HDC docDC = nullptr;
        LumeVector<Hit> hits;
        Engine() = default;
        Engine(const Engine&) = delete;
        Engine& operator=(const Engine&) = delete;
        void reset() {
            renderQueue.clear();
            blockHeights.clear();
            hits.clear();
            docHits.clear();
            clear_est();
            clear_th();
            clear_ts();
            contentH = 0;
            curY = 10;
        }
        Engine(Engine&& o) noexcept {
            th_tab = o.th_tab;
            th_cap = o.th_cap;
            th_sz = o.th_sz;
            o.th_tab = nullptr;
            o.th_cap = 0;
            o.th_sz = 0;
            ts_tab = o.ts_tab;
            ts_cap = o.ts_cap;
            ts_sz = o.ts_sz;
            o.ts_tab = nullptr;
            o.ts_cap = 0;
            o.ts_sz = 0;
            est_tab = o.est_tab;
            est_cap = o.est_cap;
            est_sz = o.est_sz;
            o.est_tab = nullptr;
            o.est_cap = 0;
            o.est_sz = 0;
            scrollY = o.scrollY;
            contentH = o.contentH;
            curY = o.curY;
            viewportH = o.viewportH; lastW = o.lastW;
            glCanvases = static_cast<LumeVector<GLCache>&&>(o.glCanvases);
            docHits = static_cast<LumeVector<Hit>&&>(o.docHits);
            hits = static_cast<LumeVector<Hit>&&>(o.hits);
            renderQueue = static_cast<LumeVector<RenderCmd>&&>(o.renderQueue);
            blockHeights = static_cast<LumeVector<int>&&>(o.blockHeights);
            pH = &docHits;
        }
        Engine& operator=(Engine&& o) noexcept {
            if (this != &o) {
                if (th_tab) HeapFree(GetProcessHeap(), 0, th_tab);
                if (ts_tab) HeapFree(GetProcessHeap(), 0, ts_tab);
                if (est_tab) HeapFree(GetProcessHeap(), 0, est_tab);
                th_tab = o.th_tab; th_cap = o.th_cap; th_sz = o.th_sz;
                o.th_tab = nullptr;
                o.th_cap = 0;
                o.th_sz = 0;
                ts_tab = o.ts_tab;
                ts_cap = o.ts_cap;
                ts_sz = o.ts_sz;
                o.ts_tab = nullptr;
                o.ts_cap = 0; o.ts_sz = 0;
                est_tab = o.est_tab;
                est_cap = o.est_cap;
                est_sz = o.est_sz;
                o.est_tab = nullptr;
                o.est_cap = 0; o.est_sz = 0;
                scrollY = o.scrollY;
                contentH = o.contentH;
                curY = o.curY;
                viewportH = o.viewportH;
                lastW = o.lastW;
                glCanvases = static_cast<LumeVector<GLCache>&&>(o.glCanvases);
                docHits = static_cast<LumeVector<Hit>&&>(o.docHits);
                hits = static_cast<LumeVector<Hit>&&>(o.hits);
                renderQueue = static_cast<LumeVector<RenderCmd>&&>(o.renderQueue);
                blockHeights = static_cast<LumeVector<int>&&>(o.blockHeights);
                pH = &docHits;
            }
            return *this;
        }
        ~Engine() {
            if (th_tab) HeapFree(GetProcessHeap(), 0, th_tab);
            if (ts_tab) HeapFree(GetProcessHeap(), 0, ts_tab);
            if (est_tab) HeapFree(GetProcessHeap(), 0, est_tab);
        }
        int totalH() const {
            return contentH;
        }
        void setScroll(int y) {
            scrollY = lume_max(0, y);
        }
        int getScroll() const {
            return scrollY;
        }
        static inline bool compareRenderCmds(const RenderCmd& a, const RenderCmd& b) {
            return a.zIndex < b.zIndex;
        }
        static inline bool compareHits(const Hit& a, const Hit& b) {
            return a.zIndex > b.zIndex;
        }
        void updateLayout(HDC tdc, int w, HTP::Doc& doc) {
            if (w != lastW) {
                clear_th();
                clear_ts();
                lastW = w;
            }
            clear_est();
            contentH = 0; curY = 10;
            docHits.clear(); glCanvases.clear();
            hasParticles = false;
            pH = &docHits;
            renderQueue.clear(); blockHeights.clear();
            draw(tdc, doc.root, 10, 10, w - 20, "left");
            LumeStableSort(renderQueue.begin(), renderQueue.end(), compareRenderCmds);
            LumeStableSort(docHits.begin(), docHits.end(), compareHits);
        }
        void drawToScreen(HDC, int w, int h) {
            if (w <= 0 || h <= 0) return;
            glViewport(0, 0, w, h);
            Mat4 ortho = {};
            ortho.m[0] = 2.0f / (float)w;
            ortho.m[5] = -2.0f / (float)h;
            ortho.m[10] = -1.0f;
            ortho.m[12] = -1.0f;
            ortho.m[13] = 1.0f;
            ortho.m[15] = 1.0f;
            if (g_fullscreenCanvas) {
                glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
                glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
                auto v = GLCanvas::find(g_fullscreenCanvasId);
                if (v && v->valid) {
                    UIRendererGL::drawTexturedQuad(v->colorTex, 0.0f, 0.0f, (float)w, (float)h, ortho, true);
                }
                return;
            }
            glClearColor(::g_doc.bg.r / 255.0f, ::g_doc.bg.g / 255.0f, ::g_doc.bg.b / 255.0f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            for (auto& cmd : renderQueue) {
                int currentScroll = scrollY;
                if (cmd.zIndex != 0) currentScroll = scrollY - (scrollY * cmd.zIndex / 10);
                int yTop = cmd.top - currentScroll;
                int yBot = cmd.bottom - currentScroll;
                if (yBot < -200 || yTop > h + 200) continue;
                int dy = cmd.y - currentScroll;
                if (cmd.type == CMD_ROUND_RECT || cmd.type == CMD_BUTTON) {
                    int actualH = (cmd.type == CMD_BUTTON) ? cmd.h : ((cmd.param1 >= 0 && cmd.param1 < (int)blockHeights.size()) ? blockHeights[cmd.param1] : cmd.h);
                    float rad = (cmd.type == CMD_BUTTON) ? (float)cmd.param1 : (float)cmd.param2;
                    LumeVector<UIRendererGL::Vertex> q;
                    auto* ep = cmd.elem ? &cmd.elem->props : nullptr;
                    float shX = ep ? (float)ep->getInt("shadow-x", 0) : 0.0f;
                    float shY = ep ? (float)ep->getInt("shadow-y", 0) : 0.0f;
                    float shBlur = ep ? (float)ep->getInt("shadow-blur", (int)cmd.floatParam) : cmd.floatParam;
                    HTP::Color shCol = ep ? ep->getColor("shadow-color", {0, 0, 0, 160}) : HTP::Color{ 0, 0, 0, 160 };
                    if (shBlur == 0.0f && (shX != 0.0f || shY != 0.0f)) {
                        UIRendererGL::addHardShadow(q, (float)cmd.x, (float)dy, (float)cmd.w, (float)actualH, rad, shX, shY,
                            shCol.r / 255.0f, shCol.g / 255.0f, shCol.b / 255.0f, shCol.a / 255.0f);
                    }
                    else if (shBlur > 0.0f) {
                        float offY = (shY != 0.0f) ? shY : (shBlur * 0.35f);
                        UIRendererGL::addShadow(q, (float)cmd.x + shX, (float)dy, (float)cmd.w, (float)actualH, rad, shBlur, offY, shCol.a / 255.0f);
                    }
                    const char* gradStr = ep ? ep->get("gradient", "") : "";
                    if (gradStr && gradStr[0]) {
                        LumeString gs = gradStr;
                        size_t comma = gs.find(',');
                        if (comma != LumeString::npos) {
                            HTP::Color gc1 = HTP::Color::fromHex(gs.substr(0, comma).c_str());
                            HTP::Color gc2 = HTP::Color::fromHex(gs.substr(comma + 1).c_str());
                            bool isVert = ep ? (ep->get("gradient-dir") == "vertical") : false;
                            UIRendererGL::addGradientRect(q, (float)cmd.x, (float)dy, (float)cmd.w, (float)actualH, rad, gc1, gc2, isVert);
                        }
                    }
                    else {
                        float r = cmd.col1.r / 255.0f, g = cmd.col1.g / 255.0f, b = cmd.col1.b / 255.0f, a = cmd.col1.a / 255.0f;
                        UIRendererGL::addRoundedRect(q, (float)cmd.x, (float)dy, (float)cmd.w, (float)actualH, rad, r, g, b, a);
                    }
                    float bw = ep ? (float)ep->getInt("border-width", 0) : 0.0f;
                    float btw = ep ? (float)ep->getInt("border-top-width", (int)bw) : bw;
                    float bbw = ep ? (float)ep->getInt("border-bottom-width", (int)bw) : bw;
                    float blw = ep ? (float)ep->getInt("border-left-width", (int)bw) : bw;
                    float brw = ep ? (float)ep->getInt("border-right-width", (int)bw) : bw;
                    const char* bStyle = ep ? ep->get("border-style", "") : "";
                    HTP::Color defBorder = ep ? ep->getColor("border-color", { 255, 255, 255, 255 }) : HTP::Color{ 255, 255, 255, 255 };
                    HTP::Color cTop = defBorder, cBottom = defBorder, cLeft = defBorder, cRight = defBorder;
                    if (fast_streq(bStyle, "outset")) {
                        cTop = cLeft = HTP::Color::fromHex("#ffffff");
                        cBottom = cRight = HTP::Color::fromHex("#404040");
                    }
                    else if (fast_streq(bStyle, "inset")) {
                        cTop = cLeft = HTP::Color::fromHex("#404040");
                        cBottom = cRight = HTP::Color::fromHex("#ffffff");
                    }
                    if (ep && ep->has("border-top-color")) cTop = ep->getColor("border-top-color");
                    if (ep && ep->has("border-bottom-color")) cBottom = ep->getColor("border-bottom-color");
                    if (ep && ep->has("border-left-color")) cLeft = ep->getColor("border-left-color");
                    if (ep && ep->has("border-right-color")) cRight = ep->getColor("border-right-color");
                    UIRendererGL::addBeveledBorders(q, (float)cmd.x, (float)dy, (float)cmd.w, (float)actualH, btw, bbw, blw, brw, cTop, cBottom, cLeft, cRight);
                    UIRendererGL::drawQuads(q, ortho);
                    if (cmd.type == CMD_BUTTON && !cmd.text.empty()) {
                        float tr = cmd.col2.r / 255.0f, tg = cmd.col2.g / 255.0f, tb = cmd.col2.b / 255.0f;
                        int textOffY = 2;
                        int textOffX = 0;
                        if (ep) {
                            textOffY += ep->getInt("text-offset-y", 0);
                            textOffX += ep->getInt("text-offset-x", 0);
                            if (HTP::HTPStyle::g_activeElem == cmd.elem.get()) {
                                textOffX += 1;
                                textOffY += 1;
                            }
                        }
                        const char* fontName = (ep && ep->has("font")) ? ep->get("font") : "Segoe UI";
                        CoreText::renderUI(cmd.text.c_str(), cmd.x + textOffX, dy + textOffY, cmd.w, actualH, cmd.fontSize, fontName, tr, tg, tb, 1.0f, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                    }
                }
                else if (cmd.type == CMD_INPUT) {
                    bool foc = (Bindings::g_focusId == cmd.text);
                    auto& inp = Bindings::g_inputs[cmd.text];
                    float x0 = (float)cmd.x, y0 = (float)dy;
                    float w0 = (float)cmd.w, h0 = (float)cmd.h;
                    LumeVector<UIRendererGL::Vertex> q;
                    float bgR = foc ? 0.20f : 0.14f, bgG = foc ? 0.20f : 0.14f, bgB = foc ? 0.28f : 0.20f;
                    UIRendererGL::addRoundedRect(q, x0, y0, w0, h0, 6.0f, bgR, bgG, bgB, 1.0f);
                    UIRendererGL::drawQuads(q, ortho);
                    int curX = CoreText::measureText(inp.text.c_str(), inp.cursor, 14, "Segoe UI");
                    int visibleW = (int)w0 - 24;
                    if (foc) {
                        if (curX - inp.scrollX > visibleW) inp.scrollX = curX - visibleW;
                        if (curX - inp.scrollX < 0) inp.scrollX = curX;
                    }
                    else {
                        inp.scrollX = 0;
                    }
                    int scissorX = (int)x0 + 4;
                    int scissorY = h - ((int)y0 + (int)h0 - 4);
                    int scissorW = (int)w0 - 8;
                    int scissorH = (int)h0 - 8;
                    if (scissorW > 0 && scissorH > 0) {
                        glEnable(GL_SCISSOR_TEST);
                        glScissor(scissorX, scissorY, scissorW, scissorH);
                        LumeVector<UIRendererGL::Vertex> clipQuads;
                        if (foc && inp.selStart != -1 && inp.selStart != inp.cursor) {
                            int s = lume_min(inp.cursor, inp.selStart);
                            int e = lume_max(inp.cursor, inp.selStart);
                            float sx0 = x0 + 10 + (float)CoreText::measureText(inp.text.c_str(), s, 14, "Segoe UI") - (float)inp.scrollX;
                            float sw0 = (float)CoreText::measureText(inp.text.c_str() + s, e - s, 14, "Segoe UI");
                            UIRendererGL::addRoundedRect(clipQuads, sx0, y0 + 4, sw0, h0 - 8, 2.0f, 0.0f, 0.47f, 0.84f, 0.85f);
                        }
                        int blink = (int)(getHighResTime() * 2.5) % 2;
                        if (foc && blink == 0) {
                            float cx = x0 + 10 + (float)curX - (float)inp.scrollX;
                            UIRendererGL::addRoundedRect(clipQuads, cx, y0 + 5, 2.0f, h0 - 10, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                        }
                        UIRendererGL::drawQuads(clipQuads, ortho);
                        const char* showText = inp.text.empty() ? inp.placeholder.c_str() : inp.text.c_str();
                        if (showText && showText[0]) {
                            float ir = inp.text.empty() ? 0.5f : 0.9f;
                            float ig = inp.text.empty() ? 0.5f : 0.9f;
                            float ib = inp.text.empty() ? 0.55f : 0.95f;
                            CoreText::renderUI(showText, (int)(x0 + 10 - inp.scrollX), (int)dy, 0, (int)cmd.h, 14, "Segoe UI", ir, ig, ib, 1.0f, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
                        }
                        glDisable(GL_SCISSOR_TEST);
                    }
                }
                else if (cmd.type == CMD_GL_CANVAS) {
                    auto v = GLCanvas::ensure(cmd.text, cmd.w, cmd.h);
                    if (v && v->valid) {
                        v->x = cmd.x;
                        v->y = dy;
                        UIRendererGL::drawTexturedQuad(v->colorTex, (float)cmd.x, (float)dy, (float)(cmd.x + cmd.w), (float)(dy + cmd.h), ortho, true);
                    }
                }
                else if (cmd.type == CMD_SLIDER) {
                    auto& sl = Bindings::g_sliders[cmd.text];
                    float norm = (sl.val - sl.minVal) / (sl.maxVal - sl.minVal);
                    if (norm < 0.0f) norm = 0.0f; if (norm > 1.0f) norm = 1.0f;
                    float trackH = 6.0f, trackY = (float)dy + (cmd.h - trackH) * 0.5f;
                    LumeVector<UIRendererGL::Vertex> sq;
                    UIRendererGL::addPill(sq, (float)cmd.x, trackY, (float)cmd.w, trackH, 0.18f, 0.18f, 0.24f, 1.0f);
                    float fillW = (float)cmd.w * norm;
                    float cr = cmd.col1.r / 255.0f, cg = cmd.col1.g / 255.0f, cb = cmd.col1.b / 255.0f;
                    if (fillW > trackH) {
                        UIRendererGL::addPill(sq, (float)cmd.x, trackY, fillW, trackH, cr, cg, cb, 1.0f);
                    }
                    float thX = (float)cmd.x + fillW, thY = (float)dy + cmd.h * 0.5f;
                    UIRendererGL::addCircle(sq, thX, thY, 8.0f, cr, cg, cb, 1.0f);
                    UIRendererGL::addCircle(sq, thX, thY, 5.5f, 1.0f, 1.0f, 1.0f, 1.0f);
                    UIRendererGL::drawQuads(sq, ortho);
                }
                else if (cmd.type == CMD_TOGGLE) {
                    bool state = Bindings::g_toggles[cmd.text];
                    float tr = state ? (cmd.col1.r / 255.0f) : 0.18f;
                    float tg = state ? (cmd.col1.g / 255.0f) : 0.18f;
                    float tb = state ? (cmd.col1.b / 255.0f) : 0.24f;
                    LumeVector<UIRendererGL::Vertex> tq;
                    UIRendererGL::addPill(tq, (float)cmd.x, (float)dy, (float)cmd.w, (float)cmd.h, tr, tg, tb, 1.0f);
                    float knobR = (cmd.h - 6) * 0.5f;
                    float knobX = state ? ((float)cmd.x + cmd.w - knobR - 3.5f) : ((float)cmd.x + knobR + 3.5f);
                    float knobY = (float)dy + cmd.h * 0.5f;
                    UIRendererGL::addCircle(tq, knobX, knobY, knobR, 1.0f, 1.0f, 1.0f, 1.0f);
                    UIRendererGL::drawQuads(tq, ortho);
                }
                else if (cmd.type == CMD_SHAPE && cmd.points.size() >= 3) {
                    LumeVector<UIRendererGL::Vertex> shp;
                    float r = cmd.col1.r / 255.0f, g = cmd.col1.g / 255.0f, b = cmd.col1.b / 255.0f, a = cmd.col1.a / 255.0f;
                    float cx = (float)cmd.x + cmd.w * 0.5f;
                    float cy = (float)dy + cmd.h * 0.5f;
                    for (size_t p = 0; p < cmd.points.size(); ++p) {
                        size_t next = (p + 1) % cmd.points.size();
                        shp.push_back({cx, cy, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, r, g, b, a, 0.0f});
                        shp.push_back({(float)cmd.points[p].x, (float)(cmd.points[p].y - currentScroll), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, r, g, b, a, 0.0f});
                        shp.push_back({(float)cmd.points[next].x, (float)(cmd.points[next].y - currentScroll), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, r, g, b, a, 0.0f});
                    }
                    UIRendererGL::drawQuads(shp, ortho);
                    if (cmd.param1 > 0) {
                        LumeVector<UIRendererGL::Vertex> border;
                        border.reserve(cmd.points.size() + 1);
                        float brR = cmd.col2.r / 255.0f, brG = cmd.col2.g / 255.0f, brB = cmd.col2.b / 255.0f;
                        for (size_t p = 0; p < cmd.points.size(); ++p) {
                            border.push_back({(float)cmd.points[p].x, (float)(cmd.points[p].y - currentScroll), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, brR, brG, brB, 1.0f, 0.0f});
                        }
                        border.push_back({(float)cmd.points[0].x, (float)(cmd.points[0].y - currentScroll), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, brR, brG, brB, 1.0f, 0.0f});
                        UIRendererGL::drawLines(border, ortho, (float)cmd.param1);
                    }
                }
                else if (cmd.type == CMD_DIVIDER) {
                    float x0 = (float)cmd.x;
                    float y0 = (float)dy;
                    float x1 = (float)(cmd.x + cmd.w);
                    float y1 = (float)(dy + (cmd.param1 > 0 ? cmd.param1 : 1));
                    LumeVector<UIRendererGL::Vertex> q;
                    float r = cmd.col1.r / 255.0f, g = cmd.col1.g / 255.0f, b = cmd.col1.b / 255.0f;
                    UIRendererGL::addRoundedRect(q, x0, y0, (float)cmd.w, (float)(cmd.param1 > 0 ? cmd.param1 : 1), 0.0f, r, g, b, 1.0f);
                    UIRendererGL::drawQuads(q, ortho);
                }
                else if (cmd.type == CMD_TEXT || cmd.type == CMD_LINK || cmd.type == CMD_ITEM) {
                    if (!cmd.text.empty()) {
                        float r = cmd.col1.r / 255.0f, g = cmd.col1.g / 255.0f, b = cmd.col1.b / 255.0f, a = cmd.col1.a / 255.0f;
                        bool hasGrad = (cmd.param2 != 0);
                        bool isBold = cmd.elem ? cmd.elem->props.getBool("bold", false) : false;
                        bool isItalic = cmd.elem ? cmd.elem->props.getBool("italic", false) : false;
                        const char* fName = (cmd.elem && cmd.elem->props.has("font")) ? cmd.elem->props.get("font") : "Segoe UI";
                        CoreText::renderUI(cmd.text.c_str(), cmd.x, dy, cmd.w, cmd.h, cmd.fontSize, fName, r, g, b, a, (UINT)cmd.param1, hasGrad, cmd.col2, isBold, isItalic);
                    }
                }
                else if (cmd.type == CMD_IMAGE) {
                    float x0 = (float)cmd.x, y0 = (float)dy;
                    float x1 = x0 + (float)cmd.w, y1 = y0 + (float)cmd.h;
                    LumeString srcUrl = cmd.elem ? cmd.elem->props.get("src") : "";
                    GLuint tid = cmd.img ? getGLTextureForImage(srcUrl, cmd.img.get()) : 0;
                    if (tid != 0) {
                        glEnable(GL_BLEND);
                        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
                        UIRendererGL::drawTexturedQuad(tid, x0, y0, x1, y1, ortho, false);
                    }
                    else {
                        LumeVector<UIRendererGL::Vertex> q;
                        UIRendererGL::addRoundedRect(q, x0, y0, (float)cmd.w, (float)cmd.h, 4.0f, 0.25f, 0.25f, 0.3f, 1.0f);
                        UIRendererGL::drawQuads(q, ortho);
                        CoreText::renderUI("Loading...", (int)x0, (int)y0, cmd.w, cmd.h, 12, "Segoe UI", 0.7f, 0.7f, 0.8f, 1.0f, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                    }
                    if (cmd.elem && cmd.elem->props.getInt("border-width", 0) > 0) {
                        float bw = (float)cmd.elem->props.getInt("border-width", 1);
                        HTP::Color bc = cmd.elem->props.getColor("border-color", { 0,0,0,255 });
                        LumeVector<UIRendererGL::Vertex> bq;
                        UIRendererGL::addBeveledBorders(bq, x0, y0, (float)cmd.w, (float)cmd.h, bw, bw, bw, bw, bc, bc, bc, bc);
                        UIRendererGL::drawQuads(bq, ortho);
                    }
                }
                else if (cmd.type == CMD_LINE_GRAPH && cmd.points.size() >= 2) {
                    LumeVector<UIRendererGL::Vertex> lineVerts;
                    lineVerts.reserve(cmd.points.size());
                    float r = cmd.col1.r / 255.0f, g = cmd.col1.g / 255.0f, b = cmd.col1.b / 255.0f, a = cmd.col1.a / 255.0f;
                    for (size_t p = 0; p < cmd.points.size(); ++p) {
                        float lx = (float)cmd.points[p].x;
                        float ly = (float)(cmd.points[p].y - currentScroll);
                        lineVerts.push_back({ lx, ly, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, r, g, b, a, 0.0f });
                    }
                    UIRendererGL::drawLines(lineVerts, ortho, (float)cmd.param1);
                }
                else if (cmd.type == CMD_PARTICLES && cmd.elem) {
                    auto& p = cmd.elem->props;
                    LumeString pId = p.get("id");
                    if (pId.empty()) pId = "parts_" + lume_to_string(cmd.y);
                    ParticleFX::EmitterConfig cfg;
                    cfg.type = p.get("type", "fireflies");
                    cfg.count = p.getInt("count", 50);
                    cfg.speed = (float)p.getInt("speed", 100) * 0.01f;
                    cfg.direction = p.get("direction", "random");
                    cfg.gravity = (float)p.getInt("gravity", 0) * 0.05f;
                    cfg.wind = (float)p.getInt("wind", 0) * 0.05f;
                    cfg.fade = p.getBool("fade", false);
                    cfg.pulse = p.getBool("pulse", false);
                    cfg.rotate = p.getBool("rotate", false);
                    cfg.trail = p.getBool("trail", false);
                    cfg.shape = p.get("shape", "circle");
                    cfg.sizeMin = (float)p.getInt("size-min", p.getInt("size", 3));
                    cfg.sizeMax = (float)p.getInt("size-max", p.getInt("size", 5));
                    cfg.baseCol = p.getColor("color", {0, 255, 200, 255});
                    auto& em = ParticleFX::getEmitter(pId, cfg, cmd.w, cmd.h);
                    ParticleFX::updateEmitter(em, cmd.w, cmd.h);
                    if (em.cfg.type == "matrix") {
                        for (const auto& part : em.parts) {
                            char buf[2] = {part.ch, '\0'};
                            float alpha = part.a * (0.6f + 0.4f * sinf(part.life * 0.2f));
                            CoreText::renderUI(buf, (int)(cmd.x + part.x), (int)(dy + part.y), 20, 20, (int)part.size, "Consolas", part.r, part.g, part.b, alpha, DT_LEFT | DT_TOP | DT_SINGLELINE);
                        }
                    }
                    else {
                        LumeVector<UIRendererGL::Vertex> pq;
                        pq.reserve(em.parts.size() * 6);
                        for (const auto& part : em.parts) {
                            float px = (float)cmd.x + part.x;
                            float py = (float)dy + part.y;
                            float alpha = part.a;
                            if (em.cfg.fade) {
                                float progress = (float)part.life / (float)part.maxLife;
                                alpha *= (progress < 0.2f) ? (progress / 0.2f) : (1.0f - (progress - 0.2f) / 0.8f);
                            }
                            else if (em.cfg.pulse) {
                                alpha *= (0.4f + 0.6f * sinf(part.life * 0.08f));
                            }
                            if (em.cfg.trail || em.cfg.shape == "line") {
                                float trailLen = 6.0f;
                                float x0 = px - part.vx * trailLen, y0 = py - part.vy * trailLen;
                                float x1 = px, y1 = py;
                                float dx = x1 - x0, dy_line = y1 - y0;
                                float len = sqrtf(dx * dx + dy_line * dy_line);
                                if (len > 0.001f) {
                                    float nx = (-dy_line / len) * (part.size * 0.5f);
                                    float ny = (dx / len) * (part.size * 0.5f);
                                    UIRendererGL::Vertex v0 = {x0 + nx, y0 + ny, 0, 0, 0, 0, 0, part.r, part.g, part.b, alpha * 0.2f, 0.0f};
                                    UIRendererGL::Vertex v1 = {x0 - nx, y0 - ny, 0, 0, 0, 0, 0, part.r, part.g, part.b, alpha * 0.2f, 0.0f};
                                    UIRendererGL::Vertex v2 = {x1 - nx, y1 - ny, 0, 0, 0, 0, 0, part.r, part.g, part.b, alpha, 0.0f};
                                    UIRendererGL::Vertex v3 = {x1 + nx, y1 + ny, 0, 0, 0, 0, 0, part.r, part.g, part.b, alpha, 0.0f};
                                    pq.push_back(v0);
                                    pq.push_back(v1);
                                    pq.push_back(v2);
                                    pq.push_back(v0);
                                    pq.push_back(v2);
                                    pq.push_back(v3);
                                }
                            }
                            else if (em.cfg.shape == "rect" || em.cfg.rotate) {
                                float hw = part.size * 0.5f, hh = part.size * 0.5f;
                                float c = cosf(part.angle), s = sinf(part.angle);
                                float x1 = px - hw * c + hh * s, y1 = py - hw * s - hh * c;
                                float x2 = px + hw * c + hh * s, y2 = py + hw * s - hh * c;
                                float x3 = px + hw * c - hh * s, y3 = py + hw * s + hh * c;
                                float x4 = px - hw * c - hh * s, y4 = py - hw * s + hh * c;
                                UIRendererGL::Vertex v0 = {x1, y1, 0, 0, 0, 0, 0, part.r, part.g, part.b, alpha, 0.0f};
                                UIRendererGL::Vertex v1 = {x2, y2, 0, 0, 0, 0, 0, part.r, part.g, part.b, alpha, 0.0f};
                                UIRendererGL::Vertex v2 = {x3, y3, 0, 0, 0, 0, 0, part.r, part.g, part.b, alpha, 0.0f};
                                UIRendererGL::Vertex v3 = {x4, y4, 0, 0, 0, 0, 0, part.r, part.g, part.b, alpha, 0.0f};
                                pq.push_back(v0);
                                pq.push_back(v1);
                                pq.push_back(v2);
                                pq.push_back(v0);
                                pq.push_back(v2);
                                pq.push_back(v3);
                            }
                            else {
                                UIRendererGL::addCircle(pq, px, py, part.size, part.r, part.g, part.b, alpha);
                            }
                        }
                        UIRendererGL::drawQuads(pq, ortho);
                    }
                }
                else if (cmd.type == CMD_SHADER && cmd.elem) {
                    LumeString code = cmd.elem->props.get("code", "");
                    if (!code.empty()) {
                        auto& pass = CustomShaders::get(code);
                        if (pass.valid) {
                            bool isFixed = cmd.elem->props.getBool("fixed", false);
                            float rx = isFixed ? 0.0f : (float)cmd.x;
                            float ry = isFixed ? 0.0f : (float)dy;
                            float rw = isFixed ? (float)w : (float)cmd.w;
                            float rh = isFixed ? (float)h : (float)cmd.h;
                            glUseProgram(pass.prog);
                            glUniformMatrix4fv(pass.uOrtho, 1, GL_FALSE, ortho.m);
                            glUniform2f(pass.uRes, rw, rh);
                            glUniform1f(pass.uTime, (float)getHighResTime());
                            int mx = 0, my = 0;
                            Bindings::get_mouse(&mx, &my);
                            float mouseX = (float)(mx - (int)rx);
                            float mouseY = rh - (float)(my - (int)ry);
                            glUniform2f(pass.uMouse, mouseX, mouseY);
                            glUniform1f(pass.uScroll, isFixed ? 0.0f : (float)currentScroll);
                            glUniform1f(pass.uRadius, (float)cmd.param1);
                            glUniform1f(pass.uOpacity, cmd.floatParam);
                            glUniform4f(pass.uBox, rx, ry, rw, rh);
                            float quadVerts[12] = {
                                rx, ry,
                                rx + rw, ry,
                                rx + rw, ry + rh,
                                rx, ry,
                                rx + rw, ry + rh,
                                rx, ry + rh
                            };
                            glEnable(GL_BLEND);
                            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
                            glBindVertexArray(pass.vao);
                            glBindBuffer(GL_ARRAY_BUFFER, pass.vbo);
                            glBufferData(GL_ARRAY_BUFFER, sizeof(quadVerts), quadVerts, GL_DYNAMIC_DRAW);
                            glDrawArrays(GL_TRIANGLES, 0, 6);
                            glBindBuffer(GL_ARRAY_BUFFER, 0);
                            glBindVertexArray(0);
                            glUseProgram(0);
                        }
                    }
                }
                else if (cmd.type == CMD_ICON && !cmd.text.empty()) {
                    LumeVector<SVGParser::SubPath> paths;
                    float minX, minY, maxX, maxY;
                    SVGParser::parsePath(cmd.text.c_str(), paths, minX, minY, maxX, maxY);
                    float pathW = maxX - minX;
                    float pathH = maxY - minY;
                    if (pathW > 0.001f && pathH > 0.001f && !paths.empty()) {
                        float vb = cmd.elem ? (float)cmd.elem->props.getInt("viewbox", 0) : 0.0f;
                        float scale = (vb > 0.0f) ? ((float)cmd.w / vb) : ((float)cmd.w / (pathW > pathH ? pathW : pathH));
                        float offX = (float)cmd.x - minX * scale + ((float)cmd.w - pathW * scale) * 0.5f;
                        float offY = (float)dy - minY * scale + ((float)cmd.h - pathH * scale) * 0.5f;
                        bool isStroke = cmd.elem ? cmd.elem->props.getBool("stroke", false) : false;
                        float strokeWidth = cmd.elem ? (float)cmd.elem->props.getInt("stroke-width", 2) : 2.0f;
                        float r = cmd.col1.r / 255.0f, g = cmd.col1.g / 255.0f, b = cmd.col1.b / 255.0f, a = cmd.col1.a / 255.0f;
                        if (isStroke) {
                            for (const auto& sp : paths) {
                                if (sp.pts.size() < 2) continue;
                                LumeVector<UIRendererGL::Vertex> lineVerts;
                                lineVerts.reserve(sp.pts.size() + (sp.closed ? 1 : 0));
                                for (const auto& pt : sp.pts) {
                                    lineVerts.push_back({pt.x * scale + offX, pt.y * scale + offY, 0,0,0,0,0, r, g, b, a, 0});
                                }
                                if (sp.closed && !sp.pts.empty()) {
                                    lineVerts.push_back({sp.pts[0].x * scale + offX, sp.pts[0].y * scale + offY, 0,0,0,0,0, r, g, b, a, 0});
                                }
                                UIRendererGL::drawLines(lineVerts, ortho, strokeWidth);
                            }
                        }
                        else {
                            LumeVector<UIRendererGL::Vertex> fanVerts;
                            for (const auto& sp : paths) {
                                if (sp.pts.size() < 3) continue;
                                float anchorX = sp.pts[0].x * scale + offX;
                                float anchorY = sp.pts[0].y * scale + offY;
                                for (size_t i = 1; i < sp.pts.size() - 1; ++i) {
                                    fanVerts.push_back({anchorX, anchorY, 0,0,0,0,0, 1,1,1,1, 0});
                                    fanVerts.push_back({sp.pts[i].x * scale + offX, sp.pts[i].y * scale + offY, 0,0,0,0,0, 1,1,1,1, 0});
                                    fanVerts.push_back({sp.pts[i+1].x * scale + offX, sp.pts[i+1].y * scale + offY, 0,0,0,0,0, 1,1,1,1, 0});
                                }
                            }
                            if (!fanVerts.empty()) {
                                glEnable(GL_STENCIL_TEST);
                                glClear(GL_STENCIL_BUFFER_BIT);
                                glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
                                glStencilFunc(GL_ALWAYS, 0, 0xFF);
                                glStencilOp(GL_KEEP, GL_KEEP, GL_INVERT);
                                UIRendererGL::drawQuads(fanVerts, ortho);
                                glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
                                glStencilFunc(GL_NOTEQUAL, 0, 0xFF);
                                glStencilOp(GL_ZERO, GL_ZERO, GL_ZERO);
                                LumeVector<UIRendererGL::Vertex> coverQuad;
                                UIRendererGL::addRoundedRect(coverQuad, (float)cmd.x, (float)dy, (float)cmd.w, (float)cmd.h, 0.0f, r, g, b, a);
                                UIRendererGL::drawQuads(coverQuad, ortho);
                                glDisable(GL_STENCIL_TEST);
                            }
                        }
                    }
                }
            }
            hits = docHits;
            for (auto& hit : hits) {
                int currentScroll = scrollY;
                if (hit.zIndex != 0) currentScroll = scrollY - (scrollY * hit.zIndex / 10);
                hit.r.top -= currentScroll;
                hit.r.bottom -= currentScroll;
            }
        }
    };
}
Render::Engine g_ren;
LumeString escapeHtp(const char* s) {
    LumeString res;
    if (!s) return res;
    for (int i = 0; s[i]; i++) {
        char c = s[i];
        if (c == '"') res += "\\\"";
        else if (c == '\\') res += "\\\\";
        else if (c != '\r') res += c;
    }
    return res;
}
inline LumeString escapeHtp(const LumeString& s) {
    return escapeHtp(s.c_str());
}
namespace Pages {
    LumeString readF(const LumeString& p) {return fastReadFile(p);}
    LumeString home() {
        auto c = readF("home.htp");
        if (!c.empty()) return c;
        return R"htp(
@page {title:"Lume - Start"; background:"#09090b";}
@block {align:"center"; padding:50; background:"#09090b"; margin:0;
  @br{size:10;}
  @text {id:"logo"; content:"LUME"; size:86; color:"#ff0000"; gradient:"#0000ff"; bold:"true"; align:"center";}
  @br {size:5;}
  @text {content:"The Custom Lightweight Engine"; size:18; color:"#71717a"; italic:"true"; align:"center";}
  @br {size:40;}
  @row {align:"center"; gap:10;
     @input {id:"url_box"; placeholder:"Type address (e.g. about:info or file://...)"; width:420; height:40;}
     @button {id:"btn_go"; content:"Navigate"; width:110; height:40; background:"#27272a"; color:"#fafafa"; border-radius:6; size:15;}
  }
  @br{size:8;}
  @text {id:"search_err"; content:""; size:14; color:"#ef4444"; align:"center";}
}
@block {align:"center"; padding:30; margin:10; background:"#09090b";
    @row {align:"center"; gap:20;
        @column {background:"#18181b"; padding:25; border-radius:10; width:280;
            @text {content:"3D Graphics"; size:20; color:"#fafafa"; bold:"true";}
            @divider {color:"#27272a"; thickness:1; margin:15;}
            @text {content:"Hardware accelerated OpenGL rendering built directly into the UI layer."; size:15; color:"#a1a1aa";}
            @br {size:20;}
            @button {content:"Launch Demo"; width:140; height:35; background:"#3f3f46"; color:"#ffffff"; border-radius:6; url:"about:gldemo";}
            @br {size:30;}
        }
        @column {background:"#18181b"; padding:25; border-radius:10; width:280;
            @text {content:"Native Plugins"; size:20; color:"#fafafa"; bold:"true";}
            @divider {color:"#27272a"; thickness:1; margin:15; }
            @text {content:"Extend functionality using the dynamic C++ DLL system. Build anything."; size:15; color:"#a1a1aa";}
            @br {size:20;}
            @button {content:"View Plugins"; width:140; height:35; background:"#3f3f46"; color:"#ffffff"; border-radius:6; url:"about:plugindemo";}
            @br {size:30;}
        }
    }
    @br {size:20;}
    @row {align:"center"; gap:20;
        @column {background:"#18181b"; padding:25; border-radius:10; width:280;
            @text {content:"About"; size:20; color:"#fafafa"; bold:"true";}
            @divider {color:"#27272a"; thickness:1; margin:15;}
            @text {content:"Learn about the Lua 5.4 integration, HTP tags, and custom networking."; size:15; color:"#a1a1aa";}
            @br {size:20;}
            @button {content:"Read More"; width:140; height:35; background:"#3f3f46"; color:"#ffffff"; border-radius:6; url:"about:info";}
            @br {size:30;}
        }
        @column {background:"#18181b"; padding:25; border-radius:10; width:280;
            @text {content:"WebAssembly"; size:20; color:"#fafafa"; bold:"true";}
            @divider {color:"#27272a"; thickness:1; margin:15;}
            @text {content:"Run compiled C/Rust/Zig bytecode safely inside your pages using the wasm3 interpreter."; size:15; color:"#a1a1aa";}
            @br {size:20;}
            @button {content:"WASM Demo"; width:140; height:35; background:"#3b82f6"; color:"#ffffff"; border-radius:6; url:"about:wasm";}
            @br {size:30;}
        }
    }
}
@script {
    local function hsv_to_hex(h, s, v)
        local c = v * s
        local x = c * (1 - math.abs((h / 60) % 2 - 1))
        local m = v - c
        local r, g, b = 0, 0, 0
        if h < 60 then r, g, b = c, x, 0
        elseif h < 120 then r, g, b = x, c, 0
        elseif h < 180 then r, g, b = 0, c, x
        elseif h < 240 then r, g, b = 0, x, c
        elseif h < 300 then r, g, b = x, 0, c
        else r, g, b = c, 0, x end
        r = math.floor((r + m) * 255)
        g = math.floor((g + m) * 255)
        b = math.floor((b + m) * 255)
        return string.format("#%02X%02X%02X", r, g, b)
    end
    local hue = 0
    local spread = 150
    set_timer(16, function()
        hue = hue + 2
        if hue >= 360 then hue = hue - 360 end
        local hex1 = hsv_to_hex(hue % 360, 1.0, 1.0)
        local hex2 = hsv_to_hex((hue + spread) % 360, 1.0, 1.0)
        set_prop('logo', 'color', hex1)
        set_prop('logo', 'gradient', hex2)
    end)
    local function do_search()
        local query = get_input('url_box')
        if query and query ~= "" then
            set_text('search_err', '')
            navigate(query)
        else
            set_text('search_err', 'Please enter a valid URL')
        end
    end
    on_click('btn_go', do_search)
    on_key_down(function(vk)
        if vk == 13 then do_search() end
    end)
}
)htp";
    }
    LumeString about() {
        auto c = readF("about_browser.htp");
        if (!c.empty()) return c;
        return R"htp(
@page {title:"Lume - About"; background:"#09090b";}
@block {align:"center"; padding:40; background:"#09090b"; margin:0;
  @text {content:"About Lume"; size:46; color:"#fafafa"; bold:"true"; align:"center";}
  @br {size:5;}
  @text {content:"The architecture behind the custom engine."; size:18; color:"#a1a1aa"; italic:"true"; align:"center";}
}
@block {align:"center"; padding:20; margin:0; background:"#09090b";
    @row {align:"center"; gap:20;
        @column {background:"#18181b"; padding:25; border-radius:10; width:300;
            @text {content:"[*] Custom Rendering"; size:20; color:"#fafafa"; bold:"true";}
            @divider {color:"#27272a"; thickness:1; margin:15;}
            @text {content:"No CEF or Chromium overhead. Everything is drawn natively using WinAPI, GDI+, double-buffered rendering, and custom layout algorithms."; size:15; color:"#a1a1aa";}
        }
        @column {background:"#18181b"; padding:25; border-radius:10; width:300;
            @text {content:"[+] Lua 5.4 Powered"; size:20; color:"#fafafa"; bold:"true";}
            @divider {color:"#27272a"; thickness:1; margin:15; }
            @text {content:"Lightweight embedded scripting. Direct bindings to DOM nodes, 2D canvas drawing, high-res frame pacing, and keyboard/mouse events."; size:15; color:"#a1a1aa";}
        }
    }
    @br {size:20;}
    @row {align:"center"; gap:20;
        @column {background:"#18181b"; padding:25; border-radius:10; width:300;
            @text {content:"[>] OpenGL Acceleration"; size:20; color:"#fafafa"; bold:"true";}
            @divider {color:"#27272a"; thickness:1; margin:15;}
            @text {content:"Hardware-accelerated 3D viewports embedded into the document with relative mouse capture, fullscreen support, and OBJ/BBModel loaders."; size:15; color:"#a1a1aa";}
        }
        @column {background:"#18181b"; padding:25; border-radius:10; width:300;
            @text {content:"[~] Native Plugin System"; size:20; color:"#fafafa"; bold:"true";}
            @divider {color:"#27272a"; thickness:1; margin:15;}
            @text {content:"Dynamic C++ DLL architecture. Extend the browser with custom tags, custom page format engines, and low-level system integrations."; size:15; color:"#a1a1aa";}
        }
    }
    @br {size:20;}
    @row {align:"center"; gap:20;
        @column {background:"#18181b"; padding:25; border-radius:10; width:300;
            @text {content:"[#] WebAssembly Runtime"; size:20; color:"#fafafa"; bold:"true";}
            @divider {color:"#27272a"; thickness:1; margin:15;}
            @text {content:"Sandboxed execution via the wasm3 interpreter. Run compiled C, Rust, or Zig bytecode safely inside your HTP pages."; size:15; color:"#a1a1aa";}
        }
        @column {background:"#18181b"; padding:25; border-radius:10; width:300;
            @text {content:"[@] Network & WinHTTP"; size:20; color:"#fafafa"; bold:"true";}
            @divider {color:"#27272a"; thickness:1; margin:15;}
            @text {content:"Native async HTTP/HTTPS client with SSL validation, background streaming downloads, and support for pluggable protocol handlers."; size:15; color:"#a1a1aa";}
        }
    }
    @br {size:40;}
    @button {content:"Back to Home"; width:180; height:40; background:"#27272a"; color:"#fafafa"; border-radius:6; url:"about:home"; size:15;}
}
)htp";
    }
    LumeString glDemo() {
        return R"htp(
@page {title:"Lume - Modern 3D Engine"; background:"#09090b";}
@block {align:"center"; padding:30; background:"#09090b"; margin:0;
  @text {content:"312 (Core Profile)"; size:36; color:"#fafafa"; bold:"true"; align:"center";}
  @br {size:5;}
  @text {content:"Powered by GLSL Shaders & Hardware Vertex Buffer Objects (VBO/VAO)"; size:15; color:"#10b981"; align:"center";}
}
@block {align:"center"; padding:0; margin:10; background:"#09090b";
  @column {align:"center"; background:"#18181b"; padding:25; border-radius:12; width:650;
    @glcanvas {id:"gl1"; width:600; height:400; border-color:"#27272a";}
    @br {size:20;}
    @row {align:"center"; gap:20;
      @button {id:"btn_spin"; content:"Toggle Animation"; width:160; height:35; background:"#3f3f46"; color:"#ffffff"; border-radius:6;}
      @text {id:"gl_status"; content:"Status: Animated"; size:15; color:"#10b981"; width:150;}
    }
  }
  @br {size:30;}
  @button {content:"Back to Home"; width:180; height:40; background:"#27272a"; color:"#fafafa"; border-radius:6; url:"about:home"; size:15;}
}
@script {
  local vs_code = [[
    #version 330 core
    layout(location = 0) in vec3 aPos;
    layout(location = 1) in vec3 aCol;
    out vec3 vColor;
    uniform mat4 uMVP;
    void main() {
        vColor = aCol;
        gl_Position = uMVP * vec4(aPos, 1.0);
    }
  ]]
  local fs_code = [[
    #version 330 core
    in vec3 vColor;
    out vec4 FragColor;
    void main() {
        FragColor = vec4(vColor, 1.0);
    }
  ]]
  local prog = nil
  local mesh = nil
  local animating = true
  local rot = 0
  local function init_gl()
    if not gl_available() then return end
    if not gl_begin_render('gl1', 600, 400) then return end
    prog = gl_create_program(vs_code, fs_code)
    local vertices = {
       0, 1.2, 0,    1.0, 0.2, 0.5,
      -1, 0,   1,    0.2, 0.8, 1.0,
       1, 0,   1,    0.8, 0.1, 0.9,
       0, 1.2, 0,    1.0, 0.2, 0.5,
       1, 0,   1,    0.8, 0.1, 0.9,
       1, 0,  -1,    0.1, 0.9, 0.5,
       0, 1.2, 0,    1.0, 0.2, 0.5,
       1, 0,  -1,    0.1, 0.9, 0.5,
      -1, 0,  -1,    0.9, 0.8, 0.1,
       0, 1.2, 0,    1.0, 0.2, 0.5,
      -1, 0,  -1,    0.9, 0.8, 0.1,
      -1, 0,   1,    0.2, 0.8, 1.0,
       0,-1.2, 0,    0.1, 0.5, 0.9,
       1, 0,   1,    0.8, 0.1, 0.9,
      -1, 0,   1,    0.2, 0.8, 1.0,
       0,-1.2, 0,    0.1, 0.5, 0.9,
       1, 0,  -1,    0.1, 0.9, 0.5,
       1, 0,   1,    0.8, 0.1, 0.9,
       0,-1.2, 0,    0.1, 0.5, 0.9,
      -1, 0,  -1,    0.9, 0.8, 0.1,
       1, 0,  -1,    0.1, 0.9, 0.5,
       0,-1.2, 0,    0.1, 0.5, 0.9,
      -1, 0,   1,    0.2, 0.8, 1.0,
      -1, 0,  -1,    0.9, 0.8, 0.1
    }
    mesh = gl_create_mesh(vertices, nil, 6)
    gl_end_render('gl1')
  end
  local function render()
    if not gl_available() then return end
    local curW, curH = 600, 400
    if is_fullscreen() then curW, curH = get_window_size() end
    if curH == 0 then curH = 1 end
    if not gl_begin_render('gl1', curW, curH) then return end
    if not prog or not mesh then init_gl() end
    if not prog or not mesh then gl_end_render('gl1') return end
    gl_viewport(0, 0, curW, curH)
    gl_clear(0.04, 0.04, 0.06, 1)
    gl_enable(GL_DEPTH_TEST)
    if animating then rot = rot + 1.5 end
    local proj = mat4_perspective(45, curW / curH, 0.1, 100)
    local view = mat4_lookat(0, 2, 5, 0, 0, 0, 0, 1, 0)
    local model = mat4_rotate_y(rot)
    local vp = mat4_mul(proj, view)
    local mvp = mat4_mul(vp, model)
    gl_use_program(prog)
    gl_uniform_mat4(prog, "uMVP", mvp)
    gl_draw_mesh(mesh)
    gl_end_render('gl1')
    gl_refresh('gl1')
  end
  init_gl()
  local tid = set_timer(16, render)
  on_click('btn_spin', function()
    animating = not animating
    set_text('gl_status', animating and "Status: Animated" or "Status: Paused")
  end)
  on_key_down(function(vk)
    if vk == VK_F11 then
        fullscreen_canvas('gl1', not is_fullscreen())
    end
  end)
}
)htp";
    }
    LumeString pluginDemo() {
        return R"htp(
@page {title:"Lume - Plugins"; background:"#09090b";}
@block {align:"center"; padding:30; background:"#09090b"; margin:0;
  @text {content:"Native DLL Integrations"; size:36; color:"#fafafa"; bold:"true"; align:"center";}
  @br {size:5;}
  @text {content:"Dynamically loaded C++ extensions with direct memory and OS API access."; size:15; color:"#71717a"; align:"center";}
}
@block {align:"center"; padding:0; margin:10; background:"#09090b";
  @row {align:"center"; gap:20;
    @column {background:"#18181b"; padding:25; border-radius:12; width:320;
      @text {content:"1. Plugin Status"; size:20; color:"#3b82f6"; bold:"true";}
      @divider {color:"#27272a"; thickness:1; margin:15;}
      @text {content:"Drop 'sysmon.dll' into /plugins/ folder and enable it via Menu -> Plugins."; size:14; color:"#a1a1aa";}
      @br {size:20;}
      @button {id:"btn_load_plg"; content:"Check Status"; width:220; height:35; background:"#2563eb"; color:"#ffffff"; border-radius:6;}
      @br {size:10;}
      @text {id:"plg_status"; content:"Status: Checking..."; size:13; color:"#f59e0b";}
    }
    @column {background:"#18181b"; padding:25; border-radius:12; width:320;
      @text {content:"2. Hardware Monitor"; size:20; color:"#10b981"; bold:"true";}
      @divider {color:"#27272a"; thickness:1; margin:15;}
      @row {align:"left"; gap:10;
        @text {content:"CPU Usage:"; size:14; color:"#a1a1aa"; width:90;}
        @text {id:"txt_cpu"; content:"0%"; size:15; color:"#fafafa"; bold:"true";}
      }
      @br {size:5;}
      @row {align:"left"; gap:10;
        @text {content:"RAM Free:"; size:14; color:"#a1a1aa"; width:90;}
        @text {id:"txt_ram"; content:"0 MB"; size:15; color:"#fafafa"; bold:"true";}
      }
      @br {size:15;}
      @glcanvas {id:"gl_graph"; width:270; height:80; border-color:"#27272a";}
    }
  }
  @br {size:30;}
  @button {content:"Back to Home"; width:180; height:40; background:"#27272a"; color:"#fafafa"; border-radius:6; url:"about:home"; size:15;}
}
@script {
  local history = {}
  for i=1, 50 do history[i] = 0 end
  local prog = nil
  local mesh = nil
  local curOrtho = nil
  local function init_gl()
    local vs = [[
        #version 330 core
        layout(location = 0) in vec3 aPos;
        uniform mat4 uMVP;
        void main() {gl_Position = uMVP * vec4(aPos, 1.0);}
    ]]
    local fs = [[
        #version 330 core
        uniform vec4 uColor;
        out vec4 FragColor;
        void main() {FragColor = uColor;}
    ]]
    prog = gl_create_program(vs, fs)
  end
  local function draw_graph()
    if not gl_available() then return end
    if not gl_begin_render('gl_graph', 270, 80) then return end
    if not prog then init_gl() end
    gl_viewport(0, 0, 270, 80)
    gl_clear(0.06, 0.06, 0.08, 1)
    curOrtho = mat4_ortho(0, 50, 0, 100, -1, 1)
    gl_use_program(prog)
    local verts = {}
    for i=1, 50 do
        table.insert(verts, i)
        table.insert(verts, history[i])
        table.insert(verts, 0)
    end
    if mesh then gl_delete_mesh(mesh) end
    mesh = gl_create_mesh(verts, nil, 3)
    local mvp = mat4_transform(curOrtho, 0, 0, 0, 1, 1, 1, 0, 0)
    gl_uniform_mat4(prog, "uMVP", mvp)
    gl_uniform_4f(prog, "uColor", 0.1, 0.8, 0.5, 1.0)
    gl_draw_mesh(mesh, GL_LINE_STRIP)

    gl_end_render('gl_graph') 
    gl_refresh('gl_graph')
  end
  local timer_id = nil
  local function check_plugin()
    if is_loaded_plugin("sysmon") then
      set_text('plg_status', 'Status: Loaded & Active!')
      set_prop('plg_status', 'color', '#10b981')
      if sysmon_get_cpu and not timer_id then
         timer_id = set_timer(200, function()
             local cpu = sysmon_get_cpu()
             local ram = sysmon_get_ram()
             set_text('txt_cpu', math.floor(cpu) .. "%")
             set_text('txt_ram', math.floor(ram) .. " MB")
             for i=1, 49 do history[i] = history[i+1] end
             history[50] = cpu
             draw_graph()
         end)
      end
    else
      set_text('plg_status', 'Status: Disabled (Enable in Menu -> Plugins)')
      set_prop('plg_status', 'color', '#f59e0b')
    end
  end
  on_click('btn_load_plg', check_plugin)
  check_plugin()
  draw_graph()
}
)htp";
    }
    LumeString wasmDemo() {
        return R"htp(
@page {title:"Lume - WebAssembly"; background:"#09090b";}
@block {align:"center"; padding:40; background:"#09090b"; margin:0;
  @text {content:"WebAssembly Engine"; size:36; color:"#fafafa"; bold:"true"; align:"center";}
  @br {size:5;}
  @text {content:"Native C/Rust performance directly in your HTP pages."; size:15; color:"#71717a"; align:"center";}
}
@block {align:"center"; padding:30; margin:10; background:"#18181b"; border-radius:12;
  @text {content:"Calculate via WASM Module"; size:20; color:"#10b981"; bold:"true"; align:"center";}
  @divider {color:"#27272a"; thickness:1; margin:15;}
  @row {align:"center"; gap:15;
    @input {id:"num_a"; placeholder:"Number A"; width:100; height:35;}
    @text {content:"+"; size:24; color:"#fafafa"; width:30; align:"center";}
    @input {id:"num_b"; placeholder:"Number B"; width:100; height:35;}
    @button {id:"btn_calc"; content:"="; width:50; height:35; background:"#3b82f6"; color:"#ffffff"; border-radius:6;}
    @text {id:"result"; content:"?"; size:24; color:"#f59e0b"; bold:"true"; width:120; align:"center";}
  }

  @br {size:30;}
  @button {content:"Back to Home"; width:180; height:40; background:"#27272a"; color:"#fafafa"; border-radius:6; url:"about:home"; size:15;}
}
@script {
  local wasm_bytes = "\x00\x61\x73\x6d\x01\x00\x00\x00\x01\x07\x01\x60\x02\x7f\x7f\x01\x7f\x03\x02\x01\x00\x07\x07\x01\x03\x61\x64\x64\x00\x00\x0a\x09\x01\x07\x00\x20\x00\x20\x01\x6a\x0b"
  local mod_id = wasm_load_raw(wasm_bytes)
  on_click('btn_calc', function()
    if not mod_id then
      set_text('result', "ERR")
      return
    end
    local val_a = tonumber(get_input('num_a')) or 0
    local val_b = tonumber(get_input('num_b')) or 0
    local res = wasm_call(mod_id, "add", val_a, val_b)
    set_text('result', tostring(res))
  end)
}
)htp";
    }
    LumeString error(const LumeString& e, const LumeString& u) {
        return "@page{title:\"Error\";background:#1a0000;}\n"
            "@block{align:center;padding:40;margin:30;background:#2a1010;border-radius:10;\n"
            "  @text{content:\"Error\";size:32;color:#ff4444;bold:true; align:\"center\";}\n"
            "  @br{size:15;}\n"
            "  @text{content:\"" + escapeHtp(e) + "\";size:16;color:#ff8888; align:\"center\";}\n"
            "  @text{content:\"" + escapeHtp(u) + "\";size:14;color:#aa6666; align:\"center\";}\n"
            "  @br{size:20;}\n"
            "  @button{content:\"Back to Home\";url:\"about:home\";background:\"#ff4444\";color:\"#ffffff\";size:16;width:150;height:40;border-radius:6;}\n}\n";
    }
}
LumeString buildTextHtp(const LumeString& rawText) {
    LumeString htp = "@page {title:\"Text Document\"; background:\"#1e1e1e\";}\n";
    htp += "@column {padding:15; background:\"#1e1e1e\"; align:\"left\";}\n";
    size_t pos = 0;
    const size_t MAX_LINE_CHUNK = 256;
    while (pos < rawText.length()) {
        size_t next = rawText.find('\n', pos);
        LumeString line = (next == LumeString::npos) ? rawText.substr(pos) : rawText.substr(pos, next - pos);
        pos = (next == LumeString::npos) ? rawText.length() : next + 1;
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) line.pop_back();
        if (line.empty()) {
            htp += "  @br {size:10;}\n";
            continue;
        }
        size_t linePos = 0;
        while (linePos < line.length()) {
            size_t take = line.length() - linePos;
            if (take > MAX_LINE_CHUNK) take = MAX_LINE_CHUNK;
            LumeString chunk = line.substr(linePos, take);
            linePos += take;
            LumeString escaped;
            escaped.reserve(chunk.length() * 2);
            for (char c : chunk) {
                if (c == '"') escaped += "\\\"";
                else if (c == '\\') escaped += "\\\\";
                else if (c == '{') escaped += "\\{";
                else if (c == '}') escaped += "\\}";
                else if ((unsigned char)c >= 32 || c == '\t') escaped += c;
            }
            if (!escaped.empty()) {
                htp += "  @text {content:\"" + escaped + "\"; size:13; color:\"#d4d4d8\"; font:\"Consolas\";}\n";
            }
        }
    }
    htp += "}\n";
    return htp;
}
static LumePair<LumeString, LumeString> formatMarkdownInline(LumeString text) {
    bool bold = false, italic = false;
    if (text.find("**") != LumeString::npos && text.rfind("**") != text.find("**")) {
        bold = true;
        size_t pos;
        while ((pos = text.find("**")) != LumeString::npos) text.erase(pos, 2);
    }
    else if (text.find("*") != LumeString::npos && text.rfind("*") != text.find("*")) {
        italic = true;
        size_t pos;
        while ((pos = text.find("*")) != LumeString::npos) text.erase(pos, 1);
    }
    LumeString props;
    if (bold) props += "bold:\"true\"; ";
    if (italic) props += "italic:\"true\"; ";
    return LumePair<LumeString, LumeString>(text, props);
}

LumeString parseMarkdown(const LumeString& mdText) {
    LumeString htp = "@page {title:\"Markdown Document\"; background:\"#09090b\";}\n";
    htp += "@column {padding:20; background:\"#09090b\"; align:\"left\";}\n";
    bool inCodeBlock = false;
    bool inDetails = false;
    bool inList = false;
    size_t pos = 0;
    while (pos < mdText.length()) {
        size_t next = mdText.find('\n', pos);
        LumeString line = (next == LumeString::npos) ? mdText.substr(pos) : mdText.substr(pos, next - pos);
        pos = (next == LumeString::npos) ? mdText.length() : next + 1;
        if (!line.empty() && line.back() == '\r') line.pop_back();

        if (line.empty()) {
            if (inList) {
                htp += "  }\n";
                inList = false;
            }
            if (!inCodeBlock) htp += "  @br {size:10;}\n";
            continue;
        }
        if (line.find("```") == 0) {
            if (inList) {
                htp += "  }\n";
                inList = false;
            }
            inCodeBlock = !inCodeBlock;
            if (inCodeBlock) htp += "  @block {background:\"#1e1e1e\"; padding:10; border-radius:6; margin:5; align:\"left\";\n";
            else htp += "  }\n";
            continue;
        }
        if (inCodeBlock) {
            htp += "    @text {content:\"" + escapeHtp(line) + "\"; size:14; color:\"#cccccc\"; font:\"Consolas\";}\n";
            continue;
        }
        if (line.find("<details>") != LumeString::npos) {
            if (inList) {
                htp += "  }\n";
                inList = false;
            }
            inDetails = true;
            htp += "  @block {background:\"#18181b\"; padding:15; border-radius:8; margin:5; align:\"left\";\n";
            continue;
        }
        if (line.find("</details>") != LumeString::npos) {
            inDetails = false;
            htp += "  }\n";
            continue;
        }
        if (inDetails && line.find("<summary>") != LumeString::npos) {
            size_t s1 = line.find("<summary>") + 9;
            size_t s2 = line.find("</summary>");
            LumeString summary = (s2 != LumeString::npos) ? line.substr(s1, s2 - s1) : line.substr(s1);
            htp += "    @text {content:\"► " + escapeHtp(summary) + "\"; size:16; color:\"#10b981\"; bold:\"true\";}\n";
            htp += "    @divider {color:\"#27272a\"; thickness:1; margin:5;}\n";
            continue;
        }
        int hLevel = 0;
        while (hLevel < line.length() && line[hLevel] == '#') hLevel++;
        if (hLevel > 0 && hLevel <= 6 && line[hLevel] == ' ') {
            if (inList) {
                htp += "  }\n";
                inList = false;
            }
            LumeString text = line.substr(hLevel + 1);
            int size = 32 - (hLevel * 3);
            htp += "  @text {content:\"" + escapeHtp(text) + "\"; size:" + lume_to_string(size) + "; color:\"#ffffff\"; bold:\"true\";}\n";
            if (hLevel <= 2) htp += "  @divider {color:\"#3f3f46\"; thickness:1; margin:8;}\n";
            continue;
        }
        if (line.find("* ") == 0 || line.find("- ") == 0) {
            if (!inList) {
                htp += "  @list {\n";
                inList = true;
            }
            auto fmt = formatMarkdownInline(line.substr(2));
            htp += "    @item {content:\"" + escapeHtp(fmt.first) + "\"; size:15; color:\"#d4d4d8\"; " + fmt.second + "}\n";
            continue;
        }
        if (inList) {
            htp += "  }\n";
            inList = false;
        }
        auto fmt = formatMarkdownInline(line);
        htp += "  @text {content:\"" + escapeHtp(fmt.first) + "\"; size:15; color:\"#a1a1aa\"; " + fmt.second + "}\n";
    }
    if (inList) {
        htp += "  }\n";
        inList = false;
    }
    htp += "}\n";
    return htp;
}
void updateTabTitle(int idx);
void processLCFG(const LumeString& content, const LumeString& lcfgUrl);
namespace Extensions {
    struct ManifestV2 {
        LumeString id;
        LumeString name;
        LumeString version;
        LumeString author;
        LumeString description;
        LumeString matches;
        LumeString formats;
        bool allow_http = false;
        bool enabled = true;
        LumeString folderPath;
        LumeVector<LumePair<LumeString, LumeString>> scripts;
    };
    static LumeVector<ManifestV2> g_extensions;
    LumeWString getExtDir() {
        wchar_t ep[MAX_PATH] = {};
        GetModuleFileNameW(nullptr, ep, MAX_PATH);
        LumeWString dir = ep;
        auto ls = dir.find_last_of(L"\\/");
        dir = (ls != LumeWString::npos) ? dir.substr(0, ls + 1) : L".\\";
        LumeWString ed = dir + L"extensions\\";
        CreateDirectoryW(ed.c_str(), nullptr);
        return ed;
    }
    static bool matchPattern(const char* pat, const char* str) {
        while (*pat) {
            if (*pat == '*') {
                pat++;
                if (!*pat) return true;
                while (*str) {
                    if (matchPattern(pat, str)) return true;
                    str++;
                }
                return false;
            }
            if (*pat != *str && *pat != '?') return false;
            pat++; str++;
        }
        return *str == '\0';
    }
    static bool urlMatchesRule(const LumeString& ruleList, const LumeString& url) {
        if (ruleList.empty() || ruleList == "*") return true;
        size_t pos = 0;
        while (pos < ruleList.length()) {
            size_t comma = ruleList.find(',', pos);
            LumeString rule = (comma == LumeString::npos) ? ruleList.substr(pos) : ruleList.substr(pos, comma - pos);
            pos = (comma == LumeString::npos) ? ruleList.length() : comma + 1;
            while (!rule.empty() && (rule.front() == ' ' || rule.front() == '\t')) rule.erase(rule.begin());
            while (!rule.empty() && (rule.back() == ' ' || rule.back() == '\t')) rule.pop_back();
            if (matchPattern(rule.c_str(), url.c_str())) return true;
            if (rule.find("://*.") != LumeString::npos) {
                LumeString altRule = rule;
                size_t starDot = altRule.find("*.");
                altRule.erase(starDot, 2);
                if (matchPattern(altRule.c_str(), url.c_str())) return true;
            }
        }
        return false;
    }
    static bool formatMatchesRule(const LumeString& formatList, const LumeString& currentFormat) {
        if (formatList.empty() || formatList == "*") return true;
        size_t pos = 0;
        while (pos < formatList.length()) {
            size_t comma = formatList.find(',', pos);
            LumeString f = (comma == LumeString::npos) ? formatList.substr(pos) : formatList.substr(pos, comma - pos);
            pos = (comma == LumeString::npos) ? formatList.length() : comma + 1;
            while (!f.empty() && (f.front() == ' ' || f.front() == '\t')) f.erase(f.begin());
            while (!f.empty() && (f.back() == ' ' || f.back() == '\t')) f.pop_back();
            if (fast_streq(f.c_str(), currentFormat.c_str())) return true;
        }
        return false;
    }
    void scan() {
        LumeMap<LumeString, bool> prevEnabled;
        for (const auto& ext : g_extensions) {
            prevEnabled[ext.id] = ext.enabled;
        }
        g_extensions.clear();
        LumeWString baseDir = getExtDir();
        WIN32_FIND_DATAW fd = {};
        HANDLE hf = FindFirstFileW((baseDir + L"*").c_str(), &fd);
        if (hf == INVALID_HANDLE_VALUE) return;
        do {
            if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
                lstrcmpW(fd.cFileName, L".") != 0 && lstrcmpW(fd.cFileName, L"..") != 0) {
                LumeWString extFolder = baseDir + fd.cFileName + L"\\";
                LumeWString manifestPath = extFolder + L"manifest.lcfg";
                LumeString content = fastReadFile(wstring_to_utf8(manifestPath).c_str());
                if (!content.empty()) {
                    ManifestV2 m;
                    m.id = wstring_to_utf8(fd.cFileName);
                    m.name = m.id;
                    m.folderPath = wstring_to_utf8(extFolder);
                    m.formats = "*";
                    auto it = prevEnabled.find(m.id);
                    if (it != prevEnabled.end()) {
                        m.enabled = it->second;
                    }
                    else {
                        m.enabled = true;
                    }
                    LumeString section = "";
                    size_t pos = 0;
                    while (pos < content.length()) {
                        size_t next = content.find('\n', pos);
                        LumeString line = (next == LumeString::npos) ? content.substr(pos) : content.substr(pos, next - pos);
                        pos = (next == LumeString::npos) ? content.length() : next + 1;
                        if (!line.empty() && line.back() == '\r') line.pop_back();
                        while (!line.empty() && (line.front() == ' ' || line.front() == '\t')) line.erase(line.begin());
                        while (!line.empty() && (line.back() == ' ' || line.back() == '\t')) line.pop_back();
                        if (line.empty() || line[0] == ';' || line.find("//") == 0) continue;
                        if (line.front() == '[' && line.back() == ']') {
                            section = line.substr(1, line.length() - 2);
                            continue;
                        }
                        size_t eq = line.find('=');
                        if (eq != LumeString::npos) {
                            LumeString key = line.substr(0, eq);
                            LumeString val = line.substr(eq + 1);
                            while (!key.empty() && (key.back() == ' ' || key.back() == '\t')) key.pop_back();
                            while (!val.empty() && (val.front() == ' ' || val.front() == '\t' || val.front() == '"')) val.erase(val.begin());
                            while (!val.empty() && (val.back() == ' ' || val.back() == '\t' || val.back() == '"')) val.pop_back();
                            if (section == "scripts") {
                                m.scripts.push_back({key, val});
                            }
                            else {
                                if (key == "name") m.name = val;
                                else if (key == "version") m.version = val;
                                else if (key == "author") m.author = val;
                                else if (key == "description") m.description = val;
                                else if (key == "matches") m.matches = val;
                                else if (key == "formats" || key == "engines") m.formats = val;
                                else if (key == "http") m.allow_http = (val == "true" || val == "1");
                                else {
                                    m.scripts.push_back({key, val});
                                }
                            }
                        }
                    }
                    g_extensions.push_back(m);
                }
            }
        } while (FindNextFileW(hf, &fd));
        FindClose(hf);
    }
    void runForUrl(const LumeString& url, const LumeString& pageFormat) {
        for (auto& ext : g_extensions) {
            if (!ext.enabled) continue;
            if (!formatMatchesRule(ext.formats, pageFormat)) continue;
            if (!urlMatchesRule(ext.matches, url)) continue;
            bool canHttp = g_opt_ext_http && ext.allow_http;
            bool prevHttp = g_opt_lua_http;
            for (const auto& s : ext.scripts) {
                LumeString lang = s.first;
                LumeString filename = s.second;
                LumeString fullPath = ext.folderPath + filename;
                LumeString code = fastReadFile(fullPath.c_str());
                if (code.empty()) continue;
                if (lang == "lua") {
                    if (!Script::g_L) continue;
                    lua_pushstring(Script::g_L, url.c_str());
                    lua_setglobal(Script::g_L, "CURRENT_URL");
                    lua_pushstring(Script::g_L, pageFormat.c_str());
                    lua_setglobal(Script::g_L, "PAGE_FORMAT");

                    if (!canHttp) g_opt_lua_http = false;
                    Script::exec(code.c_str());
                    g_opt_lua_http = prevHttp;
                }
                else {
                    auto it = Plugins::g_scriptEngines.find(lang);
                    if (it != Plugins::g_scriptEngines.end() && it->second) {
                        it->second(code.c_str());
                    }
                }
            }
        }
    }
}
void loadContent(const LumeString& content, const LumeString& url, bool isInternalHtp = false) {
    LumeString cleanUrl = url;
    bool forceRaw = extractFlag(cleanUrl, "!raw");
    bool forceHtp = extractFlag(cleanUrl, "!htp");
    LumeString ext_check;
    auto dot_check = cleanUrl.find_last_of('.');
    if (dot_check != LumeString::npos) {
        ext_check = cleanUrl.substr(dot_check);
        CharLowerBuffA(&ext_check[0], (DWORD)ext_check.length());
    }
    if (!isInternalHtp && ext_check == ".lcfg" && !forceRaw) {
        processLCFG(content, url);
        return;
    }
    LumeString finalContent = content;
    LumeString displayUrl = cleanUrl;
    if (Plugins::g_activeCustomEngine) {
        if (Plugins::g_activeCustomPageContext && Plugins::g_activeCustomEngine->free_page) {
            Plugins::g_activeCustomEngine->free_page(Plugins::g_activeCustomPageContext);
        }
        Plugins::g_activeCustomEngine = nullptr;
    }
    if (Plugins::g_activeProtocol) {
        if (Plugins::g_activeCustomPageContext && Plugins::g_activeProtocol->free_page) {
            Plugins::g_activeProtocol->free_page(Plugins::g_activeCustomPageContext);
        }
        Plugins::g_activeProtocol = nullptr;
    }
    Plugins::g_activeCustomPageContext = nullptr;
    Script::reset();
    Script::init();
    LumeString scheme = displayUrl.substr(0, displayUrl.find("://"));
    if (Plugins::g_protocols.find(scheme) != Plugins::g_protocols.end() && !content.empty() && content[0] >= '0' && content[0] <= '9') {
        unsigned long long ptrVal = 0;
        for (char c : content) {
            if (c >= '0' && c <= '9') ptrVal = ptrVal * 10 + (c - '0');
        }
        Plugins::g_activeProtocol = &Plugins::g_protocols[scheme];
        Plugins::g_activeCustomPageContext = (void*)ptrVal;
        g_curUrl = url;
        g_ren.setScroll(0);
        if (g_tabIdx == ::g_selectedTab) {
            SetWindowTextU(g_mainWnd, (LumeString("Lume [") + scheme + LumeString("] - ") + displayUrl).c_str());
            SetWindowTextU(g_addressBar, url.c_str());
        }
        LumeString clean = displayUrl;
        size_t schemePos = clean.find("://");
        if (schemePos != LumeString::npos) clean = clean.substr(schemePos + 3);
        while (!clean.empty() && clean.back() == '/') clean.pop_back();
        size_t lastSlash = clean.find_last_of("/\\");
        LumeString pageName = (lastSlash != LumeString::npos) ? clean.substr(lastSlash + 1) : clean;
        if (pageName.empty()) pageName = scheme;
        g_doc.title = "[" + scheme + "] " + pageName;
        updateTabTitle(g_tabIdx);
        invalidateDOM();
        Extensions::runForUrl(displayUrl, scheme);
        return;
    }
    LumeString ext;
    auto dot = displayUrl.find_last_of('.');
    if (dot != LumeString::npos) {
        ext = displayUrl.substr(dot);
        CharLowerBuffA(&ext[0], (DWORD)ext.length());
    }
    auto customEngineIt = Plugins::g_customPages.find(ext);
    if (!isInternalHtp && !forceHtp && !forceRaw && customEngineIt != Plugins::g_customPages.end()) {
        Plugins::g_activeCustomEngine = &customEngineIt->second;
        Plugins::g_activeCustomPageContext = Plugins::g_activeCustomEngine->load_page(displayUrl.c_str(), content.c_str(), content.length());
        g_curUrl = url;
        g_ren.setScroll(0);
        if (g_tabIdx == ::g_selectedTab) {
            SetWindowTextU(g_mainWnd, (LumeString("Lume (Custom Render) - ") + displayUrl).c_str());
            SetWindowTextU(g_addressBar, url.c_str());
        }
        LumeString pageName = displayUrl;
        auto lastSlash = pageName.find_last_of("/\\");
        if (lastSlash != LumeString::npos && lastSlash + 1 < pageName.length()) {
            pageName = pageName.substr(lastSlash + 1);
        }
        g_doc.title = pageName;
        updateTabTitle(g_tabIdx);
        invalidateDOM();
        LumeString fmtName = (ext.length() > 1 && ext[0] == '.') ? ext.substr(1) : ext;
        Extensions::runForUrl(displayUrl, fmtName);
        return;
    }
    bool isText = false;
    if (!isInternalHtp) {
        if (forceRaw) {
            isText = true;
        }
        else if (!forceHtp) {
            LumeString path = displayUrl;
            auto q = path.find('?'); if (q != LumeString::npos) path = path.substr(0, q);
            auto slash = path.find_last_of('/'); if (slash != LumeString::npos) path = path.substr(slash + 1);
            if (!path.empty()) {
                auto p_dot = path.find_last_of('.');
                if (p_dot == LumeString::npos) isText = true;
                else {
                    LumeString p_ext = path.substr(p_dot);
                    CharLowerBuffA(&p_ext[0], (DWORD)p_ext.length());
                    if (p_ext == ".txt" || p_ext == ".json" || p_ext == ".log" || p_ext == ".cpp" || p_ext == ".h") isText = true;
                    else if (p_ext == ".md") {
                        finalContent = parseMarkdown(content);
                        isText = false;
                    }
                    else if (p_ext == ".wasm") {
                        finalContent = "@page{title:\"WASM Module\";background:\"#09090b\";}@block{align:\"center\";padding:50;@text{content:\"WebAssembly Binary Module\";size:30;color:\"#10b981\";bold:\"true\";}@br{size:10;}@text{content:\"Size: " + lume_to_string(content.size()) + " bytes\";size:16;color:\"#a1a1aa\";}}";
                        isText = false;
                    }
                }
            }
        }
        if (isText) finalContent = buildTextHtp(content);
    }
    Plugins::checkDynamicUnloads(displayUrl);
    HTP::Parser p;
    g_doc = p.parse(finalContent);
    g_domIdMap.clear();
    HTP::indexDomTree(g_doc.root);
    g_curUrl = url;
    g_ren.setScroll(0);
    struct Runner {
        void run(LumeSharedPtr<HTP::Elem> e) {
            if (!e) return;
            if (!g_opt_noscript && e->type == HTP::EType::SCRIPT && !e->scriptCode.empty()) {
                LumeString lang = e->props.get("lang", "lua");
                if (lang == "lua") Script::exec(e->scriptCode.c_str());
                else {
                    auto it = Plugins::g_scriptEngines.find(lang);
                    if (it != Plugins::g_scriptEngines.end() && it->second) it->second(e->scriptCode.c_str());
                    else OutputDebugStringA(("Lume Engine: Unknown script language '" + lang + "'\n").c_str());
                }
            }
            for (auto& c : e->children) run(c);
        }
    } runner;
    runner.run(g_doc.root);
    Extensions::runForUrl(displayUrl, isText ? "text" : "htp");
    if (g_tabIdx == ::g_selectedTab) {
        SetWindowTextU(g_mainWnd, (g_doc.title + " - Lume").c_str());
        SetWindowTextU(g_addressBar, url.c_str());
    }
    void syncActiveTabState();
    syncActiveTabState();
    invalidateDOM();
    updateTabTitle(g_tabIdx);
    HWND hVp = PageViewportGL::getHwnd();
    if (hVp) {
        InvalidateRect(hVp, nullptr, FALSE);
        UpdateWindow(hVp);
    }
}
namespace LCFG {
    struct Config {
        LumeVector<LumeString> plugins;
        LumeString mainFile;
    };
    bool isSafeLocalTarget(const LumeString& file) {
        if (file.empty()) return false;
        if (file.find("http://") == 0 || file.find("https://") == 0 || file.find("file://") == 0) return false;
        if (file.find("..") != LumeString::npos) return false;
        if (file.find(":\\") != LumeString::npos || file.find(":/") != LumeString::npos) return false;
        if (file[0] == '/' || file[0] == '\\') return false;
        return true;
    }
    Config parse(const LumeString& text) {
        Config cfg;
        LumeString section = "";
        size_t pos = 0;
        while (pos < text.length()) {
            size_t next = text.find('\n', pos);
            LumeString line = (next == LumeString::npos) ? text.substr(pos) : text.substr(pos, next - pos);
            pos = (next == LumeString::npos) ? text.length() : next + 1;
            if (!line.empty() && line.back() == '\r') line.pop_back();
            size_t start = 0;
            while (start < line.length() && (line[start] == ' ' || line[start] == '\t')) start++;
            if (start > 0) line = line.substr(start);
            while (!line.empty() && (line.back() == ' ' || line.back() == '\t')) line.pop_back();
            if (line.empty() || line.find("//") == 0) continue;
            if (line[0] == '[' && line.back() == ']') {
                section = line.substr(1, line.length() - 2);
                continue;
            }
            if (section == "plugins") {
                size_t commentPos = line.find(" //");
                if (commentPos != LumeString::npos) line = line.substr(0, commentPos);
                while (!line.empty() && (line.back() == ' ' || line.back() == '\t')) line.pop_back();
                if (!line.empty()) cfg.plugins.push_back(line);
            }
            else if (section == "main") {
                if (line.find("file") == 0) {
                    size_t eq = line.find('=');
                    if (eq != LumeString::npos) {
                        LumeString val = line.substr(eq + 1);
                        size_t vStart = 0;
                        while (vStart < val.length() && (val[vStart] == ' ' || val[vStart] == '\t' || val[vStart] == '"')) vStart++;
                        val = val.substr(vStart);

                        size_t commentPos = val.find(" //");
                        if (commentPos != LumeString::npos) val = val.substr(0, commentPos);

                        while (!val.empty() && (val.back() == ' ' || val.back() == '\t' || val.back() == '"')) val.pop_back();
                        cfg.mainFile = val;
                    }
                }
            }
        }
        return cfg;
    }
}
void processLCFG(const LumeString& content, const LumeString& lcfgUrl) {
    LCFG::Config cfg = LCFG::parse(content);
    if (!LCFG::isSafeLocalTarget(cfg.mainFile)) {
        loadContent(Pages::error("Security Error: Target file must be local and relative (no absolute paths or external URLs).", cfg.mainFile), lcfgUrl, true);
        return;
    }
    LumeString loadingHtp = "@page{title:\"Loading App...\";background:\"#09090b\";}@block{align:\"center\";padding:60;margin:20;background:\"#18181b\";border-radius:10;@text{content:\"Downloading required engines/plugins...\";size:22;color:\"#3b82f6\";bold:\"true\";}@br{size:15;}@text{content:\"Please wait.\";size:15;color:\"#a1a1aa\";}}";
    loadContent(loadingHtp, lcfgUrl, true);
    LumeThread::RunAsync([cfg, lcfgUrl]() {
        LumeString targetUrl = resolveUrl(cfg.mainFile, lcfgUrl);
        LumeString* deferredUrl = new LumeString(targetUrl);
        PostMessage(g_mainWnd, WM_NAVIGATE_DEFERRED, (WPARAM)deferredUrl, 0);
    });
}
void loadFile(const LumeString& fp) {
    LumeString originalUrl = fp;
    LumeString path = fp;
    extractFlag(path, "!raw");
    extractFlag(path, "!htp");
    if (path.length() > 7 && path.substr(0, 7) == "file://") {
        wchar_t outPathW[MAX_PATH];
        DWORD lenW = MAX_PATH;
        LumeWString wpath = utf8_to_wstring(path);
        if (PathCreateFromUrlW(wpath.c_str(), outPathW, &lenW, 0) == S_OK) {
            path = wstring_to_utf8(outPathW);
        }
        else {
            path = path.substr(7);
            if (!path.empty() && path[0] == '/') path = path.substr(1);
        }
    }
    LumeString content = fastReadFile(path);
    if (content.empty()) {
        loadContent(Pages::error("Not found", path), originalUrl, true);
        return;
    }
    loadContent(content, originalUrl);
    setStatus("Loaded: " + path);
}
static void navInternal(const LumeString& c, const LumeString& nu) {
    g_hist.push_back(nu);
    if (g_hist.size() > 50) {
        g_hist.erase(g_hist.begin());
        if (g_histPos > 0) g_histPos--;
    }
    g_histPos = (int)g_hist.size() - 1;
    loadContent(c, nu, true);
    setStatus("Ready");
}
void navigateTo(const LumeString& url) {
    g_currentNavId++;
    int myNavId = g_currentNavId;
    LumeString rawUrl = url;
    LumeString flags = "";
    if (extractFlag(rawUrl, "!raw")) {
        flags = " !raw";
    }
    else if (extractFlag(rawUrl, "!htp")) {
        flags = " !htp";
    }
    LumeString u = resolveUrl(rawUrl, g_curUrl);
    LumeString urlWithFlags = u + flags;
    if (g_histPos >= 0 && g_histPos < (int)g_hist.size() - 1)
        g_hist.resize(g_histPos + 1);
    if (u.find("about:") == 0) {
        LumeString pageAlias = u.substr(6);
        if (pageAlias.empty() || pageAlias == "blank") pageAlias = "home";
        LumeString customPath = Themes::getThemePagePath(pageAlias);
        if (!customPath.empty()) {
            LumeString content = fastReadFile(customPath);
            if (!content.empty()) {
                navInternal(content, u);
                return;
            }
        }
    }
    if (u == "about:home" || u == "about:blank" || u.empty()) {
        navInternal(Pages::home(), "about:home");
        return;
    }
    if (u == "about:info") {
        navInternal(Pages::about(), u);
        return;
    }
    if (u == "about:gldemo") {
        navInternal(Pages::glDemo(), u);
        return;
    }
    if (u == "about:plugindemo") {
        navInternal(Pages::pluginDemo(), u);
        return;
    }
    if (u == "about:wasm") {
        navInternal(Pages::wasmDemo(), u);
        return;
    }
    if (u.length() > 7 && u.substr(0, 7) == "file://") {
        g_hist.push_back(urlWithFlags);
        g_histPos = (int)g_hist.size() - 1;
        loadFile(urlWithFlags);
        return;
    }
    if (u.find("://") == LumeString::npos) {
        if (GetFileAttributesA(u.c_str()) != INVALID_FILE_ATTRIBUTES) {
            g_hist.push_back("file://" + urlWithFlags);
            g_histPos = (int)g_hist.size() - 1;
            loadFile("file://" + urlWithFlags);
            return;
        }
        if (u.find("about:") == 0) {
            loadContent(Pages::error("Page not found in theme or engine", u), urlWithFlags, true);
            return;
        }
        u = "http://" + u;
        urlWithFlags = u + flags;
    }
    LumeString scheme = u.substr(0, u.find("://"));
    auto protoIt = Plugins::g_protocols.find(scheme);
    if (protoIt != Plugins::g_protocols.end()) {
        setStatus("Loading via plugin...");
        LumeThread::RunAsync([u, urlWithFlags, myNavId, scheme]() {
            auto handler = Plugins::g_protocols[scheme];
            void* ctx = handler.fetch_and_parse(u.c_str());
            PendingPage pp;
            pp.url = urlWithFlags;
            pp.navId = myNavId;
            if (ctx) {
                if (handler.render_page != NULL) {
                    char ptrStr[64];
                    wsprintfA(ptrStr, "%I64u", (unsigned __int64)ctx);
                    pp.body = ptrStr;
                }
                else {
                    pp.body = (const char*)ctx;
                    if (handler.free_page) handler.free_page(ctx);
                }
            }
            else {
                pp.error = true;
                pp.body = Pages::error("Protocol plugin failed to fetch/parse", u);
            }
            {
                LumeLockGuard<LumeMutex> lock(g_pageMutex);
                g_pendingPages.push_back(pp);
            }
            PostMessage(g_mainWnd, WM_PAGE_LOADED, 0, 0);
        });
        return;
    }
    if ((u.length() > 7 && u.substr(0, 7) == "http://") || (u.length() > 8 && u.substr(0, 8) == "https://")) {
        setStatus("Loading...");
        LumeThread::RunAsync([u, urlWithFlags, myNavId]() {
            auto r = Net::fetch(Net::URL::parse(u), true);
            PendingPage pp;
            pp.url = urlWithFlags;
            pp.navId = myNavId;
            if (r.ok && !r.body.empty()) {
                pp.body = r.body;
            }
            else {
                pp.error = true;
                pp.body = Pages::error(r.error, u);
            }
            {
                LumeLockGuard<LumeMutex> lock(g_pageMutex);
                g_pendingPages.push_back(pp);
            }
            PostMessage(g_mainWnd, WM_PAGE_LOADED, 0, 0);
        });
        return;
    }
    loadContent(Pages::error("Unknown protocol", u), urlWithFlags, true);
}
void histNav(const LumeString& u) {
    LumeString cleanU = u;
    if (cleanU.length() > 5 && cleanU.substr(cleanU.length() - 5) == " !raw") cleanU = cleanU.substr(0, cleanU.length() - 5);
    else if (cleanU.length() > 5 && cleanU.substr(cleanU.length() - 5) == " !htp") cleanU = cleanU.substr(0, cleanU.length() - 5);
    g_currentNavId++;
    int myNavId = g_currentNavId;
    if (cleanU == "about:home") loadContent(Pages::home(), u, true);
    else if (cleanU == "about:info") loadContent(Pages::about(), u, true);
    else if (cleanU == "about:gldemo") loadContent(Pages::glDemo(), u, true);
    else if (cleanU == "about:plugindemo") loadContent(Pages::pluginDemo(), u, true);
    else if (cleanU == "about:wasm") loadContent(Pages::wasmDemo(), u, true);
    else if (cleanU.length() > 7 && cleanU.substr(0, 7) == "file://") loadFile(u);
    else {
        LumeString scheme = cleanU.substr(0, cleanU.find("://"));
        auto protoIt = Plugins::g_protocols.find(scheme);
        if (protoIt != Plugins::g_protocols.end()) {
            setStatus("Loading history via plugin...");
            LumeThread([cleanU, u, myNavId, scheme]() {
                auto handler = Plugins::g_protocols[scheme];
                void* ctx = handler.fetch_and_parse(cleanU.c_str());
                PendingPage pp;
                pp.url = u;
                pp.navId = myNavId;
                pp.isHistoryNav = true;
                if (ctx) {
                    if (handler.render_page != NULL) {
                        char ptrStr[64];
                        wsprintfA(ptrStr, "%I64u", (unsigned __int64)ctx);
                        pp.body = ptrStr;
                    }
                    else {
                        pp.body = (const char*)ctx;
                        if (handler.free_page) handler.free_page(ctx);
                    }
                }
                else {
                    pp.error = true;
                    pp.body = Pages::error("Protocol plugin failed to fetch/parse", cleanU);
                }
                {
                    LumeLockGuard<LumeMutex> lock(g_pageMutex);
                    g_pendingPages.push_back(pp);
                }
                PostMessage(g_mainWnd, WM_PAGE_LOADED, 0, 0);
            }).detach();
            return;
        }
        setStatus("Loading history...");
        LumeThread([cleanU, u, myNavId]() {
            auto r = Net::fetch(Net::URL::parse(cleanU), true);
            PendingPage pp;
            pp.url = u;
            pp.navId = myNavId;
            pp.isHistoryNav = true;
            if (r.ok) pp.body = r.body;
            else {
                pp.error = true;
                pp.body = Pages::error(r.error, cleanU);
            }
            {
                LumeLockGuard<LumeMutex> lock(g_pageMutex);
                g_pendingPages.push_back(pp);
            }
            PostMessage(g_mainWnd, WM_PAGE_LOADED, 0, 0);
        }).detach();
    }
}
void goBack() {
    if (g_histPos > 0) {
        g_histPos--;
        histNav(g_hist[g_histPos]);
    }
}
void goFwd() {
    if (g_histPos < (int)g_hist.size() - 1) {
        g_histPos++;
        histNav(g_hist[g_histPos]);
    }
}
#define ID_TAB_BASE 4000
#define ID_NEW_TAB 4100
HWND g_tabControl = nullptr;
WNDPROC g_origTabProc = nullptr;
struct TabContext {
    int id = 0;
    LumeString curUrl;
    HTP::Doc doc;
    int scrollY = 0;
    LumeVector<LumeString> history;
    int histPos = -1;
    int currentNavId = 0;
    LumeMap<LumeString, LumeSharedPtr<HTP::Elem>> domIdMap;
    lua_State* L = nullptr;
    int keyDownRef = -1;
    LumeMap<int, int> timerRefs;
    LumeMap<LumeString, int> canvasClickRefs;
    LumeMap<LumeString, Bindings::InputState> inputs;
    LumeMap<LumeString, LumeString> texts;
    LumeMap<LumeString, int> offsets_y;
    LumeMap<LumeString, float> shimmer_offsets;
    LumeMap<LumeString, LumeAction> clicks;
    LumeMap<LumeString, LumeAction> rightClicks;
    LumeMap<LumeString, Bindings::SliderState> sliders;
    LumeMap<LumeString, bool> toggles;
    LumeString focusId;
    bool keyPressed[256] = {false};
    bool keyReleased[256] = {false};
    LumeMap<LumeString, LumeSharedPtr<GLCanvas::GLView>> views;
    LumeMap<int, ModernGL::Mesh> meshes;
    LumeMap<int, GLuint> programs;
    LumeMap<int, WasmEngine::Instance> wasmInstances;
    CustomPageHandler* activeCustomEngine = nullptr;
    CustomProtocolHandler* activeProtocol = nullptr;
    void* activeCustomPageContext = nullptr;
    TabContext(int tabId = 0) : id(tabId) {}
    ~TabContext() {cleanup();}
    void saveCurrentState() {
        curUrl = g_curUrl;
        doc = g_doc;
        scrollY = g_ren.getScroll();
        history = g_hist;
        histPos = g_histPos;
        currentNavId = g_currentNavId;
        domIdMap = HTP::g_domIdMap;
        L = Script::g_L;
        keyDownRef = Script::g_keyDownRef;
        timerRefs = Script::g_timerRefs;
        canvasClickRefs = Script::g_canvasClickRefs;
        inputs = Bindings::g_inputs;
        texts = Bindings::g_texts;
        offsets_y = Bindings::g_offsets_y;
        shimmer_offsets = Bindings::g_shimmer_offsets;
        clicks = Bindings::g_clicks;
        rightClicks = Bindings::g_rightClicks;
        sliders = Bindings::g_sliders;
        toggles = Bindings::g_toggles;
        focusId = Bindings::g_focusId;
        memcpy(keyPressed, Bindings::g_keyPressed, sizeof(keyPressed));
        memcpy(keyReleased, Bindings::g_keyReleased, sizeof(keyReleased));
        views = GLCanvas::g_views;
        meshes = ModernGL::g_meshes;
        programs = ModernGL::g_programs;
        wasmInstances = WasmEngine::instances;
        activeCustomEngine = Plugins::g_activeCustomEngine;
        activeProtocol = Plugins::g_activeProtocol;
        activeCustomPageContext = Plugins::g_activeCustomPageContext;
    }
    void restoreState() {
        g_curUrl = curUrl;
        g_doc = doc;
        g_ren.setScroll(scrollY);
        g_hist = history;
        g_histPos = histPos;
        g_currentNavId = currentNavId;
        HTP::g_domIdMap = domIdMap;
        Script::g_L = L;
        Script::g_keyDownRef = keyDownRef;
        Script::g_timerRefs = timerRefs;
        Script::g_canvasClickRefs = canvasClickRefs;
        Bindings::g_inputs = inputs;
        Bindings::g_texts = texts;
        Bindings::g_offsets_y = offsets_y;
        Bindings::g_shimmer_offsets = shimmer_offsets;
        Bindings::g_clicks = clicks;
        Bindings::g_rightClicks = rightClicks;
        Bindings::g_sliders = sliders;
        Bindings::g_toggles = toggles;
        Bindings::g_focusId = focusId;
        memcpy(Bindings::g_keyPressed, keyPressed, sizeof(keyPressed));
        memcpy(Bindings::g_keyReleased, keyReleased, sizeof(keyReleased));
        GLCanvas::g_views = views;
        ModernGL::g_meshes = meshes;
        ModernGL::g_programs = programs;
        WasmEngine::instances = wasmInstances;
        Plugins::g_activeCustomEngine = activeCustomEngine;
        Plugins::g_activeProtocol = activeProtocol;
        Plugins::g_activeCustomPageContext = activeCustomPageContext;
        g_domDirty = true;
        g_contentDirty = true;
        g_renderPending = true;
    }
    void cleanup() {
        if (activeCustomEngine && activeCustomPageContext && activeCustomEngine->free_page) {
            activeCustomEngine->free_page(activeCustomPageContext);
        }
        if (activeProtocol && activeCustomPageContext && activeProtocol->free_page) {
            activeProtocol->free_page(activeCustomPageContext);
        }
        activeCustomEngine = nullptr;
        activeProtocol = nullptr;
        activeCustomPageContext = nullptr;
        for (auto& kv : timerRefs) {
            KillTimer(g_mainWnd, kv.first);
            if (L) luaL_unref(L, LUA_REGISTRYINDEX, kv.second);
        }
        timerRefs.clear();
        for (auto& kv : canvasClickRefs) {
            if (L) luaL_unref(L, LUA_REGISTRYINDEX, kv.second);
        }
        canvasClickRefs.clear();
        if (keyDownRef != -1 && L) {
            luaL_unref(L, LUA_REGISTRYINDEX, keyDownRef);
            keyDownRef = -1;
        }
        if (Script::g_L == L) {
            Script::g_L = nullptr;
        }
        if (L) {
            lua_close(L);
            L = nullptr;
        }
        if (PageViewportGL::makeCurrent()) {
            for (auto& kv : views) {
                auto& v = kv.second;
                if (v && v->valid) {
                    if (v->colorTex) glDeleteTextures(1, &v->colorTex);
                    if (v->depthRbo) glDeleteRenderbuffers(1, &v->depthRbo);
                    if (v->fbo) glDeleteFramebuffers(1, &v->fbo);
                    v->valid = false;
                }
            }
            for (auto& kv : meshes) {
                if (kv.second.vao) glDeleteVertexArrays(1, &kv.second.vao);
                if (kv.second.vbo) glDeleteBuffers(1, &kv.second.vbo);
                if (kv.second.ebo) glDeleteBuffers(1, &kv.second.ebo);
            }
            for (auto& kv : programs) {
                if (kv.second && glDeleteProgram) glDeleteProgram(kv.second);
            }
            wglMakeCurrent(nullptr, nullptr);
        }
        views.clear();
        meshes.clear();
        programs.clear();
        for (auto& kv : wasmInstances) {
            if (kv.second.runtime) m3_FreeRuntime(kv.second.runtime);
        }
        wasmInstances.clear();
        domIdMap.clear();
    }
};
static LumeVector<TabContext*> g_tabs;
void Plugins::reboot() {
    g_onResetCallbacks.clear();
    g_frameCallbacks.clear();
    g_scriptEngines.clear();
    g_protocols.clear();
    g_customTags.clear();
    g_customPages.clear();
    for (size_t i = 0; i < g_tabs.size(); i++) {
        TabContext* tab = g_tabs[i];
        if (tab->activeCustomEngine && tab->activeCustomPageContext) {
            SAFE_PLUGIN_CALL(
                tab->activeCustomEngine->free_page(tab->activeCustomPageContext),
                "Crash intercepted in plugin free_page!"
            );
        }
        if (tab->activeProtocol && tab->activeCustomPageContext) {
            tab->activeProtocol->free_page(tab->activeCustomPageContext);
        }
        tab->activeCustomEngine = nullptr;
        tab->activeProtocol = nullptr;
        tab->activeCustomPageContext = nullptr;
    }
}
static int g_selectedTabIdx = 0;
static int g_nextTabId = 1;
TabContext* g_activeTab = nullptr;
static int g_tabScrollX = 0;
static const int MIN_TAB_WIDTH = 140;
void syncActiveTabState() {
    if (g_tabIdx >= 0 && g_tabIdx < (int)g_tabs.size() && g_tabs[g_tabIdx]) {
        g_tabs[g_tabIdx]->saveCurrentState();
    }
}
void updateTabTitle(int idx) {
    if (idx < 0 || idx >= (int)g_tabs.size()) return;
    if (idx == g_tabIdx && g_mainWnd) {
        LumeString title = g_doc.title.empty() ? g_curUrl : g_doc.title;
        if (title.empty()) title = "New Tab";
        SetWindowTextU(g_mainWnd, (title + " - Lume").c_str());
    }
    if (g_mainWnd) InvalidateRect(g_mainWnd, nullptr, FALSE);
}
void switchTab(int index) {
    if (index < 0 || index >= (int)g_tabs.size()) return;
    if (index == g_tabIdx) return;
    if (g_tabIdx >= 0 && g_tabIdx < (int)g_tabs.size()) {
        g_tabs[g_tabIdx]->saveCurrentState();
    }
    releaseMouse();
    if (g_fullscreenCanvas) exitFullscreenCanvas();
    g_tabIdx = index;
    g_selectedTab = index;
    g_selectedTabIdx = index;
    g_tabs[index]->restoreState();
    memset(Bindings::g_keyPressed, 0, sizeof(Bindings::g_keyPressed));
    memset(Bindings::g_keyReleased, 0, sizeof(Bindings::g_keyReleased));
    if (g_mainWnd) {
        SetWindowTextU(g_addressBar, g_curUrl.c_str());
        LumeString title = g_doc.title.empty() ? g_curUrl : g_doc.title;
        if (title.empty()) title = "New Tab";
        SetWindowTextU(g_mainWnd, (title + " - Lume").c_str());
        invalidateDOM();
        InvalidateRect(g_mainWnd, nullptr, FALSE);
    }
}
void createNewTab(const LumeString& targetUrl) {
    if (!g_tabs.empty() && g_tabIdx >= 0 && g_tabIdx < (int)g_tabs.size()) {
        g_tabs[g_tabIdx]->saveCurrentState();
    }
    TabContext* newTab = new TabContext(g_nextTabId++);
    g_tabs.push_back(newTab);
    g_tabIdx = (int)g_tabs.size() - 1;
    g_selectedTab = g_tabIdx;
    g_selectedTabIdx = g_tabIdx;
    newTab->restoreState();
    RECT cr = {};
    if (g_mainWnd) GetClientRect(g_mainWnd, &cr);
    int fixedTabW = Themes::g_theme.tab_width;
    if (fixedTabW < MIN_TAB_WIDTH) fixedTabW = MIN_TAB_WIDTH;
    int totalRibbonWidth = (int)g_tabs.size() * (fixedTabW + 2) + 32;
    int visibleTabBarW = cr.right - 54 - 8;
    if (totalRibbonWidth > visibleTabBarW) {
        g_tabScrollX = totalRibbonWidth - visibleTabBarW;
    }
    else {
        g_tabScrollX = 0;
    }
    navigateTo(targetUrl);
}
void closeTab(int index) {
    if (index < 0 || index >= (int)g_tabs.size()) return;
    if (g_tabs.size() <= 1) {
        PostQuitMessage(0);
        return;
    }
    TabContext* tabToClose = g_tabs[index];
    for (auto& kv : tabToClose->timerRefs) {
        KillTimer(g_mainWnd, kv.first);
    }
    tabToClose->timerRefs.clear();
    MSG msg;
    while (PeekMessage(&msg, g_mainWnd, WM_TIMER, WM_TIMER, PM_REMOVE)) {
        if (msg.wParam == IDT_FRAME_PACING) {
            PostMessage(g_mainWnd, WM_TIMER, IDT_FRAME_PACING, 0);
            break;
        }
    }
    bool closingActive = (index == g_tabIdx);
    g_tabs.erase(g_tabs.begin() + index);
    delete tabToClose;
    if (closingActive) {
        if (g_tabIdx >= (int)g_tabs.size()) {
            g_tabIdx = (int)g_tabs.size() - 1;
        }
        g_selectedTab = g_tabIdx;
        g_selectedTabIdx = g_tabIdx;
        g_tabs[g_tabIdx]->restoreState();
    }
    else {
        if (index < g_tabIdx) {
            g_tabIdx--;
            g_selectedTab = g_tabIdx;
            g_selectedTabIdx = g_tabIdx;
        }
    }
    memset(Bindings::g_keyPressed, 0, sizeof(Bindings::g_keyPressed));
    memset(Bindings::g_keyReleased, 0, sizeof(Bindings::g_keyReleased));
    if (g_mainWnd) {
        SetWindowTextU(g_addressBar, g_curUrl.c_str());
        LumeString title = g_doc.title.empty() ? g_curUrl : g_doc.title;
        if (title.empty()) title = "New Tab";
        SetWindowTextU(g_mainWnd, (title + " - Lume").c_str());
        invalidateDOM();
        InvalidateRect(g_mainWnd, nullptr, FALSE);
    }
}
namespace PageViewportGL {
    static HWND  s_hwnd = nullptr;
    static HDC   s_hdc = nullptr;
    static HGLRC s_hglrc = nullptr;
    static int   s_w = 0, s_h = 0;
    static const wchar_t* kViewportClassName = L"LumePageViewportGL";
    inline bool makeCurrent() {
        if (!s_hdc || !s_hglrc) return false;
        return wglMakeCurrent(s_hdc, s_hglrc) == TRUE;
    }
    inline void swap() {
        if (s_hdc) SwapBuffers(s_hdc);
        wglMakeCurrent(nullptr, nullptr);
    }
    inline void renderPageGL() {
        if (!makeCurrent()) return;
        int w = s_w;
        int h = s_h;
        if (w <= 0 || h <= 0) {
            wglMakeCurrent(nullptr, nullptr);
            return;
        }
        if (Plugins::g_activeCustomEngine && Plugins::g_activeCustomPageContext && Plugins::g_activeCustomEngine->render_page) {
            Plugins::g_activeCustomEngine->render_page(Plugins::g_activeCustomPageContext, s_hdc, w, h, g_ren.getScroll());
            swap();
            return;
        }
        if (g_domDirty || g_ren.lastW != w) {
            HDC screenDC = GetDC(s_hwnd);
            g_ren.updateLayout(screenDC, w, g_doc);
            ReleaseDC(s_hwnd, screenDC);
            g_domDirty = false;
        }
        g_ren.drawToScreen(nullptr, w, h);
        swap();
    }
    static LRESULT CALLBACK ViewportWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
        switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            BeginPaint(hwnd, &ps);
            renderPageGL();
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_MOUSEMOVE: {
            TRACKMOUSEEVENT tme = { sizeof(tme), TME_LEAVE, hwnd, 0 };
            TrackMouseEvent(&tme);
            POINT pt = { GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
            int offsetY = g_fullscreenCanvas ? 0 : TOOLBAR_H;
            SendMessage(g_mainWnd, msg, wp, MAKELPARAM(pt.x, pt.y + offsetY));
            return 0;
        }
        case WM_MOUSELEAVE: {
            if (HTP::HTPStyle::g_hoveredElem || HTP::HTPStyle::g_activeElem) {
                HTP::HTPStyle::g_hoveredElem = nullptr;
                HTP::HTPStyle::g_activeElem = nullptr;
                invalidateDOM();
            }
            return 0;
        }
        case WM_LBUTTONDOWN:
        case WM_RBUTTONDOWN:
        case WM_MBUTTONDOWN:
        case WM_LBUTTONUP:
        case WM_RBUTTONUP:
        case WM_MBUTTONUP: {
            POINT pt = { GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
            int offsetY = g_fullscreenCanvas ? 0 : TOOLBAR_H;
            SendMessage(g_mainWnd, msg, wp, MAKELPARAM(pt.x, pt.y + offsetY));
            return 0;
        }
        case WM_MOUSEWHEEL:
            SendMessage(g_mainWnd, WM_MOUSEWHEEL, wp, lp);
            return 0;
        case WM_SETFOCUS:
            if (g_mainWnd) SetFocus(g_mainWnd);
            return 0;
        }
        return DefWindowProcW(hwnd, msg, wp, lp);
    }
    inline bool init(HWND hParent, HINSTANCE hInst) {
        WNDCLASSEXW wc = {};
        wc.cbSize = sizeof(wc);
        wc.style = CS_OWNDC | CS_HREDRAW | CS_VREDRAW;
        wc.lpfnWndProc = ViewportWndProc;
        wc.hInstance = hInst;
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        wc.lpszClassName = kViewportClassName;
        RegisterClassExW(&wc);

        s_hwnd = CreateWindowExW(0, kViewportClassName, L"",
            WS_CHILD | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | WS_VISIBLE,
            0, TOOLBAR_H, 100, 100, hParent, nullptr, hInst, nullptr);
        if (!s_hwnd) return false;
        s_hdc = GetDC(s_hwnd);
        PIXELFORMATDESCRIPTOR pfd = {};
        pfd.nSize = sizeof(pfd);
        pfd.nVersion = 1;
        pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
        pfd.iPixelType = PFD_TYPE_RGBA;
        pfd.cColorBits = 32;
        pfd.cDepthBits = 24;
        pfd.cStencilBits = 8;
        int pf = ChoosePixelFormat(s_hdc, &pfd);
        SetPixelFormat(s_hdc, pf, &pfd);
        HGLRC tempRC = wglCreateContext(s_hdc);
        wglMakeCurrent(s_hdc, tempRC);
        if (wglCreateContextAttribsARB) {
            int attribs[] = {
                WGL_CONTEXT_MAJOR_VERSION_ARB, 3,
                WGL_CONTEXT_MINOR_VERSION_ARB, 3,
                WGL_CONTEXT_PROFILE_MASK_ARB, WGL_CONTEXT_CORE_PROFILE_BIT_ARB,
                0
            };
            s_hglrc = wglCreateContextAttribsARB(s_hdc, nullptr, attribs);
        }
        if (!s_hglrc) s_hglrc = tempRC;
        else {
            wglMakeCurrent(nullptr, nullptr);
            wglDeleteContext(tempRC);
        }
        wglMakeCurrent(nullptr, nullptr);
        return (s_hglrc != nullptr);
    }
    inline void resize(int w, int h) {
        s_w = w;
        s_h = h;
        if (s_hwnd) {
            int topY = g_fullscreenCanvas ? 0 : TOOLBAR_H;
            MoveWindow(s_hwnd, 0, topY, w, h, TRUE);
        }
    }
    inline void shutdown() {
        if (s_hglrc) {
            wglMakeCurrent(nullptr, nullptr);
            wglDeleteContext(s_hglrc);
            s_hglrc = nullptr;
        }
        if (s_hdc && s_hwnd) {
            ReleaseDC(s_hwnd, s_hdc);
            s_hdc = nullptr;
        }
        if (s_hwnd) {
            DestroyWindow(s_hwnd);
            s_hwnd = nullptr;
        }
    }
    inline HWND getHwnd() {
        return s_hwnd;
    }
    inline HDC getDC() {
        return s_hdc;
    }
}
void cleanupBackbuffer() {
    PageViewportGL::shutdown();
}
WNDPROC g_origAddr = 0;
LRESULT CALLBACK AddrProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_KEYDOWN && w == VK_RETURN) {
        wchar_t b[2048] = {};
        GetWindowTextW(h, b, 2048);
        navigateTo(wstring_to_utf8(b));
        return 0;
    }
    if (m == WM_CHAR && w == VK_RETURN) return 0;
    return CallWindowProcW(g_origAddr, h, m, w, l);
}
#define IDM_CONSOLE 1099
#define IDM_CONSOLE_CLEAR 6001
#define IDM_EDIT_UNDO 6002
#define IDM_EDIT_CUT 6003
#define IDM_EDIT_COPY 6004
#define IDM_EDIT_PASTE 6005
#define IDM_EDIT_DELETE 6006
#define IDM_EDIT_SELECTALL 6007
#define IDM_EDIT_RTL 6008
#define IDM_EDIT_SHOWUNICODE 6009
#define IDM_UNICODE_BASE 6100
static LumeVector<LumeString> g_consoleLogs;
static LumeVector<LumeString> g_consoleHistory;
static int g_consoleHistoryIdx = -1;
static HWND g_consoleWnd = nullptr;
static HWND g_consoleEdit = nullptr;
static HWND g_consoleInput = nullptr;
static WNDPROC g_origConsoleEditProc = nullptr;
static WNDPROC g_origConsoleInputProc = nullptr;
static HBRUSH g_hBrConsoleBg = nullptr;
static HBRUSH g_hBrConsoleInputBg = nullptr;
static bool g_showUnicodeChars = false;
struct UnicodeControlDef {
    const wchar_t* menuText;
    const wchar_t* charCode;
};
static const UnicodeControlDef g_unicodeChars[] = {
    {L"LRM\tLeft-to-right mark", L"\x200E"},
    {L"RLM\tRight-to-left mark", L"\x200F"},
    {L"ZWJ\tZero width joiner", L"\x200D"},
    {L"ZWNJ\tZero width non-joiner", L"\x200C"},
    {L"LRE\tStart of left-to-right embedding", L"\x202A"},
    {L"RLE\tStart of right-to-left embedding", L"\x202B"},
    {L"LRO\tStart of left-to-right override", L"\x202D"},
    {L"RLO\tStart of right-to-left override", L"\x202E"},
    {L"PDF\tPop directional formatting", L"\x202C"},
    {L"NADS\tActivate national digit shapes", L"\x206E"},
    {L"NODS\tDeactivate national digit shapes", L"\x206F"},
    {L"ASS\tActivate symmetric swapping", L"\x206A"},
    {L"ISS\tDeactivate symmetric swapping", L"\x206B"},
    {L"IAFS\tInhibit Arabic form shaping", L"\x206C"},
    {L"AAFS\tActivate Arabic form shaping", L"\x206D"},
    {L"RS\tRecord Separator (Block separator)", L"\x001E"},
    {L"US\tUnit Separator (Segment separator)", L"\x001F"}
};
static void stripMenuGutter(HMENU hMenu) {
    MENUINFO mi = { sizeof(mi) };
    mi.fMask = MIM_STYLE;
    mi.dwStyle = MNS_NOCHECK;
    SetMenuInfo(hMenu, &mi);
}
LRESULT CALLBACK ConsoleEditProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_KEYDOWN) {
        bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
        if (ctrl && (wp == 'A' || wp == 'a')) {
            SendMessage(hwnd, EM_SETSEL, 0, -1);
            return 0;
        }
        if (ctrl && (wp == 'C' || wp == 'c')) {
            SendMessage(hwnd, WM_COPY, 0, 0);
            return 0;
        }
    }
    else if (msg == WM_CONTEXTMENU) {
        HMENU hMenu = CreatePopupMenu();
        stripMenuGutter(hMenu);
        AppendMenuW(hMenu, MF_STRING, IDM_EDIT_COPY, L"Copy\tCtrl+C");
        AppendMenuW(hMenu, MF_STRING, IDM_EDIT_SELECTALL, L"Select all\tCtrl+A");
        AppendMenuW(hMenu, MF_SEPARATOR, 0, NULL);
        LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
        UINT rtlFlag = (exStyle & WS_EX_RTLREADING) ? MF_CHECKED : MF_UNCHECKED;
        AppendMenuW(hMenu, MF_STRING | rtlFlag, IDM_EDIT_RTL, L"Right to left reading order");
        AppendMenuW(hMenu, MF_SEPARATOR, 0, NULL);
        AppendMenuW(hMenu, MF_STRING, IDM_CONSOLE_CLEAR, L"Clear Console");
        POINT pt = {GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
        if (pt.x == -1 && pt.y == -1) {
            RECT r; GetWindowRect(hwnd, &r);
            pt.x = r.left + 15; pt.y = r.top + 15;
        }
        int cmd = TrackPopupMenu(hMenu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_LEFTALIGN | TPM_TOPALIGN, pt.x, pt.y, 0, hwnd, NULL);
        DestroyMenu(hMenu);

        if (cmd == IDM_CONSOLE_CLEAR) {
            g_consoleLogs.clear();
            SetWindowTextW(hwnd, L"");
        }
        else if (cmd == IDM_EDIT_COPY) {
            SendMessage(hwnd, WM_COPY, 0, 0);
        }
        else if (cmd == IDM_EDIT_SELECTALL) {
            SendMessage(hwnd, EM_SETSEL, 0, -1);
        }
        else if (cmd == IDM_EDIT_RTL) {
            SetWindowLongPtrW(hwnd, GWL_EXSTYLE, exStyle ^ WS_EX_RTLREADING);
            InvalidateRect(hwnd, NULL, TRUE);
        }
        return 0;
    }
    return CallWindowProcW(g_origConsoleEditProc, hwnd, msg, wp, lp);
}
LRESULT CALLBACK ConsoleInputProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_KEYDOWN) {
        bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
        bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
        if (wp == VK_RETURN) {
            if (shift || ctrl) {
                SendMessageW(hwnd, EM_REPLACESEL, TRUE, (LPARAM)L"\r\n");
                return 0;
            }
            int len = GetWindowTextLengthW(hwnd);
            if (len > 0) {
                wchar_t* wbuf = (wchar_t*)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, (len + 1) * sizeof(wchar_t));
                if (wbuf) {
                    GetWindowTextW(hwnd, wbuf, len + 1);
                    LumeString cmd = wstring_to_utf8(wbuf);
                    HeapFree(GetProcessHeap(), 0, wbuf);

                    if (!cmd.empty()) {
                        g_consoleHistory.push_back(cmd);
                        g_consoleHistoryIdx = (int)g_consoleHistory.size();

                        consoleLog(LumeString("> ") + cmd);
                        Script::exec(cmd.c_str());
                        SetWindowTextW(hwnd, L"");
                    }
                }
            }
            return 0;
        }
        else if (wp == VK_UP && (ctrl || GetWindowTextLengthW(hwnd) == 0)) {
            if (!g_consoleHistory.empty()) {
                if (g_consoleHistoryIdx > 0) g_consoleHistoryIdx--;
                else g_consoleHistoryIdx = 0;

                LumeWString wcmd = utf8_to_wstring(g_consoleHistory[g_consoleHistoryIdx]);
                SetWindowTextW(hwnd, wcmd.c_str());
                SendMessageW(hwnd, EM_SETSEL, (WPARAM)wcmd.length(), (LPARAM)wcmd.length());
            }
            return 0;
        }
        else if (wp == VK_DOWN && (ctrl || GetWindowTextLengthW(hwnd) == 0)) {
            if (!g_consoleHistory.empty()) {
                if (g_consoleHistoryIdx < (int)g_consoleHistory.size() - 1) {
                    g_consoleHistoryIdx++;
                    LumeWString wcmd = utf8_to_wstring(g_consoleHistory[g_consoleHistoryIdx]);
                    SetWindowTextW(hwnd, wcmd.c_str());
                    SendMessageW(hwnd, EM_SETSEL, (WPARAM)wcmd.length(), (LPARAM)wcmd.length());
                }
                else {
                    g_consoleHistoryIdx = (int)g_consoleHistory.size();
                    SetWindowTextW(hwnd, L"");
                }
            }
            return 0;
        }
    }
    else if (msg == WM_CHAR && wp == VK_RETURN) {
        return 0;
    }
    else if (msg == WM_CONTEXTMENU) {
        HMENU hMenu = CreatePopupMenu();
        DWORD sStart = 0, sEnd = 0;
        SendMessageW(hwnd, EM_GETSEL, (WPARAM)&sStart, (LPARAM)&sEnd);
        bool hasSel = (sStart != sEnd);
        bool canUndo = (SendMessageW(hwnd, EM_CANUNDO, 0, 0) != 0);
        AppendMenuW(hMenu, MF_STRING | (canUndo ? 0 : MF_GRAYED), IDM_EDIT_UNDO, L"Undo\tCtrl+Z");
        AppendMenuW(hMenu, MF_SEPARATOR, 0, NULL);
        AppendMenuW(hMenu, MF_STRING | (hasSel ? 0 : MF_GRAYED), IDM_EDIT_CUT, L"Cut\tCtrl+X");
        AppendMenuW(hMenu, MF_STRING | (hasSel ? 0 : MF_GRAYED), IDM_EDIT_COPY, L"Copy\tCtrl+C");
        AppendMenuW(hMenu, MF_STRING | (IsClipboardFormatAvailable(CF_UNICODETEXT) ? 0 : MF_GRAYED), IDM_EDIT_PASTE, L"Paste\tCtrl+V");
        AppendMenuW(hMenu, MF_STRING | (hasSel ? 0 : MF_GRAYED), IDM_EDIT_DELETE, L"Delete");
        AppendMenuW(hMenu, MF_SEPARATOR, 0, NULL);
        AppendMenuW(hMenu, MF_STRING, IDM_EDIT_SELECTALL, L"Select all\tCtrl+A");
        AppendMenuW(hMenu, MF_SEPARATOR, 0, NULL);
        LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
        UINT rtlFlag = (exStyle & WS_EX_RTLREADING) ? MF_CHECKED : MF_UNCHECKED;
        AppendMenuW(hMenu, MF_STRING | rtlFlag, IDM_EDIT_RTL, L"Right to left reading order");
        AppendMenuW(hMenu, MF_STRING | (g_showUnicodeChars ? MF_CHECKED : MF_UNCHECKED), IDM_EDIT_SHOWUNICODE, L"Show Unicode control characters");
        HMENU hSubUnicode = CreatePopupMenu();
        for (int i = 0; i < 17; i++) {
            AppendMenuW(hSubUnicode, MF_STRING, IDM_UNICODE_BASE + i, g_unicodeChars[i].menuText);
        }
        AppendMenuW(hMenu, MF_POPUP, (UINT_PTR)hSubUnicode, L"Insert Unicode control character");
        AppendMenuW(hMenu, MF_SEPARATOR, 0, NULL);
        AppendMenuW(hMenu, MF_STRING, IDM_CONSOLE_CLEAR, L"Clear Console");
        POINT pt = {GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
        if (pt.x == -1 && pt.y == -1) {
            RECT r; GetWindowRect(hwnd, &r);
            pt.x = r.left + 15; pt.y = r.top + 15;
        }
        int cmd = TrackPopupMenu(hMenu, TPM_RETURNCMD | TPM_LEFTALIGN | TPM_TOPALIGN, pt.x, pt.y, 0, hwnd, NULL);
        DestroyMenu(hMenu);

        if (cmd == IDM_CONSOLE_CLEAR) {
            g_consoleLogs.clear();
            if (g_consoleEdit) SetWindowTextW(g_consoleEdit, L"");
        }
        else if (cmd == IDM_EDIT_UNDO) {
            SendMessageW(hwnd, WM_UNDO, 0, 0);
        }
        else if (cmd == IDM_EDIT_CUT) {
            SendMessageW(hwnd, WM_CUT, 0, 0);
        }
        else if (cmd == IDM_EDIT_COPY) {
            SendMessageW(hwnd, WM_COPY, 0, 0);
        }
        else if (cmd == IDM_EDIT_PASTE) {
            SendMessageW(hwnd, WM_PASTE, 0, 0);
        }
        else if (cmd == IDM_EDIT_DELETE) {
            SendMessageW(hwnd, WM_CLEAR, 0, 0);
        }
        else if (cmd == IDM_EDIT_SELECTALL) {
            SendMessageW(hwnd, EM_SETSEL, 0, -1);
        }
        else if (cmd == IDM_EDIT_RTL) {
            SetWindowLongPtrW(hwnd, GWL_EXSTYLE, exStyle ^ WS_EX_RTLREADING);
            InvalidateRect(hwnd, NULL, TRUE);
        }
        else if (cmd == IDM_EDIT_SHOWUNICODE) {
            g_showUnicodeChars = !g_showUnicodeChars;
        }
        else if (cmd >= IDM_UNICODE_BASE && cmd < IDM_UNICODE_BASE + 17) {
            int uIdx = cmd - IDM_UNICODE_BASE;
            SendMessageW(hwnd, EM_REPLACESEL, TRUE, (LPARAM)g_unicodeChars[uIdx].charCode);
        }
        return 0;
    }
    return CallWindowProcW(g_origConsoleInputProc, hwnd, msg, wp, lp);
}
void updateConsoleUI() {
    if (!g_consoleEdit) return;
    LumeString fullText;
    for (const auto& line : g_consoleLogs) {
        fullText += line;
        fullText += "\r\n";
    }
    SetWindowTextU(g_consoleEdit, fullText.c_str());
    SendMessage(g_consoleEdit, EM_SETSEL, (WPARAM)fullText.length(), (LPARAM)fullText.length());
    SendMessage(g_consoleEdit, EM_SCROLLCARET, 0, 0);
}
void consoleLog(const char* text) {
    if (!text) return;
    if (g_consoleLogs.size() > 500) {
        g_consoleLogs.erase(g_consoleLogs.begin());
    }
    g_consoleLogs.push_back(text);
    OutputDebugStringA(text);
    OutputDebugStringA("\n");
    updateConsoleUI();
}
void consoleLog(const LumeString& text) {
    consoleLog(text.c_str());
}
LRESULT CALLBACK ConsoleWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_SIZE: {
        int w = LOWORD(lp);
        int h = HIWORD(lp);
        const int inputH = 72;
        if (g_consoleEdit && g_consoleInput) {
            MoveWindow(g_consoleEdit, 0, 0, w, h - inputH - 2, TRUE);
            MoveWindow(g_consoleInput, 0, h - inputH, w, inputH, TRUE);
        }
        return 0;
    }
    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLOREDIT: {
        HDC hdc = (HDC)wp;
        HWND hTarget = (HWND)lp;
        if (hTarget == g_consoleInput) {
            SetTextColor(hdc, RGB(56, 189, 248));
            SetBkColor(hdc, RGB(22, 22, 34));
            if (!g_hBrConsoleInputBg) g_hBrConsoleInputBg = CreateSolidBrush(RGB(22, 22, 34));
            return (LRESULT)g_hBrConsoleInputBg;
        }
        SetTextColor(hdc, RGB(220, 225, 235));
        SetBkColor(hdc, RGB(14, 14, 22));
        if (!g_hBrConsoleBg) g_hBrConsoleBg = CreateSolidBrush(RGB(14, 14, 22));
        return (LRESULT)g_hBrConsoleBg;
    }
    case WM_CLOSE:
        ShowWindow(hwnd, SW_HIDE);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}
void openConsoleWindow() {
    if (!g_consoleWnd) {
        WNDCLASSEXW wc = {};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = ConsoleWndProc;
        wc.hInstance = GetModuleHandle(nullptr);
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        wc.hbrBackground = CreateSolidBrush(RGB(14, 14, 22));
        wc.lpszClassName = L"LumeConsoleClass";
        RegisterClassExW(&wc);
        g_consoleWnd = CreateWindowExW(WS_EX_TOOLWINDOW, L"LumeConsoleClass", L"Lume Console", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 740, 500, g_mainWnd, nullptr, GetModuleHandle(nullptr), nullptr);
        if (!g_consoleFont) {
            g_consoleFont = CreateFontW(-13, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, FIXED_PITCH, L"Consolas");
        }
        g_consoleEdit = CreateWindowExW(0, L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY, 0, 0, 740, 420, g_consoleWnd, nullptr, GetModuleHandle(nullptr), nullptr);
        SendMessageW(g_consoleEdit, WM_SETFONT, (WPARAM)g_consoleFont, 1);
        g_origConsoleEditProc = (WNDPROC)SetWindowLongPtrW(g_consoleEdit, GWLP_WNDPROC, (LONG_PTR)ConsoleEditProc);
        g_consoleInput = CreateWindowExW(0, L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_WANTRETURN, 0, 424, 740, 72, g_consoleWnd, nullptr, GetModuleHandle(nullptr), nullptr);
        SendMessageW(g_consoleInput, WM_SETFONT, (WPARAM)g_consoleFont, 1);
        g_origConsoleInputProc = (WNDPROC)SetWindowLongPtrW(g_consoleInput, GWLP_WNDPROC, (LONG_PTR)ConsoleInputProc);
    }
    updateConsoleUI();
    ShowWindow(g_consoleWnd, SW_SHOW);
    SetForegroundWindow(g_consoleWnd);
    if (g_consoleInput) SetFocus(g_consoleInput);
}
struct ThemedMenuItem {
    LumeWString text;
    bool isSubmenu = false;
    bool isSeparator = false;
};
LRESULT CALLBACK WndProc(HWND hw, UINT msg, WPARAM wp, LPARAM lp) {
    static bool g_draggingInput = false;
    static HWND s_lastHoveredBtn = nullptr;
    switch (msg) {
    case WM_CREATE: {
        PageViewportGL::init(hw, GetModuleHandle(nullptr));
        g_uiFont = CreateFontW(-14, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
        CreateWindowW(L"BUTTON", L"<", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 4, 34, 30, 24, hw, (HMENU)ID_BACK, 0, 0);
        CreateWindowW(L"BUTTON", L">", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 38, 34, 30, 24, hw, (HMENU)ID_FWD, 0, 0);
        CreateWindowW(L"BUTTON", L"R", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 72, 34, 30, 24, hw, (HMENU)ID_REF, 0, 0);
        g_addressBar = CreateWindowW(L"EDIT", L"about:home", WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL, 108, 34, 500, 24, hw, (HMENU)ID_ADDR, 0, 0);
        CreateWindowW(L"BUTTON", L"Go", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 0, 0, 40, 24, hw, (HMENU)ID_GO, 0, 0);
        g_menuBtn = CreateWindowW(L"BUTTON", L"\x2630", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 0, 0, 30, 24, hw, (HMENU)ID_MENU_BTN, 0, 0);
        g_statusBar = CreateWindowW(L"STATIC", L"Ready", WS_CHILD | WS_VISIBLE | SS_LEFT, 0, 0, 800, STATUS_H, hw, 0, 0, 0);
        SendMessage(g_addressBar, WM_SETFONT, (WPARAM)g_uiFont, 1);
        SendMessage(g_statusBar, WM_SETFONT, (WPARAM)g_uiFont, 1);
        SendMessage(g_menuBtn, WM_SETFONT, (WPARAM)g_uiFont, 1);
        g_origAddr = (WNDPROC)SetWindowLongPtrW(g_addressBar, GWLP_WNDPROC, (LONG_PTR)AddrProc);
        SetTimer(hw, IDT_FRAME_PACING, 16, NULL);
        navigateTo("about:home");
        return 0;
    }
    case WM_SIZE: {
        int w = LOWORD(lp), h = HIWORD(lp);
        if (g_fullscreenCanvas) {
            PageViewportGL::resize(w, h);
            GLCanvas::moveToFullscreen(g_fullscreenCanvasId);
            g_contentDirty = true;
            InvalidateRect(hw, nullptr, FALSE);
            return 0;
        }
        int btnW = 24;
        int tabW = w - btnW - 4;
        int menuW = 30, goW = 40, pad = 4;
        int menuX = w - pad - menuW;
        int goX = menuX - pad - goW;
        int addrW = goX - pad - 108;
        if (addrW < 100) addrW = 100;
        MoveWindow(g_addressBar, 108, 34, addrW, 24, TRUE);
        if (Themes::g_theme.btn_radius > 0) {
            HRGN rgn = CreateRoundRectRgn(0, 0, addrW, 24, Themes::g_theme.btn_radius, Themes::g_theme.btn_radius);
            SetWindowRgn(g_addressBar, rgn, TRUE);
        }
        else {
            SetWindowRgn(g_addressBar, NULL, TRUE);
        }
        HWND gb = GetDlgItem(hw, ID_GO);
        if (gb) MoveWindow(gb, goX, 34, goW, 24, TRUE);
        MoveWindow(g_menuBtn, menuX, 34, menuW, 24, TRUE);
        MoveWindow(g_statusBar, 0, h - STATUS_H, w, STATUS_H, TRUE);
        PageViewportGL::resize(w, h - TOOLBAR_H - STATUS_H);
        g_contentDirty = true;
        InvalidateRect(hw, nullptr, FALSE);
        return 0;
    }
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hw, &ps);
        RECT cr;
        GetClientRect(hw, &cr);
        if (g_fullscreenCanvas) {
            HBRUSH bb = CreateSolidBrush(RGB(0, 0, 0));
            FillRect(hdc, &cr, bb);
            DeleteObject(bb);
        }
        else {
            int w = cr.right;
            if (w < 1) w = 1;
            int h = cr.bottom - TOOLBAR_H - STATUS_H;
            if (h < 1) h = 1;
            if (ps.rcPaint.top < TOOLBAR_H) {
                HDC memDC = CreateCompatibleDC(hdc);
                HBITMAP memBmp = CreateCompatibleBitmap(hdc, w, TOOLBAR_H);
                HBITMAP oldMemBmp = (HBITMAP)SelectObject(memDC, memBmp);
                RECT rcTabBar = {0, 0, w, 28};
                HBRUSH brTabBar = CreateSolidBrush(Themes::g_theme.tab_bar_bg.cr());
                FillRect(memDC, &rcTabBar, brTabBar);
                DeleteObject(brTabBar);
                RECT rcToolbar = {0, 28, w, TOOLBAR_H};
                FillRect(memDC, &rcToolbar, Themes::g_theme.hBrToolbar);
                HPEN pLine = CreatePen(PS_SOLID, 1, Themes::g_theme.tab_bottom_line.cr());
                HPEN opLine = (HPEN)SelectObject(memDC, pLine);
                MoveToEx(memDC, 0, 29, NULL);
                LineTo(memDC, w, 29);
                SelectObject(memDC, opLine);
                DeleteObject(pLine);
                bool isWin95 = (Themes::g_theme.tab_radius == 0);
                RECT rcAddr;
                GetWindowRect(g_addressBar, &rcAddr);
                MapWindowPoints(HWND_DESKTOP, hw, (LPPOINT)&rcAddr, 2);
                InflateRect(&rcAddr, 2, 2);
                if (isWin95) {
                    DrawEdge(memDC, &rcAddr, EDGE_SUNKEN, BF_RECT);
                }
                else {
                    HBRUSH brAddrBox = CreateSolidBrush(Themes::g_theme.address_bg.cr());
                    HPEN pnAddrBox = CreatePen(PS_SOLID, 1, Themes::g_theme.address_border.cr());
                    auto ob = SelectObject(memDC, brAddrBox);
                    auto op = SelectObject(memDC, pnAddrBox);
                    RoundRect(memDC, rcAddr.left, rcAddr.top, rcAddr.right, rcAddr.bottom, Themes::g_theme.btn_radius, Themes::g_theme.btn_radius);
                    SelectObject(memDC, ob);
                    SelectObject(memDC, op);
                    DeleteObject(brAddrBox);
                    DeleteObject(pnAddrBox);
                }
                POINT ptCursor;
                GetCursorPos(&ptCursor);
                ScreenToClient(hw, &ptCursor);
                HFONT hFont = FontCache::get(Themes::g_theme.font_size, isWin95, false, Themes::g_theme.font_name.c_str());
                HFONT oldFont = (HFONT)SelectObject(memDC, hFont);
                SetBkMode(memDC, TRANSPARENT);
                int tabCount = (int)g_tabs.size();
                int fixedTabW = Themes::g_theme.tab_width;
                if (fixedTabW < MIN_TAB_WIDTH) fixedTabW = MIN_TAB_WIDTH;
                int totalRibbonWidth = tabCount * (fixedTabW + 2) + 32;
                int navArrowsW = 0;
                bool needScroll = (totalRibbonWidth > (w - 20));
                if (needScroll) {
                    navArrowsW = 54;
                }
                int visibleTabBarW = w - navArrowsW - 8;
                if (visibleTabBarW < 100) visibleTabBarW = 100;
                int maxScroll = totalRibbonWidth - visibleTabBarW;
                if (maxScroll < 0) maxScroll = 0;
                if (g_tabScrollX > maxScroll) g_tabScrollX = maxScroll;
                if (g_tabScrollX < 0) g_tabScrollX = 0;
                int saveDCState = SaveDC(memDC);
                IntersectClipRect(memDC, 4, 0, visibleTabBarW, 29);
                int curX = 4 - g_tabScrollX;
                for (int i = 0; i < tabCount; i++) {
                    RECT rcTab = {curX, 3, curX + fixedTabW, 29};
                    if (rcTab.right >= 0 && rcTab.left <= visibleTabBarW) {
                        bool isActive = (i == g_selectedTabIdx);
                        bool isHover = (PtInRect(&rcTab, ptCursor) && !isActive);
                        HTP::Color bgCol = isActive ? Themes::g_theme.tab_active_bg : (isHover ? Themes::g_theme.tab_hover_bg : Themes::g_theme.tab_inactive_bg);
                        HBRUSH bTab = CreateSolidBrush(bgCol.cr());
                        if (isWin95) {
                            FillRect(memDC, &rcTab, bTab);
                            DrawEdge(memDC, &rcTab, isActive ? EDGE_RAISED : BDR_RAISEDINNER, BF_TOP | BF_LEFT | BF_RIGHT);
                        }
                        else {
                            HTP::Color borderCol = isActive ? Themes::g_theme.tab_active_border : Themes::g_theme.tab_border;
                            HPEN pTab = CreatePen(PS_SOLID, 1, borderCol.cr());
                            auto ob = SelectObject(memDC, bTab);
                            auto op = SelectObject(memDC, pTab);
                            RoundRect(memDC, rcTab.left, rcTab.top, rcTab.right, rcTab.bottom + 4, Themes::g_theme.tab_radius, Themes::g_theme.tab_radius);
                            SelectObject(memDC, ob);
                            SelectObject(memDC, op);
                            DeleteObject(pTab);
                        }
                        DeleteObject(bTab);
                        RECT rcText = { rcTab.left + 8, rcTab.top, rcTab.right - 24, rcTab.bottom };
                        TabContext* tab = g_tabs[i];
                        LumeString title = tab->doc.title.empty() ? tab->curUrl : tab->doc.title;
                        if (title.empty()) title = "New Tab";
                        LumeWString wtitle = utf8_to_wstring(title);
                        SetTextColor(memDC, isActive ? Themes::g_theme.tab_active_text.cr() : Themes::g_theme.tab_inactive_text.cr());
                        DrawTextW(memDC, wtitle.c_str(), -1, &rcText, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
                        RECT rcClose = {rcTab.right - 20, rcTab.top + 5, rcTab.right - 4, rcTab.bottom - 5};
                        bool isCloseHover = PtInRect(&rcClose, ptCursor);
                        if (isCloseHover) {
                            HBRUSH hBrCircle = CreateSolidBrush(Themes::g_theme.tab_close_bg_hover.cr());
                            HPEN hPnCircle = CreatePen(PS_SOLID, 1, Themes::g_theme.tab_close_bg_hover.cr());
                            auto ob = SelectObject(memDC, hBrCircle);
                            auto op = SelectObject(memDC, hPnCircle);
                            RoundRect(memDC, rcClose.left, rcClose.top, rcClose.right, rcClose.bottom, 4, 4);
                            SelectObject(memDC, ob);
                            SelectObject(memDC, op);
                            DeleteObject(hBrCircle);
                            DeleteObject(hPnCircle);
                            SetTextColor(memDC, Themes::g_theme.tab_close_hover.cr());
                        }
                        else {
                            SetTextColor(memDC, Themes::g_theme.tab_inactive_text.cr());
                        }
                        DrawTextW(memDC, L"\x00D7", 1, &rcClose, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                    }
                    curX += fixedTabW + 2;
                }
                RECT rcNewBtn = {curX + 2, 4, curX + 26, 26};
                if (rcNewBtn.right >= 0 && rcNewBtn.left <= visibleTabBarW) {
                    bool isNewHover = PtInRect(&rcNewBtn, ptCursor);
                    HBRUSH brNew = CreateSolidBrush(isNewHover ? Themes::g_theme.tab_hover_bg.cr() : Themes::g_theme.tab_bar_bg.cr());
                    HPEN pnNew = CreatePen(PS_SOLID, 1, Themes::g_theme.tab_border.cr());
                    auto ob2 = SelectObject(memDC, brNew);
                    auto op2 = SelectObject(memDC, pnNew);
                    RoundRect(memDC, rcNewBtn.left, rcNewBtn.top, rcNewBtn.right, rcNewBtn.bottom, Themes::g_theme.tab_radius, Themes::g_theme.tab_radius);
                    SelectObject(memDC, ob2);
                    SelectObject(memDC, op2);
                    DeleteObject(brNew);
                    DeleteObject(pnNew);
                    SetTextColor(memDC, Themes::g_theme.tab_inactive_text.cr());
                    DrawTextW(memDC, L"+", 1, &rcNewBtn, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                }
                RestoreDC(memDC, saveDCState);
                if (needScroll) {
                    int arrowX = visibleTabBarW + 4;
                    RECT rcScrollLeft = { arrowX, 4, arrowX + 24, 26 };
                    bool isLeftHover = PtInRect(&rcScrollLeft, ptCursor);
                    HBRUSH brLeft = CreateSolidBrush(isLeftHover ? Themes::g_theme.tab_hover_bg.cr() : Themes::g_theme.tab_bar_bg.cr());
                    HPEN pnLeft = CreatePen(PS_SOLID, 1, Themes::g_theme.tab_border.cr());
                    auto ob = SelectObject(memDC, brLeft);
                    auto op = SelectObject(memDC, pnLeft);
                    RoundRect(memDC, rcScrollLeft.left, rcScrollLeft.top, rcScrollLeft.right, rcScrollLeft.bottom, Themes::g_theme.tab_radius, Themes::g_theme.tab_radius);
                    SelectObject(memDC, ob);
                    SelectObject(memDC, op);
                    DeleteObject(brLeft);
                    DeleteObject(pnLeft);
                    SetTextColor(memDC, g_tabScrollX > 0 ? Themes::g_theme.tab_active_text.cr() : Themes::g_theme.tab_inactive_text.cr());
                    DrawTextW(memDC, L"\x25C0", 1, &rcScrollLeft, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                    arrowX += 26;
                    RECT rcScrollRight = { arrowX, 4, arrowX + 24, 26 };
                    bool isRightHover = PtInRect(&rcScrollRight, ptCursor);
                    HBRUSH brRight = CreateSolidBrush(isRightHover ? Themes::g_theme.tab_hover_bg.cr() : Themes::g_theme.tab_bar_bg.cr());
                    HPEN pnRight = CreatePen(PS_SOLID, 1, Themes::g_theme.tab_border.cr());
                    ob = SelectObject(memDC, brRight);
                    op = SelectObject(memDC, pnRight);
                    RoundRect(memDC, rcScrollRight.left, rcScrollRight.top, rcScrollRight.right, rcScrollRight.bottom, Themes::g_theme.tab_radius, Themes::g_theme.tab_radius);
                    SelectObject(memDC, ob);
                    SelectObject(memDC, op);
                    DeleteObject(brRight);
                    DeleteObject(pnRight);
                    SetTextColor(memDC, g_tabScrollX < maxScroll ? Themes::g_theme.tab_active_text.cr() : Themes::g_theme.tab_inactive_text.cr());
                    DrawTextW(memDC, L"\x25B6", 1, &rcScrollRight, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                }
                SelectObject(memDC, oldFont);
                BitBlt(hdc, 0, 0, w, TOOLBAR_H, memDC, 0, 0, SRCCOPY);
                SelectObject(memDC, oldMemBmp);
                DeleteObject(memBmp);
                DeleteDC(memDC);
            }
        }
        EndPaint(hw, &ps);
        return 0;
    }
    case WM_ERASEBKGND:
        return 1;
    case WM_MOUSEMOVE: {
        POINT pt = {GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
        if (pt.y < TOOLBAR_H) {
            TRACKMOUSEEVENT tme = {sizeof(tme), TME_LEAVE, hw, 0};
            TrackMouseEvent(&tme);
        }
        static int s_lastHoverTab = -1;
        static bool s_lastHoverClose = false;
        static bool s_lastHoverNew = false;
        int curHoverTab = -1;
        bool curHoverClose = false;
        bool curHoverNew = false;
        const HTP::Elem* newHoverElem = nullptr;
        if (pt.y >= TOOLBAR_H) {
            int docY = pt.y - TOOLBAR_H;
            int bestArea = 0x7FFFFFFF;
            for (const auto& h : g_ren.hits) {
                if (h.targetElem && pt.x >= h.r.left && pt.x <= h.r.right && docY >= h.r.top && docY <= h.r.bottom) {
                    int area = (h.r.right - h.r.left) * (h.r.bottom - h.r.top);
                    if (area < bestArea) {
                        bestArea = area;
                        newHoverElem = h.targetElem;
                    }
                }
            }
        }
        if (newHoverElem != HTP::HTPStyle::g_hoveredElem) {
            HTP::HTPStyle::g_hoveredElem = newHoverElem;
            invalidateDOM();
        }
        if (pt.y >= 0 && pt.y < 28) {
            int tabCount = (int)g_tabs.size();
            int tabW = Themes::g_theme.tab_width;
            int curX = 4;
            for (int i = 0; i < tabCount; i++) {
                RECT rcTab = { curX, 3, curX + tabW, 28 };
                if (pt.x >= rcTab.left && pt.x <= rcTab.right) {
                    curHoverTab = i;
                    RECT rcClose = {rcTab.right - 20, rcTab.top + 4, rcTab.right - 6, rcTab.bottom - 4};
                    curHoverClose = PtInRect(&rcClose, pt);
                    break;
                }
                curX += tabW + 2;
            }
            RECT rcNewBtn = { curX + 2, 4, curX + 26, 26 };
            curHoverNew = PtInRect(&rcNewBtn, pt);
        }
        if (curHoverTab != s_lastHoverTab || curHoverClose != s_lastHoverClose || curHoverNew != s_lastHoverNew) {
            s_lastHoverTab = curHoverTab;
            s_lastHoverClose = curHoverClose;
            s_lastHoverNew = curHoverNew;
            RECT rcTabBar = { 0, 0, 4000, 28 };
            InvalidateRect(hw, &rcTabBar, FALSE);
        }
        if (g_mouseCaptured) {
            if (g_captureMode == 0) {
                if (g_ignoreWarpMouse) {
                    g_ignoreWarpMouse = false;
                    return 0;
                }
                int mx = (short)LOWORD(lp), my = (short)HIWORD(lp);
                int centerX = g_capturedCanvasX + g_capturedCanvasW / 2;
                int centerY = TOOLBAR_H + g_capturedCanvasY + g_capturedCanvasH / 2;
                if (g_fullscreenCanvas) {
                    RECT cr;
                    GetClientRect(hw, &cr);
                    centerX = cr.right / 2;
                    centerY = cr.bottom / 2;
                }
                int dx = mx - centerX;
                int dy = my - centerY;
                if (dx != 0 || dy != 0) {
                    g_mouseDeltaX += dx;
                    g_mouseDeltaY += dy;
                    POINT c = { centerX, centerY };
                    ClientToScreen(hw, &c);
                    g_ignoreWarpMouse = true;
                    SetCursorPos(c.x, c.y);
                }
            }
            return 0;
        }
        for (auto& kv : Bindings::g_sliders) {
            if (kv.second.dragging) {
                int mx = GET_X_LPARAM(lp);
                float norm = (float)(mx - kv.second.x) / (float)kv.second.w;
                if (norm < 0.0f) norm = 0.0f; if (norm > 1.0f) norm = 1.0f;
                kv.second.val = kv.second.minVal + norm * (kv.second.maxVal - kv.second.minVal);
                invalidateContent();
                return 0;
            }
        }
        if (g_draggingInput && !Bindings::g_focusId.empty()) {
            auto& inp = Bindings::g_inputs[Bindings::g_focusId];
            HDC dc = GetDC(hw);
            auto of = SelectObject(dc, FontCache::get(14));
            int mx = GET_X_LPARAM(lp) - inp.x - 6 + inp.scrollX;
            int my = GET_Y_LPARAM(lp) - TOOLBAR_H - inp.y - 4 + g_ren.getScroll() + inp.scrollY;
            int curC = Bindings::getCursorPosFromXY(dc, inp.text, mx, my, inp.multiline);
            if (curC != inp.cursor) {
                if (inp.selStart == -1) inp.selStart = inp.cursor;
                inp.cursor = curC;
                invalidateContent();
            }
            SelectObject(dc, of);
            ReleaseDC(hw, dc);
            return 0;
        }
        if (Plugins::g_activeCustomEngine && Plugins::g_activeCustomPageContext && Plugins::g_activeCustomEngine->on_mouse_move) {
            int mx = GET_X_LPARAM(lp);
            int my = GET_Y_LPARAM(lp) - TOOLBAR_H;
            Plugins::g_activeCustomEngine->on_mouse_move(Plugins::g_activeCustomPageContext, mx, my);
            return 0;
        }
        else if (Plugins::g_activeProtocol && Plugins::g_activeCustomPageContext && Plugins::g_activeProtocol->on_mouse_move) {
            int mx = GET_X_LPARAM(lp);
            int my = GET_Y_LPARAM(lp) - TOOLBAR_H;
            Plugins::g_activeProtocol->on_mouse_move(Plugins::g_activeCustomPageContext, mx, my);
            return 0;
        }
        return 0;
    }
    case WM_LBUTTONUP: {
        if (HTP::HTPStyle::g_activeElem) {
            HTP::HTPStyle::g_activeElem = nullptr;
            invalidateDOM();
        }
        if (g_draggingInput) {
            g_draggingInput = false;
            ReleaseCapture();
        }
        for (auto& kv : Bindings::g_sliders) {
            if (kv.second.dragging) {
                kv.second.dragging = false;
                ReleaseCapture();
                invalidateContent();
            }
        }
        return 0;
    }
    case WM_MBUTTONUP: {
        int rawX = GET_X_LPARAM(lp);
        int rawY = GET_Y_LPARAM(lp);
        if (rawY >= 0 && rawY < 28) {
            RECT cr;
            GetClientRect(hw, &cr);
            int availableWidth = cr.right - 80;
            int tabCount = (int)g_tabs.size();
            int tabW = Themes::g_theme.tab_width;
            if (tabCount > 0 && tabCount * (tabW + 2) > availableWidth) {
                tabW = (availableWidth / tabCount) - 2;
                if (tabW < 45) tabW = 45;
            }
            int curX = 4;
            for (int i = 0; i < tabCount; i++) {
                if (rawX >= curX && rawX <= curX + tabW) {
                    closeTab(i);
                    return 0;
                }
                curX += tabW + 2;
            }
        }
        return 0;
    }
    case WM_MOUSEWHEEL: {
        int d = GET_WHEEL_DELTA_WPARAM(wp);
        POINT ptCursor;
        GetCursorPos(&ptCursor);
        ScreenToClient(hw, &ptCursor);
        if (ptCursor.y >= 0 && ptCursor.y < 28) {
            RECT cr;
            GetClientRect(hw, &cr);
            int tabCount = (int)g_tabs.size();
            int fixedTabW = Themes::g_theme.tab_width;
            if (fixedTabW < MIN_TAB_WIDTH) fixedTabW = MIN_TAB_WIDTH;
            int totalTabsWidth = tabCount * (fixedTabW + 2);
            int maxScroll = totalTabsWidth - (cr.right - 100);
            if (maxScroll < 0) maxScroll = 0;
            if (d > 0) g_tabScrollX -= 60;
            else g_tabScrollX += 60;
            if (g_tabScrollX < 0) g_tabScrollX = 0;
            if (g_tabScrollX > maxScroll) g_tabScrollX = maxScroll;
            InvalidateRect(hw, nullptr, FALSE);
            return 0;
        }
        g_mouseWheelDelta += d;
        if (g_opt_plugins && Plugins::g_activeCustomEngine && Plugins::g_activeCustomPageContext && Plugins::g_activeCustomEngine->on_mouse_wheel) {
            Plugins::g_activeCustomEngine->on_mouse_wheel(Plugins::g_activeCustomPageContext, d);
        }
        else if (g_opt_plugins && Plugins::g_activeProtocol && Plugins::g_activeCustomPageContext && Plugins::g_activeProtocol->on_mouse_wheel) {
            Plugins::g_activeProtocol->on_mouse_wheel(Plugins::g_activeCustomPageContext, d);
        }
        if (g_fullscreenCanvas) return 0;
        int s = g_ren.getScroll() - d / 2;
        if (s < 0) s = 0;
        RECT cr;
        GetClientRect(hw, &cr);
        int totalH = g_ren.totalH();
        if (Plugins::g_activeCustomEngine && Plugins::g_activeCustomPageContext && Plugins::g_activeCustomEngine->get_document_height) {
            totalH = Plugins::g_activeCustomEngine->get_document_height(Plugins::g_activeCustomPageContext);
        }
        else if (Plugins::g_activeProtocol && Plugins::g_activeCustomPageContext && Plugins::g_activeProtocol->get_document_height) {
            totalH = Plugins::g_activeProtocol->get_document_height(Plugins::g_activeCustomPageContext);
        }
        int mx = totalH - (cr.bottom - TOOLBAR_H - STATUS_H);
        if (mx < 0) mx = 0;
        if (s > mx) s = mx;
        if (s != g_ren.getScroll()) {
            g_ren.setScroll(s);
            invalidateContent();
        }
        return 0;
    }
    case WM_LBUTTONDOWN: {
        if (g_fullscreenCanvas) {
            int mx = GET_X_LPARAM(lp);
            int my = GET_Y_LPARAM(lp);
            Script::fireCanvasClick(g_fullscreenCanvasId, mx, my, 1);
            SetFocus(hw);
            return 0;
        }
        if (g_mouseCaptured) {
            SetFocus(hw);
            return 0;
        }
        int rawX = GET_X_LPARAM(lp);
        int rawY = GET_Y_LPARAM(lp);
        if (rawY >= 0 && rawY < 28) {
            RECT cr;
            GetClientRect(hw, &cr);
            int tabCount = (int)g_tabs.size();
            int fixedTabW = Themes::g_theme.tab_width;
            if (fixedTabW < MIN_TAB_WIDTH) fixedTabW = MIN_TAB_WIDTH;
            int totalRibbonWidth = tabCount * (fixedTabW + 2) + 32;
            int navArrowsW = (totalRibbonWidth > (cr.right - 20)) ? 54 : 0;
            int visibleTabBarW = cr.right - navArrowsW - 8;
            if (visibleTabBarW < 100) visibleTabBarW = 100;
            int maxScroll = totalRibbonWidth - visibleTabBarW;
            if (maxScroll < 0) maxScroll = 0;
            if (navArrowsW > 0) {
                int arrowX = visibleTabBarW + 4;
                RECT rcScrollLeft = {arrowX, 4, arrowX + 24, 26};
                if (PtInRect(&rcScrollLeft, POINT{rawX, rawY})) {
                    g_tabScrollX -= (fixedTabW / 2);
                    if (g_tabScrollX < 0) g_tabScrollX = 0;
                    InvalidateRect(hw, nullptr, FALSE);
                    return 0;
                }
                arrowX += 26;
                RECT rcScrollRight = {arrowX, 4, arrowX + 24, 26};
                if (PtInRect(&rcScrollRight, POINT{ rawX, rawY })) {
                    g_tabScrollX += (fixedTabW / 2);
                    if (g_tabScrollX > maxScroll) g_tabScrollX = maxScroll;
                    InvalidateRect(hw, nullptr, FALSE);
                    return 0;
                }
            }
            if (rawX >= 4 && rawX <= visibleTabBarW) {
                int curX = 4 - g_tabScrollX;
                for (int i = 0; i < tabCount; i++) {
                    RECT rcTab = {curX, 3, curX + fixedTabW, 28};
                    if (PtInRect(&rcTab, POINT{rawX, rawY})) {
                        RECT rcClose = {rcTab.right - 20, rcTab.top, rcTab.right - 4, rcTab.bottom};
                        if (PtInRect(&rcClose, POINT{rawX, rawY})) {
                            closeTab(i);
                            return 0;
                        }
                        switchTab(i);
                        return 0;
                    }
                    curX += fixedTabW + 2;
                }
                RECT rcNewBtn = {curX + 2, 4, curX + 26, 26};
                if (PtInRect(&rcNewBtn, POINT{ rawX, rawY })) {
                    createNewTab();
                    return 0;
                }
            }
            return 0;
        }
        int mx = rawX;
        int my = rawY - TOOLBAR_H;
        HTP::HTPStyle::g_activeElem = HTP::HTPStyle::g_hoveredElem;
        if (HTP::HTPStyle::g_activeElem) invalidateDOM();
        if (g_opt_plugins && Plugins::g_activeCustomEngine && Plugins::g_activeCustomPageContext) {
            if (Plugins::g_activeCustomEngine->on_mouse_down) {
                Plugins::g_activeCustomEngine->on_mouse_down(Plugins::g_activeCustomPageContext, mx, my, 1);
            }
            SetFocus(hw);
            return 0;
        }
        else if (g_opt_plugins && Plugins::g_activeProtocol && Plugins::g_activeCustomPageContext) {
            if (Plugins::g_activeProtocol->on_mouse_down) {
                Plugins::g_activeProtocol->on_mouse_down(Plugins::g_activeCustomPageContext, mx, my, 1);
            }
            SetFocus(hw);
            return 0;
        }
        Render::Hit clickedHit;
        bool found = false;
        int bestArea = 0x7FFFFFFF;
        for (const auto& h : g_ren.hits) {
            if (mx >= h.r.left && mx <= h.r.right && my >= h.r.top && my <= h.r.bottom) {
                int area = (h.r.right - h.r.left) * (h.r.bottom - h.r.top);
                if (area < bestArea) {
                    bestArea = area;
                    clickedHit = h;
                    found = true;
                }
            }
        }
        HTP::HTPStyle::g_activeElem = (found && clickedHit.targetElem) ? clickedHit.targetElem : HTP::HTPStyle::g_hoveredElem;
        if (HTP::HTPStyle::g_activeElem) invalidateDOM();
        bool ci = false;
        if (found) {
            auto itPlugin = Plugins::g_customTags.find(clickedHit.elemId);
            if (itPlugin != Plugins::g_customTags.end() && itPlugin->second.on_click && clickedHit.customData) {
                int localX = mx - clickedHit.r.left;
                int localY = my - clickedHit.r.top;
                HTP_NodeHandle nodePtr = (HTP_NodeHandle)clickedHit.customData;
                itPlugin->second.on_click(nodePtr, localX, localY, 1);
                return 0;
            }
            if (clickedHit.isGLCanvas) {
                int localX = mx - clickedHit.r.left;
                int localY = my - clickedHit.r.top;
                Script::fireCanvasClick(clickedHit.canvasId, localX, localY, 1);
                if (clickedHit.autoCapture) {
                    auto e = HTP::findById(g_doc.root, clickedHit.canvasId);
                    int mode = e ? e->props.getInt("capture-mode", 0) : 0;
                    captureCanvasMouse(clickedHit.canvasId, mode);
                }
                SetFocus(hw);
                return 0;
            }
            if (clickedHit.action == "toggle") {
                Bindings::g_toggles[clickedHit.elemId] = !Bindings::g_toggles[clickedHit.elemId];
                invalidateContent();
                return 0;
            }
            if (clickedHit.action == "slider") {
                auto& sl = Bindings::g_sliders[clickedHit.elemId];
                sl.dragging = true;
                SetCapture(hw);
                float norm = (float)(mx - sl.x) / (float)sl.w;
                if (norm < 0.0f) norm = 0.0f;
                if (norm > 1.0f) norm = 1.0f;
                sl.val = sl.minVal + norm * (sl.maxVal - sl.minVal);
                invalidateContent();
                return 0;
            }
            if (clickedHit.isInput) {
                static int g_dragAnchor = -1;
                Bindings::g_focusId = clickedHit.elemId;
                auto& inp = Bindings::g_inputs[clickedHit.elemId];
                inp.focused = true;
                HDC dc = GetDC(hw);
                auto of = SelectObject(dc, FontCache::get(14));
                int newC = Bindings::getCursorPosFromXY(dc, inp.text, mx - clickedHit.r.left - 6 + inp.scrollX, my - clickedHit.r.top - 4 + inp.scrollY, inp.multiline);
                if (GetKeyState(VK_SHIFT) & 0x8000) {
                    if (inp.selStart == -1) inp.selStart = inp.cursor;
                }
                else {
                    inp.selStart = -1;
                }
                inp.cursor = newC;
                g_dragAnchor = newC;
                SelectObject(dc, of);
                ReleaseDC(hw, dc);
                g_draggingInput = true;
                SetCapture(hw);
                ci = true;
                invalidateContent();
            }
            else {
                if (clickedHit.isBtn) {
                    if (!clickedHit.action.empty() && clickedHit.action != "toggle" && clickedHit.action != "slider") {
                        DeclarativeActions::execute(clickedHit.action);
                    }
                    if (!clickedHit.elemId.empty()) {
                        Bindings::fire_click(clickedHit.elemId.c_str());
                    }
                    invalidateContent();
                    if (!clickedHit.url.empty()) {
                        if (clickedHit.isExternal) ShellExecuteA(0, "open", clickedHit.url.c_str(), 0, 0, SW_SHOWNORMAL);
                        else navigateTo(clickedHit.url);
                    }
                    return 0;
                }
                if (!clickedHit.url.empty()) {
                    if (clickedHit.isExternal) ShellExecuteA(0, "open", clickedHit.url.c_str(), 0, 0, SW_SHOWNORMAL);
                    else navigateTo(clickedHit.url);
                    return 0;
                }
            }
        }
        if (!ci) {
            Bindings::g_focusId.clear();
            for (auto& kv : Bindings::g_inputs) kv.second.focused = false;
            invalidateContent();
        }
        SetFocus(hw);
        return 0;
    }
    case WM_RBUTTONDOWN: {
        if (g_fullscreenCanvas || g_mouseCaptured) {
            SetFocus(hw);
            return 0;
        }
        int mx = GET_X_LPARAM(lp), my = GET_Y_LPARAM(lp) - TOOLBAR_H;
        Render::Hit clickedHit; bool found = false;
        for (const auto& h : g_ren.hits) {
            if (mx >= h.r.left && mx <= h.r.right && my >= h.r.top && my <= h.r.bottom) {
                clickedHit = h; found = true; break;
            }
        }
        if (found) {
            if (clickedHit.isGLCanvas) {
                Script::fireCanvasClick(clickedHit.canvasId, mx - clickedHit.r.left, my - clickedHit.r.top, 2);
            }
            else if (clickedHit.isBtn && !clickedHit.elemId.empty()) {
                Bindings::fire_right_click(clickedHit.elemId.c_str());
            }
        }
        SetFocus(hw);
        return 0;
    }
    case WM_CHAR: {
        if (g_opt_plugins && Plugins::g_activeCustomEngine && Plugins::g_activeCustomPageContext) {
            if (Plugins::g_activeCustomEngine->on_char) Plugins::g_activeCustomEngine->on_char(Plugins::g_activeCustomPageContext, (unsigned int)wp);
            return 0;
        }
        if (Bindings::g_focusId.empty()) break;
        auto& inp = Bindings::g_inputs[Bindings::g_focusId];
        wchar_t wc = (wchar_t)wp;
        if (wc < 32 && wc != L'\b' && wc != L'\r') return 0;
        if (wc == L'\b') {
            if (inp.selStart != -1 && inp.selStart != inp.cursor) {
                Bindings::deleteSelection(inp);
            }
            else {
                while (inp.cursor > 0 && ((uint8_t)inp.text[inp.cursor] & 0xC0) == 0x80) {
                    inp.cursor--;
                }
                if (inp.cursor > 0) {
                    size_t prev = utf8_prev_pos(inp.text, (size_t)inp.cursor);
                    inp.text.erase(prev, inp.cursor - prev);
                    inp.cursor = (int)prev;
                }
            }
        }
        else if (wc == L'\r' && !inp.multiline) {
            inp.focused = false;
            Bindings::g_focusId.clear();
        }
        else {
            Bindings::deleteSelection(inp);
            static wchar_t s_highSurrogate = 0;
            if (IS_HIGH_SURROGATE(wc)) {
                s_highSurrogate = wc;
                return 0;
            }
            LumeWString ws;
            if (IS_LOW_SURROGATE(wc) && s_highSurrogate != 0) {
                wchar_t pair[2] = { s_highSurrogate, wc };
                ws = LumeWString(pair, 2);
                s_highSurrogate = 0;
            }
            else {
                s_highSurrogate = 0;
                if (wc == L'\r') wc = L'\n';
                ws = LumeWString(1, wc);
            }
            LumeString utf8_char = wstring_to_utf8(ws);
            inp.text.insert(inp.cursor, utf8_char);
            inp.cursor += (int)utf8_char.length();
        }
        invalidateContent();
        return 0;
    }
    case WM_KEYDOWN: {
        if ((lp & (1 << 30)) == 0 && wp < 256) Bindings::g_keyPressed[wp] = true;
        if (wp == VK_ESCAPE) {
            if (g_mouseCaptured) {
                releaseMouse();
                return 0;
            }
            if (g_fullscreenCanvas) {
                exitFullscreenCanvas();
                return 0;
            }
        }
        if (wp == VK_F11) {
            if (g_fullscreenCanvas) exitFullscreenCanvas();
            else {
                for (auto& h : g_ren.hits) {
                    if (h.isGLCanvas) {
                        enterFullscreenCanvas(h.canvasId);
                        break;
                    }
                }
            }
            return 0;
        }
        bool shift = GetKeyState(VK_SHIFT) & 0x8000;
        bool ctrl = GetKeyState(VK_CONTROL) & 0x8000;
        if (!Bindings::g_focusId.empty() && GetFocus() == hw) {
            auto& inp = Bindings::g_inputs[Bindings::g_focusId];
            int oldC = inp.cursor;
            auto updateSel = [&](int oldCur) {
                if (shift) {
                    if (inp.selStart == -1) inp.selStart = oldCur;
                }
                else {
                    inp.selStart = -1;
                }
            };
            if (wp == 'C' && ctrl) {
                if (inp.selStart != -1 && inp.selStart != inp.cursor) {
                    int s = lume_min(inp.cursor, inp.selStart);
                    int e = lume_max(inp.cursor, inp.selStart);
                    LumeString sub = inp.text.substr(s, e - s);
                    LumeWString subW = utf8_to_wstring(sub);
                    if (OpenClipboard(hw)) {
                        EmptyClipboard();
                        HGLOBAL hg = GlobalAlloc(GMEM_MOVEABLE, (subW.length() + 1) * sizeof(wchar_t));
                        if (hg) {
                            memcpy(GlobalLock(hg), subW.c_str(), (subW.length() + 1) * sizeof(wchar_t));
                            GlobalUnlock(hg);
                            SetClipboardData(CF_UNICODETEXT, hg);
                        }
                        CloseClipboard();
                    }
                }
                return 0;
            }
            if (wp == 'X' && ctrl) {
                if (inp.selStart != -1 && inp.selStart != inp.cursor) {
                    int s = lume_min(inp.cursor, inp.selStart);
                    int e = lume_max(inp.cursor, inp.selStart);
                    LumeString sub = inp.text.substr(s, e - s);
                    LumeWString subW = utf8_to_wstring(sub);
                    if (OpenClipboard(hw)) {
                        EmptyClipboard();
                        HGLOBAL hg = GlobalAlloc(GMEM_MOVEABLE, (subW.length() + 1) * sizeof(wchar_t));
                        if (hg) {
                            memcpy(GlobalLock(hg), subW.c_str(), (subW.length() + 1) * sizeof(wchar_t));
                            GlobalUnlock(hg);
                            SetClipboardData(CF_UNICODETEXT, hg);
                        }
                        CloseClipboard();
                    }
                    Bindings::deleteSelection(inp);
                    invalidateDOM();
                }
                return 0;
            }
            if (wp == 'V' && ctrl) {
                if (OpenClipboard(hw)) {
                    HANDLE h = GetClipboardData(CF_UNICODETEXT);
                    if (h) {
                        const wchar_t* cl = (const wchar_t*)GlobalLock(h);
                        if (cl) {
                            Bindings::deleteSelection(inp);
                            LumeString p = wstring_to_utf8(LumeWString(cl));
                            p.remove_char('\r');
                            if (!inp.multiline) p.remove_char('\n');
                            inp.text.insert(inp.cursor, p);
                            inp.cursor += (int)p.length();
                            GlobalUnlock(h);
                        }
                    }
                    CloseClipboard();
                }
                invalidateDOM();
                return 0;
            }
            if (wp == 'A' && ctrl) {
                inp.selStart = 0; inp.cursor = inp.text.length();
                invalidateDOM();
                return 0;
            }
            if (wp == VK_LEFT) {
                if (ctrl) {
                    while (inp.cursor > 0 && inp.text[inp.cursor - 1] == ' ') inp.cursor = (int)utf8_prev_pos(inp.text, inp.cursor);
                    while (inp.cursor > 0 && inp.text[inp.cursor - 1] != ' ' && inp.text[inp.cursor - 1] != '\n') inp.cursor = (int)utf8_prev_pos(inp.text, inp.cursor);
                }
                else if (inp.cursor > 0) {
                    inp.cursor = (int)utf8_prev_pos(inp.text, inp.cursor);
                }
                updateSel(oldC);
                invalidateDOM();
                return 0;
            }
            if (wp == VK_RIGHT) {
                if (ctrl) {
                    while (inp.cursor < (int)inp.text.length() && inp.text[inp.cursor] != ' ' && inp.text[inp.cursor] != '\n') inp.cursor = (int)utf8_next_pos(inp.text, inp.cursor);
                    while (inp.cursor < (int)inp.text.length() && inp.text[inp.cursor] == ' ') inp.cursor = (int)utf8_next_pos(inp.text, inp.cursor);
                }
                else if (inp.cursor < (int)inp.text.length()) {
                    inp.cursor = (int)utf8_next_pos(inp.text, inp.cursor);
                }
                updateSel(oldC);
                invalidateDOM();
                return 0;
            }
            if (wp == VK_UP && inp.multiline) {
                HDC dc = GetDC(hw); auto of = SelectObject(dc, FontCache::get(14));
                int cx, cy; Bindings::getXYFromCursor(dc, inp.text, inp.cursor, true, cx, cy);
                inp.cursor = Bindings::getCursorPosFromXY(dc, inp.text, cx, cy - 16, true);
                SelectObject(dc, of);
                ReleaseDC(hw, dc);
                updateSel(oldC);
                invalidateDOM();
                return 0;
            }
            if (wp == VK_DOWN && inp.multiline) {
                HDC dc = GetDC(hw); auto of = SelectObject(dc, FontCache::get(14));
                int cx, cy; Bindings::getXYFromCursor(dc, inp.text, inp.cursor, true, cx, cy);
                inp.cursor = Bindings::getCursorPosFromXY(dc, inp.text, cx, cy + 16, true);
                SelectObject(dc, of);
                ReleaseDC(hw, dc);
                updateSel(oldC);
                invalidateDOM();
                return 0;
            }
            if (wp == VK_HOME) {
                inp.cursor = 0;
                updateSel(oldC);
                invalidateDOM();
                return 0;
            }
            if (wp == VK_END) {
                inp.cursor = inp.text.length();
                updateSel(oldC);
                invalidateDOM();
                return 0;
            }
            if (wp == VK_DELETE) {
                if (inp.selStart != -1 && inp.selStart != inp.cursor) {
                    Bindings::deleteSelection(inp);
                }
                else if (inp.cursor < (int)inp.text.length()) {
                    size_t next = utf8_next_pos(inp.text, (size_t)inp.cursor);
                    inp.text.erase(inp.cursor, next - inp.cursor);
                }
                invalidateDOM();
                return 0;
            }
        }
        if (Script::g_keyDownRef != LUA_NOREF && Script::g_L && GetFocus() == hw && Bindings::g_focusId.empty()) {
            lua_rawgeti(Script::g_L, LUA_REGISTRYINDEX, Script::g_keyDownRef);
            lua_pushinteger(Script::g_L, (int)wp);
            Script::safeCall(Script::g_L, 1, 0, "Key Down Event Error");
        }
        if (wp == VK_F5) navigateTo(g_curUrl);
        else if (wp == VK_BACK && Bindings::g_focusId.empty() && GetFocus() != g_addressBar) goBack();
        return 0;
    }
    case WM_KEYUP: {
        if (wp < 256) Bindings::g_keyReleased[wp] = true;
        return 0;
    }
    case WM_SETCURSOR: {
        HWND hCur = (HWND)wp;
        bool isToolbarBtn = (hCur == GetDlgItem(hw, ID_BACK) || hCur == GetDlgItem(hw, ID_FWD) || hCur == GetDlgItem(hw, ID_REF) || hCur == GetDlgItem(hw, ID_GO) || hCur == g_menuBtn);
        HWND newHover = isToolbarBtn ? hCur : nullptr;
        if (newHover != s_lastHoveredBtn) {
            if (s_lastHoveredBtn) InvalidateRect(s_lastHoveredBtn, nullptr, FALSE);
            s_lastHoveredBtn = newHover;
            if (s_lastHoveredBtn) InvalidateRect(s_lastHoveredBtn, nullptr, FALSE);
        }
        if (g_mouseCaptured) {
            SetCursor(nullptr);
            return TRUE;
        }
        if (LOWORD(lp) == HTCLIENT) {
            if (g_opt_plugins && Plugins::g_activeCustomEngine && Plugins::g_activeCustomPageContext) {
                SetCursor(LoadCursor(0, IDC_ARROW));
                return TRUE;
            }
            if (Plugins::g_activeProtocol && Plugins::g_activeCustomPageContext) {
                return TRUE;
            }
            POINT pt;
            GetCursorPos(&pt);
            ScreenToClient(hw, &pt);
            pt.y -= TOOLBAR_H;
            bool ov = false;
            for (auto& h : g_ren.hits) {
                if (pt.x >= h.r.left && pt.x <= h.r.right && pt.y >= h.r.top && pt.y <= h.r.bottom) {
                    if (!h.url.empty() || h.isBtn || h.isGLCanvas) {
                        ov = true;
                        break;
                    }
                    if (h.isInput) {
                        SetCursor(LoadCursor(0, IDC_IBEAM));
                        return TRUE;
                    }
                }
            }
            SetCursor(LoadCursor(0, ov ? IDC_HAND : IDC_ARROW));
            return TRUE;
        }
        break;
    }
    case WM_COMMAND: {
        int id = LOWORD(wp);
        if (id == ID_NEW_TAB) {
            createNewTab();
            return 0;
        }
        if (id == ID_GO) {
            wchar_t b[2048] = {};
            GetWindowTextW(g_addressBar, b, 2048);
            navigateTo(wstring_to_utf8(b));
            return 0;
        }
        if (id == ID_BACK) {
            goBack();
            return 0;
        }
        if (id == ID_FWD) {
            goFwd();
            return 0;
        }
        if (id == ID_REF) {
            navigateTo(g_curUrl);
            return 0;
        }
        if (id == ID_MENU_BTN) {
            LumeVector<ThemedMenuItem*> pool;
            auto addItem = [&](HMENU m, UINT uId, const wchar_t* title, bool chk = false, bool dis = false) {
                auto* it = new ThemedMenuItem();
                it->text = title;
                pool.push_back(it);
                UINT f = MF_OWNERDRAW | (chk ? MF_CHECKED : 0) | (dis ? MF_GRAYED : 0);
                AppendMenuW(m, f, uId, (LPCWSTR)it);
            };
            auto addSub = [&](HMENU parent, HMENU child, const wchar_t* title) {
                auto* it = new ThemedMenuItem();
                it->text = title;
                it->isSubmenu = true;
                pool.push_back(it);
                AppendMenuW(parent, MF_POPUP | MF_OWNERDRAW, (UINT_PTR)child, (LPCWSTR)it);
            };
            auto addSep = [&](HMENU m) {
                auto* it = new ThemedMenuItem();
                it->isSeparator = true;
                pool.push_back(it);
                AppendMenuW(m, MF_OWNERDRAW | MF_SEPARATOR, 0, (LPCWSTR)it);
            };
            auto setMenuTheme = [](HMENU m) {
                MENUINFO mi = { sizeof(mi) };
                mi.fMask = MIM_BACKGROUND | MIM_APPLYTOSUBMENUS;
                mi.hbrBack = Themes::g_theme.hBrToolbar;
                SetMenuInfo(m, &mi);
            };
            HMENU hMenu = CreatePopupMenu();
            setMenuTheme(hMenu);
            HMENU hHistMenu = CreatePopupMenu();
            setMenuTheme(hHistMenu);
            int histCount = 0;
            for (int i = (int)g_hist.size() - 1; i >= 0 && histCount < 15; --i) {
                addItem(hHistMenu, IDM_HIST_START + i, utf8_to_wstring(g_hist[i]).c_str());
                histCount++;
            }
            if (histCount == 0) addItem(hHistMenu, 0, L"No History", false, true);
            addSub(hMenu, hHistMenu, L"History");
            HMENU hLuaMenu = CreatePopupMenu();
            setMenuTheme(hLuaMenu);
            addItem(hLuaMenu, IDM_LUA_HTTP, L"Allow HTTP Requests (Lua)", g_opt_lua_http);
            addItem(hLuaMenu, IDM_LUA_MOUSE, L"Allow Mouse Tracking (Lua)", g_opt_lua_mouse);
            addSub(hMenu, hLuaMenu, L"Lua Bindings");
            addSep(hMenu);
            Plugins::rescanPlugins();
            HMENU hPlugMenu = CreatePopupMenu();
            setMenuTheme(hPlugMenu);
            int pIdx = 0;
            for (auto& p : Plugins::g_plugins) {
                addItem(hPlugMenu, IDM_PLUGIN_START + pIdx, utf8_to_wstring(p.name).c_str(), p.enabled);
                pIdx++;
            }
            if (pIdx == 0) addItem(hPlugMenu, 0, L"No plugins loaded", false, true);
            addSub(hMenu, hPlugMenu, L"Plugins");
            Extensions::scan();
            HMENU hExtMenu = CreatePopupMenu();
            setMenuTheme(hExtMenu);
            addItem(hExtMenu, IDM_EXT_HTTP, L"Allow Extensions HTTP", g_opt_ext_http);
            addSep(hExtMenu);
            int eIdx = 0;
            for (auto& ext : Extensions::g_extensions) {
                addItem(hExtMenu, IDM_EXT_START + eIdx, utf8_to_wstring(ext.name).c_str(), ext.enabled);
                eIdx++;
            }
            if (eIdx == 0) addItem(hExtMenu, 0, L"No extensions installed", false, true);
            addSub(hMenu, hExtMenu, L"Extensions");
            Themes::scanThemes();
            HMENU hThemeMenu = CreatePopupMenu();
            setMenuTheme(hThemeMenu);
            for (int i = 0; i < (int)Themes::g_themeFiles.size(); ++i) {
                addItem(hThemeMenu, IDM_THEME_START + i, utf8_to_wstring(Themes::g_themeNames[i]).c_str(), (i == Themes::g_curThemeIdx));
            }
            if (Themes::g_themeFiles.empty()) addItem(hThemeMenu, 0, L"No .xtheme found", false, true);
            addSub(hMenu, hThemeMenu, L"Themes");
            addSep(hMenu);
            addItem(hMenu, IDM_CONSOLE, L"Console");
            addItem(hMenu, IDM_NOSCRIPT, L"NoScript (Block Scripts)", g_opt_noscript);
            RECT r; GetWindowRect(g_menuBtn, &r);
            int cmd = TrackPopupMenu(hMenu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTALIGN | TPM_TOPALIGN, r.right, r.bottom, 0, hw, NULL);
            DestroyMenu(hMenu);
            for (auto* it : pool) delete it;
            if (cmd >= IDM_HIST_START && cmd < IDM_HIST_START + 1000) {
                int idx = cmd - IDM_HIST_START;
                if (idx >= 0 && idx < (int)g_hist.size()) {
                    g_histPos = idx;
                    histNav(g_hist[idx]);
                }
            }
            else if (cmd >= IDM_THEME_START && cmd < IDM_THEME_START + 100) {
                Themes::applyTheme(cmd - IDM_THEME_START);
            }
            else if (cmd >= IDM_PLUGIN_START && cmd < IDM_PLUGIN_START + 500) {
                int pId = cmd - IDM_PLUGIN_START;
                if (pId >= 0 && pId < (int)Plugins::g_plugins.size()) {
                    auto& p = Plugins::g_plugins[pId];
                    p.enabled = !p.enabled;
                    if (!p.enabled && p.hModule) {
                        auto sf = (void(*)())GetProcAddress(p.hModule, "lume_plugin_shutdown");
                        if (sf) sf();
                        FreeLibrary(p.hModule);
                        p.hModule = nullptr;
                    }
                    else if (p.enabled && !p.hModule) {
                        p.hModule = LoadLibraryW(utf8_to_wstring(p.path).c_str());
                    }
                    g_ren.reset();
                    Plugins::reboot();
                    navigateTo(g_curUrl.empty() ? "about:home" : g_curUrl);
                }
            }
            else if (cmd >= IDM_EXT_START && cmd < IDM_EXT_START + 500) {
                int extId = cmd - IDM_EXT_START;
                if (extId >= 0 && extId < (int)Extensions::g_extensions.size()) {
                    Extensions::g_extensions[extId].enabled = !Extensions::g_extensions[extId].enabled;
                    navigateTo(g_curUrl.empty() ? "about:home" : g_curUrl);
                }
            }
            else if (cmd == IDM_EXT_HTTP) {
                g_opt_ext_http = !g_opt_ext_http;
            }
            else if (cmd == IDM_LUA_HTTP) g_opt_lua_http = !g_opt_lua_http;
            else if (cmd == IDM_LUA_MOUSE) g_opt_lua_mouse = !g_opt_lua_mouse;
            else if (cmd == IDM_CONSOLE) openConsoleWindow();
            else if (cmd == IDM_NOSCRIPT) {
                g_opt_noscript = !g_opt_noscript;
                navigateTo(g_curUrl.empty() ? "about:home" : g_curUrl);
            }
            return 0;
        }
        return 0;
    }
    case WM_NOTIFY:
        return 0;
    case WM_APP + 100: {
        closeTab((int)wp);
        return 0;
    }
    case WM_DROPFILES: {
        HDROP hd = (HDROP)wp;
        wchar_t wfp[MAX_PATH] = {};
        DragQueryFileW(hd, 0, wfp, MAX_PATH);
        DragFinish(hd);
        loadFile(wstring_to_utf8(wfp));
        return 0;
    }
    case WM_TIMER: {
        int id = (int)wp;
        if (id == IDT_FRAME_PACING) {
            if (g_ren.hasParticles) {
                invalidateContent();
            }
            if (Plugins::g_activeCustomEngine || Plugins::g_activeProtocol) {
                double now = getHighResTime();
                static double lastFrameTime = now;
                double dt = now - lastFrameTime;
                lastFrameTime = now;
                if (dt > 0.1) dt = 0.1;
                for (auto cb : Plugins::g_frameCallbacks) {
                    SAFE_PLUGIN_CALL(cb(dt), "Crash intercepted in plugin frame hook!");
                }
            }
            if (g_renderPending && g_mainWnd) {
                g_renderPending = false;
                HWND hVp = PageViewportGL::getHwnd();
                if (hVp) {
                    InvalidateRect(hVp, nullptr, FALSE);
                }
                RECT cr;
                GetClientRect(g_mainWnd, &cr);
                RECT contentRect = { 0, TOOLBAR_H, cr.right, cr.bottom - STATUS_H };
                InvalidateRect(g_mainWnd, &contentRect, FALSE);
            }
            return 0;
        }
        if (g_tabIdx >= 0 && g_tabIdx < (int)g_tabs.size()) {
            TabContext* tab = g_tabs[g_tabIdx];
            auto it = tab->timerRefs.find(id);
            if (it != tab->timerRefs.end() && tab->L) {
                lua_rawgeti(tab->L, LUA_REGISTRYINDEX, it->second);
                if (!lua_isfunction(tab->L, -1)) {
                    lua_pop(tab->L, 1);
                    KillTimer(hw, id);
                    tab->timerRefs.erase(it);
                }
                else if (!Script::safeCall(tab->L, 0, 0, "Lua Timer")) {
                    KillTimer(hw, id);
                    luaL_unref(tab->L, LUA_REGISTRYINDEX, it->second);
                    tab->timerRefs.erase(it);
                }
            }
        }
        return 0;
    }
    case WM_ACTIVATE:
    case WM_KILLFOCUS: {
        if (msg == WM_KILLFOCUS || LOWORD(wp) == WA_INACTIVE) {
            for (size_t t = 0; t < g_tabs.size(); t++) {
                memset(g_tabs[t]->keyPressed, 0, sizeof(g_tabs[t]->keyPressed));
                memset(g_tabs[t]->keyReleased, 0, sizeof(g_tabs[t]->keyReleased));
            }
            memset(Bindings::g_keyPressed, 0, sizeof(Bindings::g_keyPressed));
            memset(Bindings::g_keyReleased, 0, sizeof(Bindings::g_keyReleased));
        }
        return 0;
    }
    case WM_DESTROY:
        InterlockedExchange(&g_isShuttingDown, 1);
        MSG tempMsg;
        while (PeekMessage(&tempMsg, hw, WM_NAVIGATE_DEFERRED, WM_NAVIGATE_DEFERRED, PM_REMOVE)) {
            LumeString* str = (LumeString*)tempMsg.wParam;
            if (str) delete str;
        }
        releaseMouse();
        if (g_fullscreenCanvas) exitFullscreenCanvas();
        Script::reset();
        if (g_opt_plugins && Plugins::g_activeCustomEngine && Plugins::g_activeCustomPageContext) {
            Plugins::g_activeCustomEngine->free_page(Plugins::g_activeCustomPageContext);
            Plugins::g_activeCustomEngine = nullptr;
            Plugins::g_activeCustomPageContext = nullptr;
        }
        Plugins::unloadAll();
        cleanupBackbuffer();
        FontCache::clear();
        AARenderer::cleanup();
        if (g_uiFont) {
            DeleteObject(g_uiFont);
            g_uiFont = nullptr;
        }
        if (g_consoleFont) {
            DeleteObject(g_consoleFont);
            g_consoleFont = nullptr;
        }
        Gdiplus::GdiplusShutdown(g_gdiplusToken);
        PostQuitMessage(0);
        return 0;
    case WM_UPDATE_CONTENT:
        g_contentDirty = true;
        g_domDirty = true;
        InvalidateRect(hw, nullptr, FALSE);
        return 0;
    case WM_PAGE_LOADED: {
        LumeVector<PendingPage> toProcess; {
            LumeLockGuard<LumeMutex> lock(g_pageMutex);
            toProcess = g_pendingPages;
            g_pendingPages.clear();
        }
        for (auto& pp : toProcess) {
            if (pp.navId == g_currentNavId) {
                if (!pp.isHistoryNav) {
                    g_hist.push_back(pp.url);
                    if (g_hist.size() > 50) {
                        g_hist.erase(g_hist.begin());
                        if (g_histPos > 0) g_histPos--;
                    }
                    g_histPos = (int)g_hist.size() - 1;
                }
                if (pp.error) {
                    loadContent(pp.body, pp.url, true);
                    setStatus("Err");
                }
                else {
                    loadContent(pp.body, pp.url);
                    setStatus("OK");
                }
                updateTabTitle(g_tabIdx);
            }
        }
        return 0;
    }
    case WM_NAVIGATE_DEFERRED: {
        LumeString* url = (LumeString*)wp;
        if (url) {
            if (!g_tabs.empty() && g_tabIdx >= 0 && g_tabIdx < (int)g_tabs.size()) {
                navigateTo(*url);
            }
            delete url;
        }
        return 0;
    }
    case WM_MEASUREITEM: {
        LPMEASUREITEMSTRUCT mis = (LPMEASUREITEMSTRUCT)lp;
        if (mis->CtlType == ODT_MENU) {
            ThemedMenuItem* item = (ThemedMenuItem*)mis->itemData;
            if (item && item->isSeparator) {
                mis->itemHeight = 8;
                mis->itemWidth = 100;
            }
            else {
                mis->itemHeight = 28;
                int len = item ? (int)item->text.length() : 10;
                mis->itemWidth = len * 8 + 60;
                if (mis->itemWidth < 190) mis->itemWidth = 190;
            }
            return TRUE;
        }
        break;
    }
    case WM_DRAWITEM: {
        LPDRAWITEMSTRUCT dis = (LPDRAWITEMSTRUCT)lp;
        if (dis->CtlType == ODT_MENU) {
            ThemedMenuItem* item = (ThemedMenuItem*)dis->itemData;
            HDC dc = dis->hDC;
            RECT r = dis->rcItem;
            bool selected = (dis->itemState & ODS_SELECTED);
            bool checked = (dis->itemState & ODS_CHECKED);
            bool disabled = (dis->itemState & ODS_GRAYED);
            FillRect(dc, &r, Themes::g_theme.hBrToolbar);
            if (item && item->isSeparator) {
                HPEN pSep = CreatePen(PS_SOLID, 1, Themes::g_theme.tab_border.cr());
                auto op = SelectObject(dc, pSep);
                int midY = (r.top + r.bottom) / 2;
                MoveToEx(dc, r.left + 8, midY, NULL);
                LineTo(dc, r.right - 8, midY);
                SelectObject(dc, op);
                DeleteObject(pSep);
                return TRUE;
            }
            if (selected && !disabled) {
                HBRUSH brHover = CreateSolidBrush(Themes::g_theme.btn_hover.cr());
                HPEN pnHover = CreatePen(PS_SOLID, 1, Themes::g_theme.btn_border.cr());
                auto ob = SelectObject(dc, brHover);
                auto op = SelectObject(dc, pnHover);
                RECT rH = r;
                InflateRect(&rH, -2, -1);
                RoundRect(dc, rH.left, rH.top, rH.right, rH.bottom, Themes::g_theme.btn_radius, Themes::g_theme.btn_radius);
                SelectObject(dc, ob);
                SelectObject(dc, op);
                DeleteObject(brHover);
                DeleteObject(pnHover);
            }
            if (checked) {
                SetTextColor(dc, Themes::g_theme.tab_active_border.cr());
                SetBkMode(dc, TRANSPARENT);
                RECT rCheck = { r.left + 6, r.top, r.left + 22, r.bottom };
                DrawTextW(dc, L"\x2713", 1, &rCheck, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            }
            if (item) {
                SetBkMode(dc, TRANSPARENT);
                COLORREF txtCol = disabled ? Themes::g_theme.tab_inactive_text.cr() : Themes::g_theme.btn_text.cr();
                SetTextColor(dc, txtCol);
                HFONT oldFont = (HFONT)SelectObject(dc, FontCache::get(Themes::g_theme.font_size, false, false, Themes::g_theme.font_name.c_str()));
                RECT rText = { r.left + 26, r.top, r.right - 24, r.bottom };
                DrawTextW(dc, item->text.c_str(), (int)item->text.length(), &rText, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

                if (item->isSubmenu) {
                    RECT rArrow = { r.right - 20, r.top, r.right - 6, r.bottom };
                    DrawTextW(dc, L"\x25B8", 1, &rArrow, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                }
                SelectObject(dc, oldFont);
            }
            return TRUE;
        }
        if (dis->CtlType == ODT_BUTTON) {
            HDC dc = dis->hDC;
            RECT r = dis->rcItem;
            bool pressed = (dis->itemState & ODS_SELECTED);
            FillRect(dc, &r, Themes::g_theme.hBrToolbar);
            POINT pt; GetCursorPos(&pt); ScreenToClient(dis->hwndItem, &pt);
            bool isHover = PtInRect(&r, pt);
            bool isWin95 = (Themes::g_theme.btn_radius == 0);
            if (isWin95) {
                HBRUSH br = CreateSolidBrush(Themes::g_theme.btn_bg.cr());
                FillRect(dc, &r, br);
                DeleteObject(br);
                DrawEdge(dc, &r, pressed ? EDGE_SUNKEN : EDGE_RAISED, BF_RECT);
            }
            else {
                HTP::Color bg = pressed ? Themes::g_theme.btn_hover : (isHover ? Themes::g_theme.btn_hover : Themes::g_theme.btn_bg);
                HBRUSH br = CreateSolidBrush(bg.cr());
                HPEN pn = CreatePen(PS_SOLID, 1, Themes::g_theme.btn_border.cr());
                auto ob = SelectObject(dc, br);
                auto op = SelectObject(dc, pn);
                RoundRect(dc, r.left, r.top, r.right, r.bottom, Themes::g_theme.btn_radius, Themes::g_theme.btn_radius);
                SelectObject(dc, ob);
                SelectObject(dc, op);
                DeleteObject(br);
                DeleteObject(pn);
            }
            wchar_t text[16] = {};
            GetWindowTextW(dis->hwndItem, text, 16);
            SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc, Themes::g_theme.btn_text.cr());
            HFONT oldFont = (HFONT)SelectObject(dc, FontCache::get(isWin95 ? 12 : 14, isWin95));
            DrawTextW(dc, text, -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            SelectObject(dc, oldFont);
            return TRUE;
        }
        break;
    }
    case WM_CTLCOLOREDIT: {
        HDC dc = (HDC)wp;
        SetTextColor(dc, Themes::g_theme.address_text.cr());
        SetBkColor(dc, Themes::g_theme.address_bg.cr());
        return (LRESULT)Themes::g_theme.hBrAddress;
    }
    case WM_CTLCOLORSTATIC: {
        HDC dc = (HDC)wp;
        if ((HWND)lp == g_addressBar) {
            SetTextColor(dc, Themes::g_theme.address_text.cr());
            SetBkColor(dc, Themes::g_theme.address_bg.cr());
            return (LRESULT)Themes::g_theme.hBrAddress;
        }
        SetTextColor(dc, Themes::g_theme.status_text.cr());
        SetBkColor(dc, Themes::g_theme.status_bg.cr());
        return (LRESULT)Themes::g_theme.hBrStatus;
    }
    case WM_MOUSELEAVE: {
        if (HTP::HTPStyle::g_hoveredElem || HTP::HTPStyle::g_activeElem) {
            HTP::HTPStyle::g_hoveredElem = nullptr;
            HTP::HTPStyle::g_activeElem = nullptr;
            invalidateDOM();
        }
        if (s_lastHoveredBtn) {
            InvalidateRect(s_lastHoveredBtn, nullptr, FALSE);
            s_lastHoveredBtn = nullptr;
        }
        RECT rcTabBar = {0, 0, 4000, 28};
        InvalidateRect(hw, &rcTabBar, FALSE);
        return 0;
    }
    }
    return DefWindowProcW(hw, msg, wp, lp);
}
int WINAPI WinMain(HINSTANCE hI, HINSTANCE, LPSTR cmd, int show) {
    __security_init_cookie();
    Themes::g_theme = LumeTheme();
    SetPriorityClass(GetCurrentProcess(), ABOVE_NORMAL_PRIORITY_CLASS);
    INITCOMMONCONTROLSEX ic = { sizeof(ic), ICC_STANDARD_CLASSES };
    InitCommonControlsEx(&ic);
    initHighResTimer();
    Gdiplus::GdiplusStartupInput gdiplusStartupInput;
    Gdiplus::GdiplusStartup(&g_gdiplusToken, &gdiplusStartupInput, NULL);
    GLLoader::load();
    Plugins::initHostAPI();
    Plugins::discoverPlugins();
    Extensions::scan();
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hI;
    wc.hCursor = LoadCursor(0, IDC_ARROW);
    wc.hbrBackground = 0;
    wc.lpszClassName = L"LumeClass";
    wc.hIcon = LoadIcon(0, IDI_APPLICATION);
    RegisterClassExW(&wc);
    Themes::init();
    g_mainWnd = CreateWindowExW(WS_EX_ACCEPTFILES, L"LumeClass", L"Lume", WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, CW_USEDEFAULT, CW_USEDEFAULT, 1024, 768, 0, 0, hI, 0);
    if (!g_mainWnd) return 1;
    TabContext* firstTab = new TabContext(g_nextTabId++);
    g_tabs.push_back(firstTab);
    g_selectedTabIdx = 0;
    g_tabIdx = 0;
    g_selectedTab = 0;
    g_activeTab = firstTab;
    firstTab->restoreState();
    ShowWindow(g_mainWnd, show);
    UpdateWindow(g_mainWnd);
    LumeString startUrl = "about:home";
    if (cmd && lstrlenA(cmd) > 0) {
        LumeString a = cmd;
        if (!a.empty() && a.front() == '"') a.erase(a.begin());
        if (!a.empty() && a.back() == '"') a.pop_back();
        if (!a.empty()) startUrl = a;
    }
    navigateTo(startUrl);
    MSG msg;
    while (GetMessage(&msg, 0, 0, 0)) {
        TranslateMessage(&msg);
        __try {
            DispatchMessage(&msg);
        }
        __except (GetExceptionCode() == LUA_PANIC_CODE ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {
        }
    }
    for (size_t i = 0; i < g_tabs.size(); ++i) {
        delete g_tabs[i];
    }
    g_tabs.clear();
    g_activeTab = nullptr;
    Plugins::unloadAll();
    cleanupBackbuffer();
    FontCache::clear();
    GLLoader::unload();
    return (int)msg.wParam;
}
