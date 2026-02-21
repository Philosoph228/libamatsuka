#pragma once

#include "Window.hpp"

class ListBox : public Window {
public:
    void Attach(HWND hwnd) {
        Window::Attach(hwnd);
        InitListBox();
    }

    int AddString(std::wstring str) {
        return static_cast<int>(SendMessage(LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(str.c_str())));
    }

    int GetCurSel() const {
        return static_cast<int>(SendMessage(LB_GETCURSEL, 0, 0));
    }

    int GetText(int nItem, LPWSTR pszText) {
        return static_cast<int>(SendMessage(LB_GETTEXT, static_cast<WPARAM>(nItem), reinterpret_cast<LPARAM>(pszText)));
    }

    std::optional<std::wstring> GetText(int nItem) {
        int len = GetTextLen(nItem);
        if (len < 0)
            return std::nullopt;
        std::wstring text(len, '\0');
        len = GetText(nItem, &text[0]);
        if (len < 0)
            return std::nullopt;
        return std::move(text);
    }

    int GetTextLen(int nItem) const {
        return static_cast<int>(SendMessage(LB_GETTEXTLEN, static_cast<WPARAM>(nItem), 0));
    }

    int GetSelCount() const {
        return static_cast<int>(SendMessage(LB_GETSELCOUNT, 0, 0));
    }

    // raw wrapper: fills caller-provided array of ints with selected indices,
    // returns number of indices written (or LB_ERR on error)
    int GetSelItems(int cItems, LPINT rgIndex) const {
        return static_cast<int>(
            SendMessage(LB_GETSELITEMS, static_cast<WPARAM>(cItems), reinterpret_cast<LPARAM>(rgIndex)));
    }

    // convenience wrapper: returns a vector<int> of selected indices
    std::vector<int> GetSelItems() const {
        int count = GetSelCount();
        if (count <= 0)
            return {};
        std::vector<int> items(static_cast<size_t>(count));
        int got = GetSelItems(count, items.data());
        if (got <= 0) // LB_ERR or nothing selected
            return {};
        items.resize(static_cast<size_t>(got));
        return items;
    }

private:
    void InitListBox() {
        // AddString(L"Hello");
    }
};
