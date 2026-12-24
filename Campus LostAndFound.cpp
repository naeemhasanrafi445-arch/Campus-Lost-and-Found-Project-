#include <bits/stdc++.h>
using namespace std;

// ==========================================
// 1. REPORT CLASS
// ==========================================
class Report {
private:
    string id, type, item_name, category, color, location;
    string description;   // private, only Admin
    string mobile;        // private, only Admin
    string status;
public:
    Report(string i, string t, string item, string cat, string col,
           string loc, string desc, string mob, string s) {
        id=i; type=t; item_name=item; category=cat; color=col;
        location=loc; description=desc; mobile=mob; status=s;
    }
    string get_Id() const { return id; }
    string get_type() const { return type; }
    string get_item() const { return item_name; }
    string get_category() const { return category; }
    string get_color() const { return color; }
    string get_location() const { return location; }
    string get_description() const { return description; }
    string get_mobile() const { return mobile; }
    string get_status() const { return status; }
    void setstatus(string s) { status = s; }
};

// ==========================================
// 2. DATA LAYER - NAEEM
// ==========================================
string toLowerCase(string s) {
    for (size_t i=0;i<s.size();i++) s[i]=tolower(static_cast<unsigned char>(s[i]));
    return s;
}

class Data_layer {
private:
    vector<Report> Lost_reports, Found_reports;
public:
    void addLostReport(Report r) { Lost_reports.push_back(r); }
    void addFoundReport(Report r) { Found_reports.push_back(r); }
    vector<Report> getAllReports() const {
        vector<Report> allReports;
        allReports.insert(allReports.end(), Lost_reports.begin(), Lost_reports.end());
        allReports.insert(allReports.end(), Found_reports.begin(), Found_reports.end());
        return allReports;
    }
    vector<Report> getLostReports() const { return Lost_reports; }
    vector<Report> getFoundReports() const { return Found_reports; }

