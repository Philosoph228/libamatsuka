#ifndef GDILEAKTRACKER_H
#define GDILEAKTRACKER_H

#pragma once
#include <chrono>
#include <mutex>
#include <unordered_map>
#include <unordered_set>
#include <fstream>

#if defined(GDI_LT_CAPTURE_STACKS)
#include <dbghelp.h>
#pragma comment(lib, "dbghelp.lib")
#endif

namespace gdi_leak_tracker {

using clock_t = std::chrono::system_clock;

struct AllocationInfo {
    std::string type;
    std::string desc;
    const char* file = nullptr;
    int line = 0;
    clock_t::time_point when;
#if defined(GDI_LT_CAPTURE_STACKS)
    std::vector<void*> stack;
#endif
};


class Tracker {
public:
    static Tracker& Instance() {
        static Tracker inst;
        return inst;
    }

    void TrackAlloc(void* handle, const char* type, const char* desc = nullptr, const char* file = nullptr,
        int line = 0) {
        if (!handle)
            return;
        std::lock_guard<std::mutex> lock(m_);
        AllocationInfo info;
        info.type = type ? type : "?";
        info.desc = desc ? desc : "";
        info.file = file;
        info.line = line;
        info.when = clock_t::now();
#if defined(GDI_LT_CAPTURE_STACKS)
        CaptureStack(info.stack);
#endif
        map_.emplace(reinterpret_cast<uintptr_t>(handle), std::move(info));
    }

    void TrackFree(void* handle) {
        if (!handle)
            return;
        std::lock_guard lock(m_);
        map_.erase(reinterpret_cast<uintptr_t>(handle));

    }

    void DumpLeaks(std::ostream& os) {
        std::lock_guard lock(m_);
        if (map_.empty()) {
            os << "[GDI LEAK TRACKER] No leaks detected.\n";
                return;
        }
        os << "[GDI LEAK TRACKER] Detected " << map_.size()
           << " live GDI objects:\n";
        int i = 0;
        for (const auto& kv : map_) {
            ++i;
            const AllocationInfo& a = kv.second;

            auto t = std::chrono::system_clock::to_time_t(a.when);

            std::tm tm{};
            localtime_s(&tm, &t);

            os << i << ") handle=0x" << std::hex << kv.first << std::dec;
            os << " type=" << a.type << " desc=\"" << a.desc << "\"";

            if (a.file) {
                os << " at " << a.file << ":" << a.line;
            }

            os << " when=" << std::put_time(&tm, "%F %T") << "\n";
#if defined(GDI_LT_CAPTURE_STACKS)
            if (!a.stack.empty()) {
            os << "   callstack:
                  ";
                ResolveAndPrintStack(os, a.stack);
            }
#endif
        }
    }

    // Frame-based tracking API
    // Call BeginFrame() at the start of a drawing/update cycle and EndFrame()
    // at the end. EndFrame will return the number of objects that were allocated
    // during the frame and remain unfreed. If you pass an ostream pointer it
    // will also dump details (otherwise it emits to OutputDebugStringA).
    void BeginFrame() {
        std::lock_guard lock(m_);
        frame_snapshot_.clear();
        for (const auto& kv : map_)
            frame_snapshot_.insert(kv.first);
        ++frame_count_;
        last_frame_time_ = clock_t::now();
    }

    size_t EndFrame(std::ostream* os = nullptr) {
        std::lock_guard lock(m_);
        std::vector<uintptr_t> leaked;
        for (const auto& kv : map_) {
            if (frame_snapshot_.find(kv.first) == frame_snapshot_.end()) {
                leaked.push_back(kv.first);
            }
        }

        // Prepare output if requested
        std::ostringstream ss;
        ss << "[GDI LEAK TRACKER] Frame " << frame_count_ << " — " << leaked.size()
           << " unfreed allocations\n";

        if (!leaked.empty()) {
            int i = 0;
            for (auto h : leaked) {
                ++i;
                const AllocationInfo& a = map_.at(h);

                auto t = std::chrono::system_clock::to_time_t(a.when);
                std::tm tm{};
                localtime_s(&tm, &t);

                ss << i << ") handle=0x" << std::hex << h << std::dec << " type=" << a.type << " desc=\"" << a.desc
                   << "\""
                   << " when=" << std::put_time(&tm, "%F %T")
                   << "\n";
#if defined(GDI_LT_CAPTURE_STACKS)
                if (!a.stack.empty()) {
                    ss << "   callstack:\n";
                    ResolveAndPrintStack(ss, a.stack);
                }
#endif
            }
        }

        std::string out = ss.str();
        if (os) {
            (*os) << out;
        } else {
            OutputDebugStringA(out.c_str());
        }

        // Keep the snapshot as the baseline for the next frame unless BeginFrame is called explicitly.
        return leaked.size();
    }

