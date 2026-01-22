#include <wx/wx.h>
#include <sqlite3.h>

class MyApp : public wxApp {
public:
    virtual bool OnInit();
};

class MyFrame : public wxFrame {
public:
    MyFrame();

private:
    sqlite3* db;
    wxTextCtrl* usernameField;
    wxTextCtrl* passwordField;

    void OnLogin(wxCommandEvent& event);
    void OnRegister(wxCommandEvent& event);
    bool CreateAccount(const wxString& username, const wxString& password);
    bool LoginAccount(const wxString& username, const wxString& password);

    wxDECLARE_EVENT_TABLE();
};

enum {
    ID_LOGIN = 1,
    ID_REGISTER = 2
};

wxBEGIN_EVENT_TABLE(MyFrame, wxFrame)
EVT_BUTTON(ID_LOGIN, MyFrame::OnLogin)
EVT_BUTTON(ID_REGISTER, MyFrame::OnRegister)
wxEND_EVENT_TABLE()

wxIMPLEMENT_APP(MyApp);

bool MyApp::OnInit() {
    MyFrame* frame = new MyFrame();
    frame->Show(true);
    return true;
}

MyFrame::MyFrame() : wxFrame(NULL, wxID_ANY, "Simple Bank with wxWidgets + SQLite", wxDefaultPosition, wxSize(300, 200)) {
    wxPanel* panel = new wxPanel(this);

    new wxStaticText(panel, wxID_ANY, "Username:", wxPoint(10, 10));
    usernameField = new wxTextCtrl(panel, wxID_ANY, "", wxPoint(100, 10), wxSize(150, 25));

    new wxStaticText(panel, wxID_ANY, "Password:", wxPoint(10, 50));
    passwordField = new wxTextCtrl(panel, wxID_ANY, "", wxPoint(100, 50), wxSize(150, 25), wxTE_PASSWORD);

    new wxButton(panel, ID_LOGIN, "Login", wxPoint(40, 100), wxSize(80, 30));
    new wxButton(panel, ID_REGISTER, "Register", wxPoint(150, 100), wxSize(80, 30));

    if (sqlite3_open("bank.db", &db)) {
        wxMessageBox("Can't open database!", "Error", wxOK | wxICON_ERROR);
        Close(true);
    }

    const char* createTableSQL =
        "CREATE TABLE IF NOT EXISTS accounts ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "username TEXT UNIQUE NOT NULL, "
        "password TEXT NOT NULL, "
        "balance REAL DEFAULT 1000.0);";

    char* errMsg = nullptr;
    if (sqlite3_exec(db, createTableSQL, nullptr, nullptr, &errMsg) != SQLITE_OK) {
        wxMessageBox(errMsg, "Database Error", wxOK | wxICON_ERROR);
        sqlite3_free(errMsg);
        Close(true);
    }
}

void MyFrame::OnLogin(wxCommandEvent& event) {
    wxString username = usernameField->GetValue();
    wxString password = passwordField->GetValue();

    if (LoginAccount(username, password)) {
        wxMessageBox("Welcome, " + username + "!", "Success", wxOK | wxICON_INFORMATION);
    }
    else {
        wxMessageBox("Invalid username or password!", "Login Failed", wxOK | wxICON_ERROR);
    }
}

void MyFrame::OnRegister(wxCommandEvent& event) {
    wxString username = usernameField->GetValue();
    wxString password = passwordField->GetValue();

    if (CreateAccount(username, password)) {
        wxMessageBox("Account created successfully!", "Success", wxOK | wxICON_INFORMATION);
    }
    else {
        wxMessageBox("Username already exists!", "Error", wxOK | wxICON_ERROR);
    }
}

bool MyFrame::CreateAccount(const wxString& username, const wxString& password) {
    const char* sql = "INSERT INTO accounts (username, password) VALUES (?, ?);";
    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) return false;

    sqlite3_bind_text(stmt, 1, username.mb_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, password.mb_str(), -1, SQLITE_TRANSIENT);

    bool success = sqlite3_step(stmt) == SQLITE_DONE;
    sqlite3_finalize(stmt);
    return success;
}

bool MyFrame::LoginAccount(const wxString& username, const wxString& password) {
    const char* sql = "SELECT balance FROM accounts WHERE username = ? AND password = ?;";
    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) return false;

    sqlite3_bind_text(stmt, 1, username.mb_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, password.mb_str(), -1, SQLITE_TRANSIENT);

    bool success = sqlite3_step(stmt) == SQLITE_ROW;
    sqlite3_finalize(stmt);
    return success;
}




 