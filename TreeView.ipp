#include "Base.hpp"

#include "TreeView.hpp"

WIN32_IMPL_INLINE
TreeView::TreeView(HWND hwnd) {
    SetHWND(hwnd);
}

WIN32_IMPL_INLINE
void TreeView::PreCreate(CREATESTRUCT& cs) {
    cs.dwExStyle = WS_EX_CLIENTEDGE;
    cs.lpszClass = WC_TREEVIEW;
    cs.style = WS_CHILD | WS_VISIBLE | WS_TABSTOP | TVS_HASBUTTONS | TVS_HASLINES | TVS_LINESATROOT;
}

WIN32_IMPL_INLINE
void TreeView::OnCreate(HWND hwnd, LPCREATESTRUCT create_struct) {
    TreeView_SetExtendedStyle(hwnd, TVS_EX_DOUBLEBUFFER, 0);
    Window::OnCreate(hwnd, create_struct);
}

////////////////////////////////////////////////////////////////////////////////

WIN32_IMPL_INLINE
BOOL TreeView::DeleteAllItems() {
    return TreeView_DeleteAllItems(m_hwnd);
}

WIN32_IMPL_INLINE
BOOL TreeView::DeleteItem(HTREEITEM item) {
    return TreeView_DeleteItem(m_hwnd, item);
}

WIN32_IMPL_INLINE
BOOL TreeView::Expand(HTREEITEM item, bool expand) {
    return TreeView_Expand(m_hwnd, item, expand ? TVE_EXPAND : TVE_COLLAPSE);
}

WIN32_IMPL_INLINE
UINT TreeView::GetCheckState(HTREEITEM item) {
    return TreeView_GetCheckState(m_hwnd, item);
}

WIN32_IMPL_INLINE
UINT TreeView::GetCount() {
    return TreeView_GetCount(m_hwnd);
}

WIN32_IMPL_INLINE
BOOL TreeView::GetItem(LPTVITEM item) {
    return TreeView_GetItem(m_hwnd, item);
}

WIN32_IMPL_INLINE
LPARAM TreeView::GetItemData(HTREEITEM item) {
    TVITEM tvi = {0};
    tvi.mask = TVIF_PARAM;
    tvi.hItem = item;
    TreeView_GetItem(m_hwnd, &tvi);

    return tvi.lParam;
}

WIN32_IMPL_INLINE
HTREEITEM TreeView::GetNextItem(HTREEITEM item, UINT flag) {
    return TreeView_GetNextItem(m_hwnd, item, flag);
}

WIN32_IMPL_INLINE
HTREEITEM TreeView::GetSelection() {
    return TreeView_GetSelection(m_hwnd);
}

WIN32_IMPL_INLINE
HTREEITEM TreeView::HitTest(LPTVHITTESTINFO hti, bool get_cursor_pos) {
    if (get_cursor_pos) {
        GetCursorPos(&hti->pt);
        ::ScreenToClient(m_hwnd, &hti->pt);
    }

    return TreeView_HitTest(m_hwnd, hti);
}

WIN32_IMPL_INLINE
HTREEITEM TreeView::InsertItem(LPCWSTR text, int image, LPARAM param, bool hasChildren, HTREEITEM parent, HTREEITEM insert_after) {
    TVITEM tvi = {0};
    tvi.mask = TVIF_TEXT | TVIF_PARAM | TVIF_CHILDREN;
    tvi.pszText = const_cast<LPWSTR>(text);
    tvi.lParam = param;
    tvi.cChildren = hasChildren ? 1 : 0;

    if (image > -1) {
        tvi.mask |= TVIF_IMAGE | TVIF_SELECTEDIMAGE;
        tvi.iImage = image;
        tvi.iSelectedImage = image;
    }

    TVINSERTSTRUCT tvis = {0};
    tvis.item = tvi;
    tvis.hInsertAfter = insert_after;
    tvis.hParent = parent;

    HTREEITEM hItem = TreeView_InsertItem(m_hwnd, &tvis);
    return hItem;
}

WIN32_IMPL_INLINE
BOOL TreeView::SelectItem(HTREEITEM item) {
    return TreeView_Select(m_hwnd, item, TVGN_CARET);
}

WIN32_IMPL_INLINE
UINT TreeView::SetCheckState(HTREEITEM item, BOOL check) {
    TVITEM tvi = {0};
    tvi.mask = TVIF_HANDLE | TVIF_STATE;
    tvi.hItem = item;
    tvi.stateMask = TVIS_STATEIMAGEMASK;
    tvi.state = INDEXTOSTATEIMAGEMASK(check + 1);

    return TreeView_SetItem(m_hwnd, &tvi);
}

WIN32_IMPL_INLINE
HIMAGELIST TreeView::SetImageList(HIMAGELIST image_list, INT image) {
    return TreeView_SetImageList(m_hwnd, image_list, image);
}

WIN32_IMPL_INLINE
BOOL TreeView::SetItem(HTREEITEM item, LPCWSTR text) {
    TVITEM tvi = {0};
    tvi.mask = TVIF_HANDLE;
    tvi.hItem = item;

    if (!TreeView_GetItem(m_hwnd, &tvi))
        return FALSE;

    tvi.mask |= TVIF_TEXT;
    tvi.pszText = const_cast<LPWSTR>(text);
    return TreeView_SetItem(m_hwnd, &tvi);
}

WIN32_IMPL_INLINE
int TreeView::SetItemHeight(SHORT cyItem) {
    return TreeView_SetItemHeight(m_hwnd, cyItem);
}