    vector<Report> searchReports(string keyword) {
        vector<Report> result; keyword=toLowerCase(keyword);
        if (keyword.empty()) return result;
        for (const Report &r : getAllReports()) {
            if (toLowerCase(r.get_item()).find(keyword)!=string::npos ||
                toLowerCase(r.get_type()).find(keyword)!=string::npos ||
                toLowerCase(r.get_category()).find(keyword)!=string::npos ||
                toLowerCase(r.get_color()).find(keyword)!=string::npos ||
                toLowerCase(r.get_location()).find(keyword)!=string::npos)
                result.push_back(r);
        }
        return result;
    }
    bool update_status(string id, string new_status) {
        for (Report &r : Lost_reports) if (r.get_Id()==id) { r.setstatus(new_status); return true; }
        for (Report &r : Found_reports) if (r.get_Id()==id) { r.setstatus(new_status); return true; }
        return false;
    }
    Report* searchReportById(string id) {
        for (Report &r : Lost_reports) if (r.get_Id()==id) return &r;
        for (Report &r : Found_reports) if (r.get_Id()==id) return &r;
        return nullptr;
    }
    bool deleteReport(string id) {
        for (auto it=Lost_reports.begin(); it!=Lost_reports.end(); ++it)
            if (it->get_Id()==id) { Lost_reports.erase(it); return true; }
        for (auto it=Found_reports.begin(); it!=Found_reports.end(); ++it)
            if (it->get_Id()==id) { Found_reports.erase(it); return true; }
        return false;
    }
    void sortReportsById() {
        sort(Lost_reports.begin(), Lost_reports.end(),
             [](const Report &a, const Report &b){ return a.get_Id()<b.get_Id(); });
        sort(Found_reports.begin(), Found_reports.end(),
             [](const Report &a, const Report &b){ return a.get_Id()<b.get_Id(); });
    }
    vector<pair<Report,Report>> findMatches() {
        vector<pair<Report,Report>> matches;
        for (const Report &l : Lost_reports)
            for (const Report &f : Found_reports)
                if (toLowerCase(l.get_item())==toLowerCase(f.get_item()))
                    matches.push_back({l,f});
        return matches;
    }
    set<string> getUniqueLocations() {
        set<string> locations;
        for (const Report &r : getAllReports()) locations.insert(r.get_location());
        return locations;
    }
    void getStatistics() {
        int pending=0, resolved=0;
        for (const Report &r : getAllReports()) {
            if (r.get_status()=="Pending") pending++;
            else if (r.get_status()=="Resolved") resolved++;
        }
        cout << "\n--- Report Statistics ---\n";
        cout << "Total Reports: " << Lost_reports.size()+Found_reports.size() << endl;
        cout << "Lost Reports: " << Lost_reports.size() << endl;
        cout << "Found Reports: " << Found_reports.size() << endl;
        cout << "Pending Reports: " << pending << endl;
        cout << "Resolved Reports: " << resolved << endl;
        cout << "Matched Reports: " << findMatches().size() << endl;
        cout << "\nUnique Locations:\n";
        set<string> locations=getUniqueLocations();
        if (locations.empty()) cout << "No locations yet.\n";
        else for (const string &loc : locations) cout << "- " << loc << endl;
    }
    bool saveToFile(string filename) {
        ofstream file(filename);
        if (!file.is_open()) return false;
        for (const Report &r : Lost_reports)
            file << "L|" << r.get_Id() << "|" << r.get_type() << "|" << r.get_item() << "|"
                 << r.get_category() << "|" << r.get_color() << "|" << r.get_location() << "|"
                 << r.get_description() << "|" << r.get_mobile() << "|" << r.get_status() << endl;
        for (const Report &r : Found_reports)
            file << "F|" << r.get_Id() << "|" << r.get_type() << "|" << r.get_item() << "|"
                 << r.get_category() << "|" << r.get_color() << "|" << r.get_location() << "|"
                 << r.get_description() << "|" << r.get_mobile() << "|" << r.get_status() << endl;
        file.close(); return true;
    }
    bool loadFromFile(string filename) {
        ifstream file(filename);
        if (!file.is_open()) return false;
        Lost_reports.clear(); Found_reports.clear();
        string line;
        while (getline(file,line)) {
            stringstream ss(line);
            string category_mark,id,type,item,category,color,location,description,mobile,status;
            getline(ss,category_mark,'|'); getline(ss,id,'|'); getline(ss,type,'|');
            getline(ss,item,'|'); getline(ss,category,'|'); getline(ss,color,'|');
            getline(ss,location,'|'); getline(ss,description,'|');
            getline(ss,mobile,'|'); getline(ss,status);
            if (id.empty()) continue;
            Report r(id,type,item,category,color,location,description,mobile,status);
            if (category_mark=="L") Lost_reports.push_back(r);
            else if (category_mark=="F") Found_reports.push_back(r);
        }
        file.close(); return true;
    }
};

// ==========================================
// 3. SHARED UI HELPER
// ==========================================
namespace UiHelper {
    inline void clearInput() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    inline string normalizeId(string id) {
        for (char &ch : id) ch=toupper(static_cast<unsigned char>(ch));
        return id;
    }
    inline void displayReport(const Report &r, bool showPrivate=false) {
        cout << "\n--------------------------------\n";
        cout << "Report ID: " << r.get_Id();
        cout << "\nType: " << r.get_type();
        cout << "\nItem Name: " << r.get_item();
        cout << "\nCategory: " << r.get_category();
        cout << "\nColor: " << r.get_color();
        cout << "\nLocation: " << r.get_location();
        if (showPrivate) {
            cout << "\nDescription: " << r.get_description();
            cout << "\nMobile: " << r.get_mobile();
        }
        cout << "\nStatus: " << r.get_status();
        cout << "\n--------------------------------\n";
    }
    inline void printReportList(const vector<Report> &reports, const string &title, bool showPrivate=false) {
        cout << "\n===== " << title << " =====\n";
        if (reports.empty()) { cout << "No reports found.\n"; return; }
        for (const Report &r : reports) displayReport(r, showPrivate);
    }
}

