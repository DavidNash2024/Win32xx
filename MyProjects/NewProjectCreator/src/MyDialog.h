/////////////////////////////
// MyDialog.h
//

#pragma once

///////////////////////////////////////////////////
// CMyDialog manages the application's main dialog.
class CMyDialog : public CDialog
{
public:
    CMyDialog(UINT resID);
    virtual ~CMyDialog() override = default;

    void CopyFromBoilerPlate(const std::wstring& pathName);
    int  GetSelectedRadioButton();
    void RenameProjectFiles(const std::wstring& projectName);
    void ReplaceTextInFiles(const std::wstring& projectName);

protected:
    virtual void    OnDestroy() override;
    virtual BOOL    OnInitDialog() override;
    virtual INT_PTR DialogProc(UINT msg, WPARAM wparam, LPARAM lparam) override;
    virtual BOOL    OnCommand(WPARAM wparam, LPARAM lparam) override;

private:
    CMyDialog(const CMyDialog&) = delete;
    CMyDialog& operator=(const CMyDialog&) = delete;

    BOOL OnCreateProject();

    CButton m_createButton;
    CEdit   m_projectName;
};

