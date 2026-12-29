/////////////////////////////
// MainDialog.cpp
//

#include "pch.h"
#include "MainDialog.h"
#include "resource.h"
#include <iostream>
#include <filesystem>

namespace fs = std::filesystem;

/////////////////////////////////
// CMainDialog function definitions
//

// Constructor.
CMainDialog::CMainDialog(UINT resID) : CDialog(resID)
{
}

// Copies the complete project from the appropriate BoilerPlate folder.
// Can throw a fs::filesystem_error exception.
void CMainDialog::CopyFromBoilerPlate(std::wstring_view pathName)
{
    int radioButtonID = GetSelectedRadioButton();
    fs::path source;
    switch (radioButtonID)
    {
    case IDC_RADIO1: source = L"..\\BoilerPlates\\Console App"; break;
    case IDC_RADIO2: source = L"..\\BoilerPlates\\Dialog App"; break;
    case IDC_RADIO3: source = L"..\\BoilerPlates\\Frame App"; break;
    case IDC_RADIO4: source = L"..\\BoilerPlates\\Docking Frame App"; break;
    case IDC_RADIO5: source = L"..\\BoilerPlates\\Ribbon Frame App"; break;
    case IDC_RADIO6: source = L"..\\BoilerPlates\\Windows App"; break;
    default: source = L"..\\BoilerPlates\\Windows App"; break;
    }

    const auto copyOptions = fs::copy_options::recursive;
    fs::copy(source, pathName, copyOptions);

    CString output;
    output << L"Copied project from: " << source << L" to " << pathName << L'\n';
    Trace(output);
}

// Process the dialog's window messages.
INT_PTR CMainDialog::DialogProc(UINT msg, WPARAM wparam, LPARAM lparam)
{
    try
    {
    //  switch (msg)
    //  {
    //  Additional messages to be handled go here
    //  }

        // Pass unhandled messages on to parent DialogProc.
        return DialogProcDefault(msg, wparam, lparam);
    }

    catch (const CException& e)
    {
        // Display the exception and continue.
        CString str1;
        str1 << e.GetText() << L'\n' << e.GetErrorString();

        CString str2;
        str2 << L"Error: " << e.what();
        TaskDialogBox(nullptr, str1, str2, TD_ERROR_ICON);
    }

    // Catch all unhandled std::exception types.
    catch (const std::exception& e)
    {
        // Display the exception and continue.
        CString str1;
        str1 << L"Error: " << e.what();
        TaskDialogBox(nullptr, str1, L"Error: std::exception", TD_ERROR_ICON);
    }

    return 0;
}

// Returns the resource ID of the selected radio button.
int CMainDialog::GetSelectedRadioButton()
{
    int selectedId = 0;

    for (int id = IDC_RADIO1; id <= IDC_RADIO6; ++id)
    {
        if (IsDlgButtonChecked(id) == BST_CHECKED)
        {
            selectedId = id;
            break;
        }
    }

    return selectedId;
}

bool CMainDialog::IsValidProjectName(std::wstring_view projectName)
{
    // Empty strings and any of the .^*<> characters are invalid.
    if (projectName.empty() || projectName.find_first_of(L".^*<>") != std::wstring::npos)
        return false;

    return true;
}

// Respond to the command messages (WM_COMMAND) from the dialog's controls.
BOOL CMainDialog::OnCommand(WPARAM wparam, LPARAM)
{
    UINT id = LOWORD(wparam);
    switch (id)
    {
    case IDC_CREATE_PROJECT: return OnCreateProject();
    default:                 return FALSE;
    }
}

