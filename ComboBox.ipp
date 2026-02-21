#include "Base.hpp"

#include "ComboBox.hpp"

WIN32_IMPL_INLINE
ComboBox::ComboBox(HWND hwnd) {
    SetHWND(hwnd);
}

WIN32_IMPL_INLINE
int ComboBox::AddItem(PCWSTR text, LPARAM data) {
    int index = ComboBox_AddString(m_hwnd, text);
    return ComboBox_SetItemData(m_hwnd, index, data);
}

WIN32_IMPL_INLINE
int ComboBox::AddString(PCWSTR text) {
    return ComboBox_AddString(m_hwnd, text);
}

WIN32_IMPL_INLINE
int ComboBox::DeleteString(int index) {
    return ComboBox_DeleteString(m_hwnd, index);
}

WIN32_IMPL_INLINE
int ComboBox::FindItemData(LPARAM data) {
    for (int i = 0; i < GetCount(); ++i) {
        if (data == GetItemData(i)) {
            return i;
        }
    }

    return CB_ERR;
}

WIN32_IMPL_INLINE
int ComboBox::GetCount() {
    return ComboBox_GetCount(m_hwnd);
}

WIN32_IMPL_INLINE
LRESULT ComboBox::GetItemData(int index) {
    return ComboBox_GetItemData(m_hwnd, index);
}

WIN32_IMPL_INLINE
int ComboBox::GetCurSel() {
    return ComboBox_GetCurSel(m_hwnd);
}

WIN32_IMPL_INLINE
void ComboBox::ResetContent() {
    ComboBox_ResetContent(m_hwnd);
}

WIN32_IMPL_INLINE
BOOL ComboBox::SetCueBannerText(PCWSTR text) {
    return ComboBox_SetCueBannerText(m_hwnd, text);
}

WIN32_IMPL_INLINE
int ComboBox::SetCurSel(int index) {
    return ComboBox_SetCurSel(m_hwnd, index);
}

WIN32_IMPL_INLINE
BOOL ComboBox::SetEditSel(int start, int end) {
    return SendMessage(CB_SETEDITSEL, start, end);
}

WIN32_IMPL_INLINE
int ComboBox::SetItemData(int index, LPARAM data) {
    return ComboBox_SetItemData(m_hwnd, index, data);
}

WIN32_IMPL_INLINE
void ComboBox::PreCreate(CREATESTRUCT& cs) {
    cs.dwExStyle = WS_EX_CLIENTEDGE;
    cs.lpszClass = WC_COMBOBOX;
    cs.style = CBS_DROPDOWN | CBS_HASSTRINGS | WS_CHILD | WS_TABSTOP | WS_VISIBLE;
}

WIN32_IMPL_INLINE
void ComboBox::OnCreate(HWND hwnd, LPCREATESTRUCT lpcs) {
    Window::OnCreate(hwnd, lpcs);
}