    // Optional: return structured info about frame leaks (useful for UI)
    std::vector<AllocationInfo> GetFrameLeaksSnapshot() {
        std::lock_guard lock(m_);
        std::vector<AllocationInfo> result;
        for (const auto& kv : map_) {
            if (frame_snapshot_.find(kv.first) == frame_snapshot_.end()) {
                result.push_back(kv.second);
            }
        }
        return result;
    }

    ~Tracker() {
        // Dump leaks to OutputDebugString and to a file in the process working dir.
        std::ostringstream ss;
        DumpLeaks(ss);
        auto s = ss.str();
        OutputDebugStringA(s.c_str());
        // Try to write to file; ignore errors
        try {
            DWORD pid = GetCurrentProcessId();
            std::ostringstream fn;
            fn << "gdi_leaks_" << pid << ".log";
            std::ofstream f(fn.str(), std::ios::out | std::ios::trunc);
            if (f)
                f << s;
        } catch (...) {}
    }

private:
    Tracker() {
#if defined(GDI_LT_CAPTURE_STACKS)
        SymSetOptions(SymGetOptions() | SYMOPT_LOAD_LINES | SYMOPT_UNDNAME);
        SymInitialize(GetCurrentProcess(), nullptr, TRUE);
#endif
    }

    // non-copy
    Tracker(const Tracker&) = delete;
    Tracker& operator=(const Tracker&) = delete;

#if defined(GDI_LT_CAPTURE_STACKS)
    static void CaptureStack(std::vector<void*>& out) {
        const unsigned maxFrames = 62;
        std::vector<void*> tmp(maxFrames);
        USHORT frames = CaptureStackBackTrace(1, maxFrames, tmp.data(), nullptr);
        out.assign(tmp.begin(), tmp.begin() + frames);
    }
#endif

#if defined(GDI_LT_CAPTURE_STACKS)
    static void ResolveAndPrintStack(std::ostream& os, const std::vector<void*>& stack) {
        char buf[sizeof(SYMBOL_INFO) + MAX_SYM_NAME * sizeof(TCHAR)];
        PSYMBOL_INFO pSym = reinterpret_cast<PSYMBOL_INFO>(buf);
        pSym->SizeOfStruct = sizeof(SYMBOL_INFO);
        pSym->MaxNameLen = MAX_SYM_NAME;

        IMAGEHLP_LINE64 line{};
        line.SizeOfStruct = sizeof(IMAGEHLP_LINE64);
        DWORD displacement32 = 0;

        for (size_t i = 0; i < stack.size(); ++i) {
            DWORD64 address = reinterpret_cast<DWORD64>(stack[i]);
            if (SymFromAddr(GetCurrentProcess(), address, nullptr, pSym)) {
                os << "      " << i << ": " << pSym->Name << "() [0x" << std::hex << address << std::dec
                   << "]
                      ";
            } else {
                os << "      " << i << ": [0x" << std::hex << address << std::dec
                   << "]
                      ";
            }
            DWORD displacement = 0;
            if (SymGetLineFromAddr64(GetCurrentProcess(), address, &displacement, &line)) {
                os << "           at " << line.FileName << ":" << line.LineNumber
                   << "
                      ";
            }
        }
    }
#endif

    std::mutex m_;
    std::unordered_map<uintptr_t, AllocationInfo> map_;

    // Frame snapshot: handles present at the start of the frame
    std::unordered_set<uintptr_t> frame_snapshot_;
    size_t frame_count_ = 0;
    clock_t::time_point last_frame_time_{};
};

} // namespace gdi_leak_tracker

// ------------------------- wrappers -------------------------------
// Inline wrappers call the real Win32 functions and inform the tracker.
// We declare wrappers BEFORE defining macros so wrapper code is not affected by the macros.

namespace gdi_leak_tracker {

inline void TrackAllocHandle(void* h, const char* type, const char* desc, const char* file, int line) {
    Tracker::Instance().TrackAlloc(h, type, desc, file, line);
}
inline void TrackFreeHandle(void* h) {
    Tracker::Instance().TrackFree(h);
}

} // namespace gdi_leak_tracker

// --- common allocators ---
inline HPEN TRACK_CreatePen(const char* file, int line, int fnStyle, int nWidth, COLORREF crColor) {
    HPEN h = ::CreatePen(fnStyle, nWidth, crColor);
    gdi_leak_tracker::TrackAllocHandle(h, "HPEN", nullptr, file, line);
    return h;
}

inline HBRUSH TRACK_CreateSolidBrush(const char* file, int line, COLORREF color) {
    HBRUSH h = ::CreateSolidBrush(color);
    gdi_leak_tracker::TrackAllocHandle(h, "HBRUSH", nullptr, file, line);
    return h;
}

