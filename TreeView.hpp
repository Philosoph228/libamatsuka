#ifndef TREEVIEW_H
#define TREEVIEW_H

#include "Window.hpp"

class TreeView : public Window {
public:
    TreeView() {}
    TreeView(HWND hwnd);
    virtual ~TreeView() {}

    BOOL DeleteAllItems();
    BOOL DeleteItem(HTREEITEM item);
    BOOL Expand(HTREEITEM item, bool expand = true);
    UINT GetCheckState(HTREEITEM item);
    UINT GetCount();
    BOOL GetItem(LPTVITEM item);
    LPARAM GetItemData(HTREEITEM item);
    HTREEITEM GetNextItem(HTREEITEM item, UINT flag);
    HTREEITEM GetSelection();
    HTREEITEM HitTest(LPTVHITTESTINFO hti, bool get_cursor_pos = false);
    HTREEITEM InsertItem(LPCWSTR text, int image, LPARAM param, bool hasChildren, HTREEITEM parent, HTREEITEM insert_after = TVI_LAST);
    BOOL SelectItem(HTREEITEM item);
    UINT SetCheckState(HTREEITEM item, BOOL check);
    HIMAGELIST SetImageList(HIMAGELIST image_list, INT image = TVSIL_NORMAL);
    BOOL SetItem(HTREEITEM item, LPCWSTR text);
    int SetItemHeight(SHORT cyItem);

protected:
    virtual void PreCreate(CREATESTRUCT& cs) override;
    virtual void OnCreate(HWND hwnd, LPCREATESTRUCT create_struct) override;
};

#endif  // TREEVIEW_H
