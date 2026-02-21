#include "Base.hpp"

#include "Util.hpp"

WIN32_IMPL_INLINE
std::string GetLastErrorAsString() {
    DWORD errorMessageID = GetLastError();
    if (errorMessageID == 0)
        return "No error";

    LPSTR messageBuffer = nullptr;
    size_t size =
        FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
            nullptr, errorMessageID, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPSTR)&messageBuffer, 0, nullptr);

    std::string message(messageBuffer, size);
    LocalFree(messageBuffer);
    return message;
}

WIN32_IMPL_INLINE
void NormalizeRect(LPRECT prc) {
    int nTemp;
    if (prc->left > prc->right) {
        nTemp = prc->left;
        prc->left = prc->right;
        prc->right = nTemp;
    }

    if (prc->top > prc->bottom) {
        nTemp = prc->top;
        prc->top = prc->bottom;
        prc->bottom = nTemp;
    }
}

WIN32_IMPL_INLINE
HBITMAP LoadBitmap32bpp(HINSTANCE hInstance, LPCWSTR lpBitmapName) {
    return (HBITMAP)LoadImage(hInstance, lpBitmapName, IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION);
}

WIN32_IMPL_INLINE
std::string WideToUtf8(const std::wstring& wide) {
    if (wide.empty()) {
        return "";
    }

    int len = ::WideCharToMultiByte(CP_UTF8, 0, wide.c_str(), -1, nullptr, 0, nullptr, nullptr);
    if (len <= 0) {
        return "";
    }

    std::string utf8(len, '\0');
    ::WideCharToMultiByte(CP_UTF8, 0, wide.c_str(), -1, utf8.data(), len, nullptr, nullptr);

    // Remove the trailing null terminator
    utf8.resize(len - 1);

    return utf8;
}

WIN32_IMPL_INLINE
std::wstring Utf8ToWide(const std::string& utf8) {
    if (utf8.empty()) {
        return L"";
    }

    int wlen = ::MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), -1, nullptr, 0);
    if (wlen <= 0) {
        return L"";
    }

    std::wstring wstr(wlen, L'\0');
    ::MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), -1, wstr.data(), wlen);

    // Удалить завершающий нуль
    wstr.resize(wlen - 1);

    return wstr;
}

WIN32_IMPL_INLINE
std::wstring NormalizeSpaces(const std::wstring& input) {
    std::wstring result;
    result.reserve(input.size());

    bool inSpace = false;
    bool atLineStart = true;

    for (size_t i = 0; i < input.size(); ++i) {
        wchar_t ch = input[i];

        if (ch == L'\r') {
            // skip carriage return but preserve newline as \n
            result.push_back(L'\r');
            continue;
        } else if (ch == L'\n') {
            // trim any trailing space before newline
            if (!result.empty() && result.back() == L' ')
                result.pop_back();

            result.push_back(L'\n');
            atLineStart = true;
            inSpace = false;
        } else if (iswspace(ch)) {
            // Only spaces/tabs — collapse to one ' '
            if (!atLineStart && !inSpace) {
                result.push_back(L' ');
                inSpace = true;
            }
        } else {
            result.push_back(ch);
            inSpace = false;
            atLineStart = false;
        }
    }

    // Trim trailing space at end of text
    if (!result.empty() && result.back() == L' ')
        result.pop_back();

    return result;
}

WIN32_IMPL_INLINE
BOOL OffsetRect(RECT* prc, POINT pt) {
    return ::OffsetRect(prc, pt.x, pt.y);
}

WIN32_IMPL_INLINE
BOOL Rectangle(HDC hdc, RECT rc) {
    return ::Rectangle(hdc, rc.left, rc.top, rc.right, rc.bottom);
}

