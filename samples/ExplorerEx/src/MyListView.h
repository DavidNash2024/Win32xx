/////////////////////////////
// MyListView.h
//

#pragma once

#include "ShellWrapper.h"

using namespace ShellWrapper;

// Struct used by the compare function.
struct SortViewItems
{
    SortViewItems(int column, bool isSortDown) : m_column(column), m_isSortDown(isSortDown)
    {}
    int m_column;
    bool m_isSortDown;
};

// IDs for the sorting arrow.
const int SHOW_NO_ARROW = 1;
const int SHOW_UP_ARROW = 2;
const int SHOW_DOWN_ARROW = 3;


//////////////////////////////////////////////////
// CMyListView manages a list view control.
// The list view control is used to display files.
class CMyListView : public CListView
{
public:
    CMyListView() = default;
    virtual ~CMyListView() override = default;
    void DisplayFolder(CShellFolder& parentFolder, Cpidl& cpidlParent, Cpidl& cpidlRel);
    void DoDisplay();
    CHeader& GetListHeader() { return m_header; }
    int GetColumnWidthDips(int column) const;
    BOOL SetColumnWidthDips(int column, int width);
    BOOL SetHeaderSortImage(int  columnIndex, int showArrow);
    void SortColumn(int column, bool isSortDown);
    void ViewLargeIcons();
    void ViewList();
    void ViewSmallIcons();
    void ViewReport();

protected:
    virtual void OnAttach() override;
    virtual void OnDestroy() override;
    virtual LRESULT OnNotify(WPARAM wparam, LPARAM lparam) override;
    virtual LRESULT OnLVColumnClick(LPNMITEMACTIVATE pnmitem);
    virtual LRESULT OnLVNDispInfo(NMLVDISPINFO* pdi);
    virtual LRESULT OnNMRClick(LPNMHDR pNMHDR);
    virtual LRESULT OnNMReturn(LPNMHDR pNMHDR);
    virtual LRESULT OnNotifyReflect(WPARAM wparam, LPARAM lparam) override;
    virtual void PreCreate(CREATESTRUCT& cs) override;
    virtual LRESULT WndProc(UINT msg, WPARAM wparam, LPARAM lparam) override;

private:
    CMyListView(const CMyListView&) = delete;
    CMyListView& operator=(const CMyListView&) = delete;

    // ListItemData is a nested class inside CMyListView.
    // Each list view item has a pointer to ListItemData.
    class ListItemData
    {
    public:
        ListItemData(Cpidl& cpidlParent, Cpidl& cpidlRel, CShellFolder& parentFolder);
        ~ListItemData();

        CShellFolder& GetParentFolder() {return m_parentFolder;}
        Cpidl& GetFullCpidl() {return m_cpidlFull;}
        Cpidl& GetRelCpidl()  {return m_cpidlRel;}

        ULONGLONG m_fileSize;
        FILETIME  m_fileTime;
        CString   m_fileType;
        bool      m_isFolder;
        int       m_imageIndex = -1;
        int       m_imageDpi = 0;

    private:
        Cpidl        m_cpidlFull;     // Fully Qualified PIDL
        Cpidl        m_cpidlRel;      // Relative PIDL
        CShellFolder m_parentFolder;  // Parent IShellFolder
    };  // class ListItemData (nested class)

    using ListItemDataPtr = std::unique_ptr<ListItemData>;

    static int CALLBACK CompareFunction(LPARAM param1, LPARAM param2, LPARAM pSortViewItems);
    static ULONGLONG FileTimeToULL(FILETIME ft);

    void DoBackgroundMenu(CPoint& ptScreen);
    void DoContextMenu(CPoint& ptScreen);
    void DoDefault(int item);
    void DoItemMenu(LPINT pItems, UINT items, CPoint& ptScreen);
    int  EnsureImageIndex(ListItemData& item);
    void EnumObjects(CShellFolder& cPFolder, Cpidl& cpidlFull);
    void GetFileSizeText(ULONGLONG fileSize, LPWSTR string);
    void GetLastWriteTime(FILETIME modified, LPWSTR string);
    int GetMinimumColumnWidth(int column) const;
    BOOL SetColumnWidthWithMinimum(int column, int width);
    void SetImageLists();

    // Member variables
    int           m_columnDpi = USER_DEFAULT_SCREEN_DPI;
    CHeader       m_header;          // The list-view's header control
    Cpidl         m_cpidlCurFull;    // Fully qualified pidl
    CShellFolder  m_csfCurFolder;    // Current Folder
    CContextMenu2 m_ccm2;
    CImageList    m_largeImages;
    CImageList    m_smallImages;
    std::vector <ListItemDataPtr> m_pItems; // vector of smart pointers.
};