// Creates the new project using the name specified in the dialog.
BOOL CMainDialog::OnCreateProject()
{
    Trace(L"\n*** Creating a new Win32++ project ***\n");

    // Retrieve the project name from the dialog.
    std::wstring projectName = m_projectName.GetWindowText().c_str();

    if (!IsValidProjectName(projectName))
    {
        TaskDialogBox(*this, L"Invalid Project Name", L"Failed!", TD_WARNING_ICON);
        return FALSE;
    }

    try
    {
        std::wstring pathName = L"..\\..\\" + projectName;
        fs::path dirPath = projectName;

        if (fs::exists(pathName))
        {
            CString output;
            output << L"Folder: '" << projectName.c_str() << L"' already exists";
            Trace(L"*** Win32++ project creation failed. " + output + L" ***\n\n");
            TaskDialogBox(*this, output, L"Failed!", TD_WARNING_ICON);
            return FALSE;
        }

        // Create the new project's folder.
        if (fs::create_directories(pathName))
        {
            // Copy the project's files from the boilerplates.
            CopyFromBoilerPlate(pathName);

            // Rename project files.
            RenameProjectFiles(projectName);

            // Replace "NewProject" text with the project name in each of the project files.
            ReplaceTextInFiles(projectName);

            CString output;
            output <<  L"Win32++ Project: '" << projectName << L"' successfully created";
            Trace(L"*** " + output + L" ***\n\n");
            TaskDialogBox(*this, output.c_str(), L"Succeeded!");
            EndDialog(0);
        }
        else
        {
            CString output = L"Failed to create folder";
            Trace(L"*** Win32++ project creation failed. " + output + L" ***\n\n");
            TaskDialogBox(*this, output, L"Failed!", TD_WARNING_ICON);
            return FALSE;
        }
    }
    catch (const fs::filesystem_error& e)
    {
        CString output(e.what());
        Trace(L"*** Win32++ project creation failed. " + output + L" ***\n\n");
        TaskDialogBox(*this, output, L"Failed!", TD_ERROR_ICON);
        return FALSE;
    }
    catch (const CFileException& e)
    {
        CString output;
        output << e.GetFilePath() << L"\n" << e.GetText();
        Trace(L"*** Win32++ project creation failed. " + output + L" ***\n\n");
        TaskDialogBox(*this, output, L"Failed!", TD_ERROR_ICON);
        return FALSE;
    }

    return TRUE;
}

// Called when the dialog window is destroyed.
void CMainDialog::OnDestroy()
{
    // End the application
    ::PostQuitMessage(0);
}

// Called before the dialog is about to be displayed.
BOOL CMainDialog::OnInitDialog()
{
    // Set the application icon.
    SetIconLarge(IDW_MAIN);
    SetIconSmall(IDW_MAIN);

    // Attach member variables to the dialog controls.
    AttachItem(IDC_CREATE_PROJECT, m_createButton);
    AttachItem(IDC_PROJECT_NAME, m_projectName);

    // Set the initial text for the edit control.
    m_projectName.SetWindowText(L"NewProject");

    // Select the first radio button.
    CheckRadioButton(IDC_RADIO1, IDC_RADIO3, IDC_RADIO1);

    return TRUE;
}

// Renames the project's project files to match the project name.
// Can throw a fs::filesystem_error exception.
void CMainDialog::RenameProjectFiles(std::wstring_view projectName)
{
    fs::path folderPath = L"..\\..";
    folderPath /= projectName;
    folderPath /= L"ProjectFiles";

    // Rename each project file, while keeping the extension.
    for (const auto& entry : fs::directory_iterator(folderPath))
    {
        fs::path oldPath = entry.path();
        fs::path newFilename(projectName);
        newFilename += oldPath.stem().extension(); // for a filename like X.vcxproj.filters
        newFilename += oldPath.extension();
        fs::path newPath = folderPath / newFilename;
        fs::rename(oldPath, newPath);

        CString output;
        output << L"Renamed: " << oldPath.filename() << L" to " << newPath.filename() << L'\n';
        Trace(output);
    }
}

// Replaces the "NewProject" string in the project files with the
// project name. Can throw a CFileException.
void CMainDialog::ReplaceTextInFiles(std::wstring_view projectName)
{
    const std::wstring target = L"NewProject";
    fs::path folderPath = L"..\\..";
    folderPath /= projectName;
    folderPath /= L"ProjectFiles";

    for (const auto& entry : fs::directory_iterator(folderPath))
    {
        // Read the entire file into a wide string.
        std::wifstream inFile(entry.path(), std::ios::binary);
        if (!inFile)
            throw CFileException(entry.path().c_str(), L"Failed to read from file");
        std::wostringstream buffer;
        buffer << inFile.rdbuf();
        std::wstring content = buffer.str();
        inFile.close();

        // Replace all occurrences of "NewProject" in the content string.
        if (target.empty()) return;
        size_t start_pos = 0;
        while ((start_pos = content.find(target, start_pos)) != std::wstring::npos)
        {
            content.replace(start_pos, target.length(), projectName);
            start_pos += projectName.length();
        }

        // Write the updated string back to the file.
        std::wofstream outFile(entry.path(), std::ios::binary | std::ios::trunc);
        if (!outFile)
            throw CFileException(entry.path().c_str(), L"Failed to write to file");
        outFile << content;

        CString output;
        output << L"Replaced text in" << entry.path().c_str() << "\n";
        Trace(output);
    }
}