// ==========================================
// 4. USER PANEL - SAYED
// ==========================================
class UserPanel {
private:
    Data_layer &data;
    string generateID(string type) {
        string prefix; vector<Report> reports;
        if (type=="Lost") { prefix="L"; reports=data.getLostReports(); }
        else { prefix="F"; reports=data.getFoundReports(); }
        int maxID=0;
        for (const Report &r : reports) {
            string id=r.get_Id();
            if (id.length()>1 && id[0]==prefix[0]) {
                try { int num=stoi(id.substr(1)); if (num>maxID) maxID=num; } catch (...) {}
            }
        }
        stringstream ss; ss << prefix << setw(3) << setfill('0') << maxID+1;
        return ss.str();
    }
    string inputCategory() {
        vector<string> categories={"Wallet","Phone","Bag","Umbrella","Keys","Book","ID Card","Other"};
        while (true) {
            cout << "\nSelect Category:\n";
            for (size_t i=0;i<categories.size();i++) cout << i+1 << ". " << categories[i] << "\n";
            cout << "Enter choice: ";
            int choice;
            if (!(cin>>choice)) { UiHelper::clearInput(); cout << "Invalid input!\n"; continue; }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (choice>=1 && choice<=(int)categories.size()) return categories[choice-1];
            cout << "Invalid choice! Try again.\n";
        }
    }
    bool isValidMobile(string mobile) {
        if (mobile.size()!=11) return false;
        for (char ch : mobile) if (!isdigit(static_cast<unsigned char>(ch))) return false;
        return true;
    }
    string inputMobile() {
        string mobile;
        while (true) {
            cout << "Enter mobile number (11 digit, only Admin can see, 0 to cancel): ";
            getline(cin,mobile);
            if (mobile=="0") return "";
            if (isValidMobile(mobile)) return mobile;
            cout << "Invalid mobile number! Please enter 11 digits.\n";
        }
    }
    void takeReportInput(string type) {
        string item,color,location,description;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\nEnter item name (0 to go back): ";
        getline(cin,item);
        if (item=="0") { cout << "Cancelled.\n"; return; }
        string category=inputCategory();
        cout << "Enter color: "; getline(cin,color);
        if (type=="Lost") cout << "Enter lost location: ";
        else cout << "Enter found location: ";
        getline(cin,location);
        cout << "Enter description (only Admin can see): "; getline(cin,description);
        if (item.empty() || location.empty()) { cout << "Item name and location cannot be empty!\n"; return; }
        string mobile=inputMobile();
        if (mobile.empty()) { cout << "Report cancelled.\n"; return; }
        string id=generateID(type);
        Report r(id,type,item,category,color,location,description,mobile,"Pending");
        if (type=="Lost") data.addLostReport(r); else data.addFoundReport(r);
        if (data.saveToFile("reports.txt")) {
            cout << "\n" << type << " report submitted successfully!";
            cout << "\nReport ID: " << id << "\n";
        } else cout << "\nFile saving failed!\n";
    }
public:
    UserPanel(Data_layer &d) : data(d) {}
    void reportLostItem() { takeReportInput("Lost"); }
    void reportFoundItem() { takeReportInput("Found"); }
    void searchItem() {
        string keyword;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\nEnter item name, category, color or location (0 to go back): ";
        getline(cin,keyword);
        if (keyword=="0") return;
        vector<Report> results=data.searchReports(keyword);
        if (results.empty()) { cout << "\nNo matching report found!\n"; return; }
        cout << "\nSearch Results:\n";
        for (const Report &r : results) UiHelper::displayReport(r);
    }
    void viewAllReports() { data.sortReportsById(); UiHelper::printReportList(data.getAllReports(),"ALL REPORTS"); }
    void viewLostReports() { data.sortReportsById(); UiHelper::printReportList(data.getLostReports(),"LOST REPORTS"); }
    void viewFoundReports() { data.sortReportsById(); UiHelper::printReportList(data.getFoundReports(),"FOUND REPORTS"); }
    void searchByID() {
        string id;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\nEnter Report ID (0 to go back): "; getline(cin,id);
        if (id=="0") return;
        id=UiHelper::normalizeId(id);
        Report *r=data.searchReportById(id);
        if (r==nullptr) cout << "\nReport not found!\n";
        else UiHelper::displayReport(*r);
    }
    void userMenu() {
        int choice=0;
        while (true) {
            cout << "\n===== USER PANEL =====\n";
            cout << "1. Report Lost Item\n2. Report Found Item\n3. Search Item\n";
            cout << "4. View All Reports\n5. View Lost Reports\n6. View Found Reports\n";
            cout << "7. Search Report by ID\n8. Back to Main Menu\n";
            cout << "Enter your choice: ";
            if (!(cin>>choice)) { UiHelper::clearInput(); cout << "Invalid input!\n"; continue; }
            switch (choice) {
                case 1: reportLostItem(); break;
                case 2: reportFoundItem(); break;
                case 3: searchItem(); break;
                case 4: viewAllReports(); break;
                case 5: viewLostReports(); break;
                case 6: viewFoundReports(); break;
                case 7: searchByID(); break;
                case 8: return;
                default: cout << "Invalid choice!\n";
            }
        }
    }
};

