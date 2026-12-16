/////////////////////////////
// MainDialog.h
//

#pragma once

/////////////////////////////////////////////////////
// CMainDialog manages the application's main dialog.
//
class CMainDialog : public CDialog
{
public:
    CMainDialog(UINT resID);
    virtual ~CMainDialog() override = default;

    void CopyFromBoilerPlate(std::wstring_view pathName);
    int  GetSelectedRadioButton();
    bool IsValidProjectName(std::wstring_view projectName);
    void RenameProjectFiles(std::wstring_view projectName);
    void ReplaceTextInFiles(std::wstring_view projectName);

protected:
    virtual void    OnDestroy() override;
    virtual BOOL    OnInitDialog() override;
    virtual INT_PTR DialogProc(UINT msg, WPARAM wparam, LPARAM lparam) override;
    virtual BOOL    OnCommand(WPARAM wparam, LPARAM lparam) override;

private:
    CMainDialog(const CMainDialog&) = delete;
    CMainDialog& operator=(const CMainDialog&) = delete;

    BOOL OnCreateProject();

    CButton m_createButton;
    CEdit   m_projectName;
};