inline HBRUSH TRACK_CreatePatternBrush(const char* file, int line, HBITMAP bmp) {
    HBRUSH h = ::CreatePatternBrush(bmp);
    gdi_leak_tracker::TrackAllocHandle(h, "HBRUSH", "pattern", file, line);
    return h;
}

inline HFONT TRACK_CreateFontIndirect(const char* file, int line, const LOGFONTW* lplf) {
    HFONT h = ::CreateFontIndirectW(lplf);
    gdi_leak_tracker::TrackAllocHandle(h, "HFONT", nullptr, file, line);
    return h;
}

inline HBITMAP TRACK_CreateCompatibleBitmap(const char* file, int line, HDC hdc, int cx, int cy) {
    HBITMAP h = ::CreateCompatibleBitmap(hdc, cx, cy);
    gdi_leak_tracker::TrackAllocHandle(h, "HBITMAP", "compatible", file, line);
    return h;
}

inline HBITMAP TRACK_CreateBitmap(const char* file, int line, int nWidth, int nHeight, UINT cPlanes, UINT cBitsPerPel,
    const void* lpvBits) {
    HBITMAP h = ::CreateBitmap(nWidth, nHeight, cPlanes, cBitsPerPel, lpvBits);
    gdi_leak_tracker::TrackAllocHandle(h, "HBITMAP", "raw", file, line);
    return h;
}

inline HBITMAP TRACK_CreateDIBSection(const char* file, int line, HDC hdc, const BITMAPINFO* pbmi, UINT iUsage,
    void** ppvBits, HANDLE hSection,
    DWORD dwOffset) {
    HBITMAP h = ::CreateDIBSection(hdc, pbmi, iUsage, ppvBits, hSection, dwOffset);
    gdi_leak_tracker::TrackAllocHandle(h, "HBITMAP", "DIB", file, line);
    return h;
}

inline HDC TRACK_CreateCompatibleDC(const char* file, int line, HDC hdc) {
    HDC h = ::CreateCompatibleDC(hdc);
    gdi_leak_tracker::TrackAllocHandle(h, "HDC", "compatible", file, line);
    return h;
}

// --- deallocators ---
inline BOOL TRACK_DeleteObject(HGDIOBJ ho) {
    gdi_leak_tracker::TrackFreeHandle(ho);
    return ::DeleteObject(ho);
}

inline BOOL TRACK_DeleteDC(HDC hdc) {
    gdi_leak_tracker::TrackFreeHandle(hdc);
    return ::DeleteDC(hdc);
}

inline int TRACK_ReleaseDC(HWND hwnd, HDC hdc) {
    // ReleaseDC does not free the DC in the same way; it returns the DC to the system.
    // We still remove it from tracking because it's no longer owned by the caller.
    gdi_leak_tracker::TrackFreeHandle(hdc);
    return ::ReleaseDC(hwnd, hdc);
}

// ---------- convenience macro remappings ----------
// After this point, user code that calls CreatePen/CreateSolidBrush/... will be
// redirected to the TRACK_* wrappers (but only in translation units that include this file).

#define CreatePen(fnStyle, nWidth, crColor) TRACK_CreatePen(__FILE__, __LINE__, fnStyle, nWidth, crColor)
#define CreateSolidBrush(color)             TRACK_CreateSolidBrush(__FILE__, __LINE__, color)
#define CreatePatternBrush(bmp)             TRACK_CreatePatternBrush(__FILE__, __LINE__, bmp)
#define CreateFontIndirect(lplf)            TRACK_CreateFontIndirect(__FILE__, __LINE__, lplf)
#define CreateFontIndirectW(lplf)           TRACK_CreateFontIndirect(__FILE__, __LINE__, lplf)

#define CreateCompatibleBitmap(hdc, cx, cy) TRACK_CreateCompatibleBitmap(__FILE__, __LINE__, hdc, cx, cy)
#define CreateBitmap(nWidth, nHeight, cPlanes, cBitsPerPel, lpvBits) \
    TRACK_CreateBitmap(__FILE__, __LINE__, nWidth, nHeight, cPlanes, cBitsPerPel, lpvBits)
#define CreateDIBSection(hdc, pbmi, iUsage, ppvBits, hSection, dwOffset) \
    TRACK_CreateDIBSection(__FILE__, __LINE__, hdc, pbmi, iUsage, ppvBits, hSection, dwOffset)

#define CreateCompatibleDC(hdc) TRACK_CreateCompatibleDC(__FILE__, __LINE__, hdc)

#define DeleteObject(ho)        TRACK_DeleteObject(ho)
#define DeleteDC(hdc)           TRACK_DeleteDC(hdc)
#define ReleaseDC(hwnd, hdc)    TRACK_ReleaseDC(hwnd, hdc)

#endif // GDILEAKTRACKER_H