// ==========================================
// 5. ADMIN PANEL - TAMIM
// ==========================================
class AdminPanel {
private:
    Data_layer &data;
public:
    AdminPanel(Data_layer &d) : data(d) {}
    bool adminLogin() {
        string username,password; int attempts=3;
        while (attempts>0) {
            cout << "\n===== ADMIN LOGIN =====\n";
            cout << "Enter Username (0 to go back): "; cin >> username;
            if (username=="0") { cout << "Cancelled.\n"; return false; }
            cout << "Enter Password: "; cin >> password;
            if (username=="admin" && password=="1234") { cout << "\nLogin Successful!\n"; return true; }
            attempts--;
            cout << "\nWrong Username or Password!";
            cout << "\nRemaining attempts: " << attempts << "\n";
        }
        cout << "\nAccess denied!\n"; return false;
    }
    void viewReports() { data.sortReportsById(); UiHelper::printReportList(data.getAllReports(),"ALL REPORTS",true); }
    void filterByType() {
        int choice=0;
        cout << "\n===== FILTER REPORTS =====\n1. Lost Reports\n2. Found Reports\n0. Back\nEnter Choice: ";
        if (!(cin>>choice)) { UiHelper::clearInput(); cout << "Invalid input!\n"; return; }
        if (choice==0) return;
        data.sortReportsById();
        if (choice==1) UiHelper::printReportList(data.getLostReports(),"LOST REPORTS",true);
        else if (choice==2) UiHelper::printReportList(data.getFoundReports(),"FOUND REPORTS",true);
        else cout << "Invalid choice!\n";
    }
    void searchReport() {
        string id;
        cout << "\nEnter Report ID (0 to go back): "; cin >> id;
        if (id=="0") return;
        id=UiHelper::normalizeId(id);
        Report *found=data.searchReportById(id);
        if (found!=nullptr) { cout << "\nReport Found!\n"; UiHelper::displayReport(*found,true); }
        else cout << "\nReport Not Found!\n";
    }
    void update_status() {
        string id;
        cout << "\nEnter Report ID to update (0 to go back): "; cin >> id;
        if (id=="0") return;
        id=UiHelper::normalizeId(id);
        Report *target=data.searchReportById(id);
        if (target==nullptr) { cout << "Report Not Found!\n"; return; }
        int choice=0;
        cout << "\nCurrent Status: " << target->get_status() << "\n";
        cout << "1. Pending\n2. Resolved\n0. Back\nChoose new status: ";
        if (!(cin>>choice)) { UiHelper::clearInput(); cout << "Invalid input!\n"; return; }
        if (choice==0) { cout << "Cancelled.\n"; return; }
        string newStatus;
        if (choice==1) newStatus="Pending";
        else if (choice==2) newStatus="Resolved";
        else { cout << "Invalid choice!\n"; return; }
        if (data.update_status(id,newStatus) && data.saveToFile("reports.txt"))
            cout << "Status updated to " << newStatus << "!\n";
        else cout << "Failed to update status!\n";
    }
    void deleteReport() {
        string id;
        cout << "\nEnter Report ID to delete (0 to go back): "; cin >> id;
        if (id=="0") return;
        id=UiHelper::normalizeId(id);
        Report *target=data.searchReportById(id);
        if (target==nullptr) { cout << "Report Not Found!\n"; return; }
        cout << "\nYou are about to delete this report:";
        UiHelper::displayReport(*target,true);
        int confirm=0;
        cout << "Are you sure? (1 = Yes, 0 = No): ";
        if (!(cin>>confirm)) { UiHelper::clearInput(); cout << "Invalid input! Delete cancelled.\n"; return; }
        if (confirm!=1) { cout << "Delete cancelled.\n"; return; }
        if (data.deleteReport(id)) {
            if (data.saveToFile("reports.txt")) cout << "Report deleted successfully!\n";
            else cout << "Report deleted, but file saving failed!\n";
        } else cout << "Report Not Found!\n";
    }
    void showSummary() {
        cout << "\n===== DASHBOARD SUMMARY =====\n";
        data.getStatistics();
    }
    void showMatches() {
        auto matches=data.findMatches();
        cout << "\n===== MATCHED REPORTS =====\n";
        if (matches.empty()) { cout << "No matches found.\n"; return; }
        for (auto &p : matches) {
            cout << "\n--- MATCH ---\nLOST REPORT:";
            UiHelper::displayReport(p.first,true);
            cout << "FOUND REPORT:";
            UiHelper::displayReport(p.second,true);
        }
    }
    void adminMenu() {
        int choice=0;
        do {
            cout << "\n===== ADMIN PANEL =====\n";
            cout << "1. Dashboard Summary\n2. View All Reports\n";
            cout << "3. Filter Reports (Lost / Found)\n4. Search Report by ID\n";
            cout << "5. Update Report Status\n6. Delete Report\n";
            cout << "7. Show Matches\n8. Logout / Back\n";
            cout << "Enter Choice: ";
            if (!(cin>>choice)) { UiHelper::clearInput(); choice=0; cout << "Invalid input!\n"; continue; }
            switch (choice) {
                case 1: showSummary(); break;
                case 2: viewReports(); break;
                case 3: filterByType(); break;
                case 4: searchReport(); break;
                case 5: update_status(); break;
                case 6: deleteReport(); break;
                case 7: showMatches(); break;
                case 8: cout << "Admin Panel Closed!\n"; break;
                default: cout << "Invalid Choice!\n";
            }
        } while (choice!=8);
    }
};

// ==========================================
// 6. MAIN FUNCTION
// ==========================================
int main() {
    Data_layer data;
    data.loadFromFile("reports.txt");
    UserPanel userPanel(data);
    AdminPanel adminPanel(data);
    int choice=0;
    do {
        cout << "\n===== CAMPUS LOST & FOUND SYSTEM =====\n";
        cout << "1. User Panel\n2. Admin Panel\n3. Exit\n";
        cout << "Enter Choice: ";
        if (!(cin>>choice)) { UiHelper::clearInput(); choice=0; cout << "Invalid input!\n"; continue; }
        switch (choice) {
            case 1: userPanel.userMenu(); break;
            case 2: if (adminPanel.adminLogin()) adminPanel.adminMenu(); break;
            case 3: cout << "\nSystem exited. Goodbye!\n"; break;
            default: cout << "Invalid Choice!\n";
        }
    } while (choice!=3);
    return 0;
}
