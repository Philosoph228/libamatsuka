class Edit : public Window {
public:
    Edit() {}

    Edit(HWND hWnd) {
        SetHWND(hWnd);
    }

    virtual ~Edit() {}

    void OnPaint(HDC hdc, LPPAINTSTRUCT ps) override {}

    virtual void AppendText(std::wstring text) {
        SendMessage(EM_SETSEL, static_cast<WPARAM>(-1), static_cast<LPARAM>(-1));
        SendMessage(EM_REPLACESEL, FALSE, reinterpret_cast<LPARAM>(text.c_str()));
    }

    LRESULT WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) override {
        switch (message) {
        case WM_CTLCOLORSTATIC: {
            HDC hdc = reinterpret_cast<HDC>(wParam);
            ::SetBkColor(hdc, RGB(255, 0, 0));
            ::SetTextColor(hdc, RGB(255, 0, 0));
            HBRUSH redBrush = ::CreateSolidBrush(RGB(255, 0, 0));
            return reinterpret_cast<LRESULT>(redBrush);
        }
        }

        return DefaultWndProc(hwnd, message, wParam, lParam);
    }

    void Attach(HWND hwnd) override {
        //m_fCustomControl = true;
        Window::Attach(hwnd);
    }

protected:
    virtual void PreCreate(CREATESTRUCT& cs) {
        cs.dwExStyle = 0;
        cs.lpszClass = WC_EDIT;
        cs.style = WS_CHILD | WS_VISIBLE;
    }

    virtual void OnCreate(HWND hWnd, LPCREATESTRUCT lpcs) {
        Window::OnCreate(hWnd, lpcs);
    }
};
