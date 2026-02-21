#pragma once

#include <string>

const std::wstring g_defaultClassName = L"DefaultW";

class DynamicLayout;

class Window {
public:
    Window();

    Window(Window&& other) noexcept
        : m_hwnd(other.m_hwnd) {
        other.m_hwnd = nullptr;
    }

    Window& operator=(Window&& other) noexcept {
        if (this != &other) {
            Destroy();
            m_hwnd = other.m_hwnd;
            other.m_hwnd = nullptr;
        }
        return *this;
    }

    Window(HWND hwnd);

    virtual ~Window();

    virtual HWND Create(HWND hwndParent);
    virtual HWND Create(DWORD dwExStyle, PCWSTR pcszClassName, PCWSTR pcszTitle, DWORD dwStyle, int x, int y, int cx,
        int cy, HWND hwndParent, HMENU hMenu, LPVOID param);
    virtual void Destroy();
    virtual void PreCreate(CREATESTRUCT& cs);
    virtual void PreRegisterClass(WNDCLASSEX& wcex);

    virtual void Attach(HWND hwnd);
    HWND Detach();

    BOOL IsWindow() const;
    LRESULT SendMessage(UINT message, WPARAM wParam, LPARAM lParam) const;
    BOOL PostMessage(UINT message, WPARAM wParam, LPARAM lParam) const;
    BOOL Show(int cmd_show = SW_SHOWNORMAL) const;

    HWND GetHWND() const;
    void SetHWND(HWND hwnd);

    void ScreenToClient(PRECT pRect) const {
        if (!(m_hwnd && ::IsWindow(m_hwnd))) {
            throw;
        }
        ::ScreenToClient(m_hwnd, (PPOINT)pRect);
        ::ScreenToClient(m_hwnd, ((PPOINT)pRect) + 1);
    }

    BOOL SetPosition(HWND hwndInsertAfter, int x, int y, int w, int h, UINT flags) const;

    DWORD GetStyle() const;
    DWORD SetStyle(DWORD dwStyle) const;
    BOOL ModifyStyle(DWORD dwRemove, DWORD dwAdd, UINT nFlags = 0) const;

    DWORD GetExStyle() const;

    std::wstring GetText() const;
    LRESULT SetText(PCWSTR text) const;
    LRESULT SetText(const std::wstring& text) const;

    int GetTextLength() const;

    bool SetWindowPos(HWND hwndInsertAfter, int x, int y, int cx, int cy, UINT uFlags) {
        return !!::SetWindowPos(m_hwnd, hwndInsertAfter, x, y, cx, cy, uFlags);
    }

    BOOL GetClientRect(LPRECT lpRect) const {
        return ::GetClientRect(m_hwnd, lpRect);
    }

    RECT GetClientRect() const {
        RECT rect{};
        GetClientRect(&rect);
        return rect;
    }

    void Invalidate(BOOL bErase = TRUE) const {
        if (IsWindow())
            ::InvalidateRgn(m_hwnd, nullptr, bErase);
    }

    void Update() const {
        if (IsWindow())
            ::UpdateWindow(m_hwnd);
    }

    // Dynamic layout
    DynamicLayout* GetDynamicLayout();
    void EnableDynamicLayout(bool enable = true);
    void ResizeDynamicLayout();
    BOOL LoadDynamicLayoutResource(PCWSTR pszResourceName);
    BOOL InitDynamicLayout();
    bool IsDynamicLayoutEnabled() const;

    LRESULT DefaultWndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);
    virtual LRESULT WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);
    static LRESULT CALLBACK StaticWndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);

protected:
    virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
    virtual void OnCreate(HWND hwnd, LPCREATESTRUCT lpcs);
    virtual BOOL OnDestroy();
    virtual void OnSize(UINT message, UINT type, SIZE size);
    virtual void OnPaint(HDC hdc, PPAINTSTRUCT pps);
    virtual void OnKeyDown(UINT vk, int cRepeat, UINT flags);
    virtual void OnKeyUp(UINT vk, int cRepeat, UINT flags);
    virtual void OnChar(wchar_t ch, int cRepeat);
    virtual void OnMouseMove(int x, int y, UINT keyFlags);
    virtual void OnMouseWheel(int xPos, int yPos, int zDelta, UINT fwKeys);
    virtual void OnLButtonDown(int x, int y, UINT keyFlags);
    virtual void OnLButtonUp(int x, int y, UINT keyFlags);
    virtual void OnRButtonDown(int x, int y, UINT keyFlags);
    virtual void OnRButtonUp(int x, int y, UINT keyFlags);
    virtual void OnMButtonDown(int x, int y, UINT keyFlags);
    virtual void OnMButtonUp(int x, int y, UINT keyFlags);
    BOOL RegisterClass(WNDCLASSEX& wcex) const;
    HFONT m_hFont;
    HMENU m_hMenu;
    HWND m_hParent;
    HWND m_hwnd;
    HINSTANCE m_hInstance;
    CREATESTRUCT m_createStruct{};
    WNDCLASSEX m_windowClass{};
    WNDPROC m_pfnPrevWindowProc;
    BOOL m_fCustomControl;

private:
    void Subclass(HWND hwnd);
    void UnSubclass();
    DynamicLayout* m_pDynamicLayout;
    static Window* m_currentWindow;
};
