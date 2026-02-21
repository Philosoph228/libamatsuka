#pragma once

#define DIB_STRIDE(width, bitsPerPixel) ((((width) * (bitsPerPixel) + 31) & ~31) / 8)

#define RECTWIDTH(rc)                   ((rc).right - (rc).left)
#define RECTHEIGHT(rc)                  ((rc).bottom - (rc).top)

static constexpr COLORREF COLORREF_BLACK = RGB(0x00, 0x00, 0x00);
static constexpr COLORREF COLORREF_WHITE = RGB(0xFF, 0xFF, 0xFF);
static constexpr COLORREF COLORREF_GRAY = RGB(0x80, 0x80, 0x80);
static constexpr COLORREF COLORREF_DARKGRAY = RGB(0x40, 0x40, 0x40);
static constexpr COLORREF COLORREF_LIGHTGRAY = RGB(0xC0, 0xC0, 0xC0);

static constexpr COLORREF COLORREF_RED = RGB(0xFF, 0x00, 0x00);
static constexpr COLORREF COLORREF_DARKRED = RGB(0x80, 0x00, 0x00);

static constexpr COLORREF COLORREF_GREEN = RGB(0x00, 0xFF, 0x00);
static constexpr COLORREF COLORREF_DARKGREEN = RGB(0x00, 0x80, 0x00);

static constexpr COLORREF COLORREF_BLUE = RGB(0x00, 0x00, 0xFF);
static constexpr COLORREF COLORREF_DARKBLUE = RGB(0x00, 0x00, 0x80);
static constexpr COLORREF COLORREF_LIGHTBLUE = RGB(0x88, 0x88, 0xFF);

static constexpr COLORREF COLORREF_CYAN = RGB(0x00, 0xFF, 0xFF);
static constexpr COLORREF COLORREF_DARKCYAN = RGB(0x00, 0x80, 0x80);

static constexpr COLORREF COLORREF_MAGENTA = RGB(0xFF, 0x00, 0xFF);
static constexpr COLORREF COLORREF_DARKMAGENTA = RGB(0x80, 0x00, 0x80);

static constexpr COLORREF COLORREF_YELLOW = RGB(0xFF, 0xFF, 0x00);
static constexpr COLORREF COLORREF_DARKYELLOW = RGB(0x80, 0x80, 0x00);

static constexpr COLORREF COLORREF_ORANGE = RGB(0xFF, 0xA5, 0x00);
static constexpr COLORREF COLORREF_BROWN = RGB(0xA5, 0x2A, 0x2A);
static constexpr COLORREF COLORREF_BEIGE = RGB(0xF5, 0xF5, 0xDC);
static constexpr COLORREF COLORREF_IVORY = RGB(0xFF, 0xFF, 0xF0);

static constexpr COLORREF COLORREF_APRICOT = RGB(0xFB, 0xCE, 0xB1);      // #FBCEB1
static constexpr COLORREF COLORREF_LIGHTAPRICOT = RGB(0xFD, 0xE6, 0xD8); // #FDE6D8

std::string GetLastErrorAsString();

void NormalizeRect(LPRECT prc);

// Load 32bpp image strip (BMP)
HBITMAP LoadBitmap32bpp(HINSTANCE hInstance, LPCWSTR lpBitmapName);

// String utilities
std::string WideToUtf8(const std::wstring& wide);
std::wstring Utf8ToWide(const std::string& utf8);
std::wstring NormalizeSpaces(const std::wstring& input);

BOOL OffsetRect(RECT* prc, POINT pt);
BOOL Rectangle(HDC hdc, RECT rc);
