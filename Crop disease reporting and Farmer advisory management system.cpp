#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <list>
#include <set>
#include <map>
#include <queue>
#include <stack>
#include <algorithm>
#include <stdexcept>
#include <limits>
#include <cctype>
#include <memory>
#include <type_traits>
#include <ctime>
using namespace std;

const int MAX_FARMS_PER_FARMER = 10;
const double VISIT_CHARGE = 100.0;

bool validDate(const string& date);
string lowerText(string value);

string inputLine(const string& prompt, bool allowEmpty = false) {
    string s;
    while (true) {
        cout << prompt;
        if (!getline(cin, s)) throw runtime_error("Input ended.");
        if (!allowEmpty && s.find_first_not_of(" \t\r\n") == string::npos) {
            cout << "This field is required.\n";
            continue;
        }
        return s;
    }
}
int inputInt(const string& prompt) {
    string s;
    while (true) {
        cout << prompt;
        if (!getline(cin, s)) throw runtime_error("Input ended.");
        stringstream ss(s);
        int n;
        char extra;
        if (ss >> n && !(ss >> extra)) return n;
        cout << "Enter a valid integer.\n";
    }
}
double inputDouble(const string& prompt, double low = 0.0, double high = 1e12) {
    string s;
    while (true) {
        cout << prompt;
        if (!getline(cin, s)) throw runtime_error("Input ended.");
        stringstream ss(s);
        double n;
        char extra;
        if (ss >> n && !(ss >> extra) && n >= low && n <= high) return n;
        cout << "Enter a value from " << low << " to " << high << ".\n";
    }
}
string lowerText(string s) {
    transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return (char)tolower(c); });
    return s;
}
bool validDate(const string& d) {
    if (d.size() != 10 || d[4] != '-' || d[7] != '-') return false;
    for (int i = 0; i < 10; i++)
        if (i != 4 && i != 7 && !isdigit((unsigned char)d[i])) return false;
    int y = stoi(d.substr(0, 4)), m = stoi(d.substr(5, 2)), day = stoi(d.substr(8, 2));
    if (y < 1900 || m < 1 || m > 12) return false;
    const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxDay = days[m - 1];
    bool leap = (y % 400 == 0 || (y % 4 == 0 && y % 100 != 0));
    if (m == 2 && leap) maxDay = 29;
    return day >= 1 && day <= maxDay;
}
string inputDate(const string& p) {
    while (true) {
        string d = inputLine(p);
        if (validDate(d)) return d;
        cout << "Invalid date. Use a real date in YYYY-MM-DD format.\n";
    }
}

bool validPhone(const string& p) {
    int digits = 0;
    for (char c : p) {
        if (isdigit((unsigned char)c)) digits++;
        else if (c != '+' && c != '-' && c != ' ') return false;
    }
    return digits >= 7 && digits <= 15;
}
string inputPhone(const string& p) {
    while (true) {
        string v = inputLine(p);
        if (validPhone(v)) return v;
        cout << "Invalid phone. Use 7-15 digits (spaces, + and - allowed).\n";
    }
}
string todayString() {
    time_t now = time(nullptr);
    tm* t = localtime(&now);
    ostringstream s;
    s << put_time(t, "%Y-%m-%d");
    return s.str();
}

struct FarmInfo { int farmId; string crop; double acres; };

class Person {
protected:
    int id;
    string name, phone;
public:
    Person() : id(0), name(""), phone("") {}
    Person(int i, const string& n, const string& p) : id(i), name(n), phone(p) {
        if (i <= 0) throw invalid_argument("ID must be positive.");
    }
    Person(const Person& p) : id(p.id), name(p.name), phone(p.phone) {}
    virtual void display() const = 0;
    virtual string role() const = 0;
    virtual ~Person() {}
    int getId() const { return id; }
    string getName() const { return name; }
    string getPhone() const { return phone; }
    void setCommon(const string& n, const string& p) { this->name = n; this->phone = p; }
};

class Farmer : public Person {
    string address;
public:
    Farmer() : Person(), address("") {}
    Farmer(int i, string n, string p, string a) : Person(i, n, p), address(a) {}
    Farmer(const Farmer& f) : Person(f), address(f.address) {}
    void display() const override {
        cout << "Farmer ID: " << id << "\nName: " << name << "\nPhone: " << phone << "\nAddress: " << address << "\n";
    }
    string role() const override { return "Farmer"; }
    string getAddress() const { return address; }
    void update(string n, string p, string a) { setCommon(n, p); address = a; }
    friend ostream& operator<<(ostream& o, const Farmer& f) {
        return o << "Farmer #" << f.id << " - " << f.name;
    }
};

class Officer : public Person {
    string location;
public:
    Officer() : Person(), location("") {}
    Officer(int i, string n, string p, string l) : Person(i, n, p), location(l) {}
    void display() const override {
        cout << "Officer ID: " << id << "\nName: " << name << "\nPhone: " << phone << "\nLocation: " << location << "\n";
    }
    string role() const override { return "Officer"; }
    string getLocation() const { return location; }
    void update(string n, string p, string l) { setCommon(n, p); location = l; }
};

class Farm {
public:
    int id, farmerId;
    string crop, location;
    double acres;
    Farm() : id(0), farmerId(0), acres(0) {}
    Farm(int i, int f, string c, string l, double a) : id(i), farmerId(f), crop(c), location(l), acres(a) {}
};

class Disease {
public:
    int id;
    string name, crop, symptoms, severity;
    Disease() : id(0) {}
    Disease(int i, string n, string c, string s, string v) : id(i), name(n), crop(c), symptoms(s), severity(v) {}
};

class ObservationReport {
public:
    int id, farmerId, farmId, diseaseId;
    string date, stage, symptoms, notes;
    double affectedArea;
    ObservationReport() : id(0), farmerId(0), farmId(0), diseaseId(0), affectedArea(0) {}
    bool operator<(const ObservationReport& x) const {
        return date < x.date || (date == x.date && id < x.id);
    }
};

class Advisory {
public:
    int id, diseaseId;
    string guidance, recommendation;
    Advisory() : id(0), diseaseId(0) {}
};

class Visit {
public:
    int id, reportId, officerId;
    string date, status, outcome;
    double charge, paid;
    Visit() : id(0), reportId(0), officerId(0), status("Pending"), charge(VISIT_CHARGE), paid(0) {}
    double balance() const { return charge - paid; }
    Visit operator+(double amount) const {
        Visit v = *this;
        v.paid += amount;
        return v;
    }
};

template<class T>
class RecordCounter {
public:
    size_t count(const vector<T>& records) const { return records.size(); }
};

template<class T> bool duplicateId(const vector<T>& v, int id) {
    return any_of(v.begin(), v.end(), [&](const T& x) { return x.id == id; });
}
template<> bool duplicateId<Farmer>(const vector<Farmer>& v, int id) {
    return any_of(v.begin(), v.end(), [&](const Farmer& x) { return x.getId() == id; });
}
template<> bool duplicateId<Officer>(const vector<Officer>& v, int id) {
    return any_of(v.begin(), v.end(), [&](const Officer& x) { return x.getId() == id; });
}
template<class T> int recursiveSize(const vector<T>& v, size_t n = 0) {
    return n >= v.size() ? 0 : 1 + recursiveSize(v, n + 1);
}
template<class T> void writePod(ofstream& o, const T& x) {
    o.write(reinterpret_cast<const char*>(&x), sizeof(T));
    if (!o) throw runtime_error("Binary write failed.");
}
template<class T> void readPod(ifstream& i, T& x) {
    i.read(reinterpret_cast<char*>(&x), sizeof(T));
    if (!i) throw runtime_error("Binary read failed.");
}
void writeStr(ofstream& o, const string& s) {
    size_t n = s.size();
    writePod(o, n);
    o.write(s.data(), (streamsize)n);
    if (!o) throw runtime_error("Binary string write failed.");
}
void readStr(ifstream& i, string& s) {
    size_t n;
    readPod(i, n);
    if (n > 1000000) throw runtime_error("Invalid string length in binary file.");
    s.resize(n);
    if (n) i.read(&s[0], (streamsize)n);
    if (!i) throw runtime_error("Binary string read failed.");
}
void showPerson(const Farmer& p) { p.display(); }
void showPerson(const Officer& p) { p.display(); }

class System {
    vector<Farmer> farmers;
    vector<Farm> farms;
    vector<Disease> diseases;
    vector<ObservationReport> reports;
    vector<Advisory> advisories;
    vector<Officer> officers;
    vector<Visit> visits;
    list<int> reportOrder;
    set<int> usedReportIds;
    map<string, int> cropTotals;
    queue<int> pendingQueue;
    stack<string> history;
    static int actions;
    mutable bool dirty = false;

    int indexFarmer(int id) const {
        for (size_t i = 0; i < farmers.size(); ++i)
            if (farmers[i].getId() == id) return (int)i;
        return -1;
    }
    int indexOfficer(int id) const {
        for (size_t i = 0; i < officers.size(); ++i)
            if (officers[i].getId() == id) return (int)i;
        return -1;
    }
    template<class T> int indexId(const vector<T>& v, int id) const {
        for (size_t i = 0; i < v.size(); ++i)
            if (v[i].id == id) return (int)i;
        return -1;
    }
    void log(const string& s) { history.push(s); ++actions; dirty = true; }
    bool validSeverity(const string& s) const { return s == "Low" || s == "Medium" || s == "High"; }
    void require(bool ok, const string& msg) const { if (!ok) throw invalid_argument(msg); }

    template<class T> int getIdOf(const T& x) const {
        if constexpr (is_same<T, Farmer>::value || is_same<T, Officer>::value) return x.getId();
        else return x.id;
    }
    template<class T> bool addRecord(vector<T>& v, const T& x) {
        int value = getIdOf(x);
        if (value <= 0) throw invalid_argument("ID must be positive.");
        if (duplicateId(v, value)) throw invalid_argument("Duplicate ID rejected.");
        v.push_back(x);
        return true;
    }
    template<class T> int nextId(const vector<T>& v) const {
        int largest = 0;
        for (const auto& item : v) largest = max(largest, getIdOf(item));
        return largest + 1;
    }
    // User may type an ID or enter 0 to auto-generate. Duplicates/negatives are rejected immediately.
    template<class T> int chooseId(const vector<T>& v, const string& label) const {
        int suggested = nextId(v);
        int id = inputInt(label + " ID (0 = auto-generate, next free is " + to_string(suggested) + "): ");
        if (id == 0) id = suggested;
        if (id < 0) throw invalid_argument("ID must be positive.");
        if (duplicateId(v, id)) throw invalid_argument("Duplicate ID rejected.");
        return id;
    }
    int farmCount(int fid) const {
        return (int)count_if(farms.begin(), farms.end(), [&](const Farm& f) { return f.farmerId == fid; });
    }
    // Recursive cumulative total of affected acres on one farm.
    double affectedFrom(size_t i, int farmId, int excludeId) const {
        if (i >= reports.size()) return 0;
        double here = (reports[i].farmId == farmId && reports[i].id != excludeId) ? reports[i].affectedArea : 0;
        return here + affectedFrom(i + 1, farmId, excludeId);
    }
    double affectedOnFarm(int farmId, int excludeReportId = 0) const {
        return affectedFrom(0, farmId, excludeReportId);
    }
    void printVisit(const Visit& v) const {
        cout << "Visit ID: " << v.id << " | Report: " << v.reportId << " | Officer: " << v.officerId << " | " << v.date
             << " | " << v.status << " | Charge: " << v.charge << " | Paid: " << v.paid << " | Balance: " << v.balance()
             << "\nOutcome: " << v.outcome << "\n";
    }
    void confirmDiscard() const {
        if (!dirty) return;
        string a = lowerText(inputLine("Unsaved changes will be lost. Continue? (y/n): "));
        if (a != "y" && a != "yes") throw runtime_error("Load cancelled; current data kept.");
    }
    // Advisory catalogue lookup for a disease (links advisories to reports).
    void printAdvisoriesFor(int diseaseId) const {
        bool any = false;
        for (const auto& a : advisories)
            if (a.diseaseId == diseaseId) {
                if (!any) cout << "Applicable advisories:\n";
                cout << "  Advisory " << a.id << ": " << a.guidance << " | Referral: " << a.recommendation << "\n";
                any = true;
            }
        if (!any) cout << "No advisory recorded yet for this disease.\n";
    }
    // Keyword-based symptom classification against the disease catalogue.
    // Uses an explicit dynamically allocated score array (new[] / delete[]).
    int classifySymptoms(const string& text, const string& crop, bool confirm) const {
        require(!diseases.empty(), "No diseases in the catalogue to classify against.");
        string t = lowerText(text);
        size_t n = diseases.size();
        int* scores = new int[n]();
        int best = -1;
        for (size_t i = 0; i < n; ++i) {
            if (!crop.empty() && lowerText(diseases[i].crop) != lowerText(crop)) { scores[i] = -1; continue; }
            istringstream words(lowerText(diseases[i].symptoms));
            set<string> seen;
            string w;
            int sc = 0;
            while (words >> w) {
                w.erase(remove_if(w.begin(), w.end(), [](unsigned char c) { return !isalnum(c); }), w.end());
                if (w.size() >= 3 && seen.insert(w).second && t.find(w) != string::npos) ++sc;
            }
            scores[i] = sc;
            if (sc > 0 && (best < 0 || sc > scores[best])) best = (int)i;
        }
        cout << "Symptom classification (matching catalogue keywords):\n";
        for (size_t i = 0; i < n; ++i)
            if (scores[i] > 0) cout << "  Disease " << diseases[i].id << " " << diseases[i].name << " - " << scores[i] << " matching keyword(s)\n";
        int result = best >= 0 ? diseases[best].id : 0;
        string name = best >= 0 ? diseases[best].name : "";
        delete[] scores;
        require(result != 0, "No catalogue disease matches those symptoms. Add the disease or enter an ID manually.");
        if (confirm) {
            string a = lowerText(inputLine("Accept suggested disease " + name + " (ID " + to_string(result) + ")? (y/n): "));
            require(a == "y" || a == "yes", "Suggestion declined; enter the disease ID manually.");
        }
        return result;
    }
    void rebuildDerived() {
        rebuildStats();
        pendingQueue = queue<int>();
        for (const auto& v : visits)
            if (v.status == "Pending") pendingQueue.push(v.id);
    }
    void rebuildStats() {
        reportOrder.clear();
        usedReportIds.clear();
        cropTotals.clear();
        for (const auto& r : reports) {
            reportOrder.push_back(r.id);
            usedReportIds.insert(r.id);
            int f = indexId(farms, r.farmId);
            if (f >= 0) cropTotals[farms[f].crop]++;
        }
    }

public:
    System() = default;
    System(const System&) = delete;
    System& operator=(const System&) = delete;
    ~System() = default;

    inline int totalFarmers() const { return (int)farmers.size(); }

    // ---------- Farmer ----------
    void addFarmer() {
        int id = chooseId(farmers, "Farmer");
        string n = inputLine("Name: "), p = inputPhone("Phone: "), a = inputLine("Address: ");
        addRecord(farmers, Farmer(id, n, p, a));
        log("Farmer added");
        cout << farmers.back() << " saved.\n";
    }
    void listFarmers() const {
        if (farmers.empty()) { cout << "No farmers found.\n"; return; }
        for (const auto& f : farmers) { showPerson(f); cout << "----------------\n"; }
    }
    void searchFarmer() const {
        int id = inputInt("Farmer ID: "), i = indexFarmer(id);
        if (i < 0) cout << "Farmer not found.\n";
        else farmers[i].display();
    }
    void updateFarmer() {
        int id = inputInt("Farmer ID to update: "), i = indexFarmer(id);
        if (i < 0) throw out_of_range("Farmer not found.");
        string n = inputLine("New name: "), p = inputPhone("New phone: "), a = inputLine("New address: ");
        farmers[i].update(n, p, a);
        log("Farmer updated");
        cout << "Farmer updated.\n";
    }

    // ---------- Farm ----------
    void addFarm() {
        int fid = inputInt("Farmer ID: ");
        require(indexFarmer(fid) >= 0, "Unknown farmer reference.");
        require(farmCount(fid) < MAX_FARMS_PER_FARMER, "Farmer farm capacity reached.");
        int id = chooseId(farms, "Farm");
        string c = inputLine("Crop: "), l = inputLine("Location: ");
        double a = inputDouble("Area in acres: ", 0.000001, 1000000);
        addRecord(farms, Farm(id, fid, c, l, a));
        log("Farm added");
        cout << "Farm saved.\n";
    }
    void listFarms() const {
        if (farms.empty()) { cout << "No farms found.\n"; return; }
        for (const auto& f : farms) {
            FarmInfo info{f.id, f.crop, f.acres};
            cout << "Farm ID: " << info.farmId << " Farmer ID: " << f.farmerId << " Crop: " << info.crop
                 << " Location: " << f.location << " Acres: " << info.acres << "\n";
        }
    }
    void searchFarm() const {
        int id = inputInt("Farm ID: "), i = indexId(farms, id);
        if (i < 0) cout << "Farm not found.\n";
        else {
            const auto& f = farms[i];
            cout << "Farm ID: " << f.id << " Farmer ID: " << f.farmerId << " Crop: " << f.crop
                 << " Location: " << f.location << " Acres: " << f.acres << "\n";
        }
    }
    void updateFarm() {
        int id = inputInt("Farm ID to update: "), i = indexId(farms, id);
        if (i < 0) throw out_of_range("Farm not found.");
        int fid = inputInt("New farmer ID: ");
        require(indexFarmer(fid) >= 0, "Unknown farmer reference.");
        if (fid != farms[i].farmerId) require(farmCount(fid) < MAX_FARMS_PER_FARMER, "Farmer farm capacity reached.");
        for (const auto& r : reports)
            if (r.farmId == id) require(r.farmerId == fid, "Farm has reports filed by its current farmer; cannot reassign.");
        string crop = inputLine("New crop: "), location = inputLine("New location: ");
        double acres = inputDouble("New acreage: ", 0.000001, 1000000);
        for (const auto& r : reports)
            if (r.farmId == id) {
                int d = indexId(diseases, r.diseaseId);
                if (d >= 0) require(lowerText(diseases[d].crop) == lowerText(crop), "Existing reports link this farm to a disease of a different crop.");
            }
        require(affectedOnFarm(id) <= acres + 1e-9, "New acreage cannot be smaller than the total existing affected area.");
        farms[i].farmerId = fid;
        farms[i].crop = crop;
        farms[i].location = location;
        farms[i].acres = acres;
        rebuildStats();
        log("Farm updated");
        cout << "Farm updated.\n";
    }

    // ---------- Disease ----------
    void addDisease() {
        int id = chooseId(diseases, "Disease");
        string n = inputLine("Disease name: "), c = inputLine("Associated crop: "), s = inputLine("Symptoms: "),
               v = inputLine("Severity (Low/Medium/High): ");
        require(validSeverity(v), "Invalid severity.");
        addRecord(diseases, Disease(id, n, c, s, v));
        log("Disease added");
        cout << "Disease saved.\n";
    }
    void listDiseases() const {
        if (diseases.empty()) { cout << "No diseases found.\n"; return; }
        for (const auto& d : diseases)
            cout << "Disease ID: " << d.id << " Name: " << d.name << " Crop: " << d.crop << " Symptoms: " << d.symptoms
                 << " Severity: " << d.severity << "\n";
    }
    void searchDisease() const {
        int id = inputInt("Disease ID: "), i = indexId(diseases, id);
        if (i < 0) cout << "Disease not found.\n";
        else {
            const auto& d = diseases[i];
            cout << d.id << " " << d.name << " | Crop: " << d.crop << " | Symptoms: " << d.symptoms << " | Severity: " << d.severity << "\n";
        }
    }
    void updateDisease() {
        int id = inputInt("Disease ID to update: "), i = indexId(diseases, id);
        if (i < 0) throw out_of_range("Disease not found.");
        string n = inputLine("New disease name: "), c = inputLine("New crop: "), sy = inputLine("New symptoms: "),
               s = inputLine("New severity (Low/Medium/High): ");
        require(validSeverity(s), "Invalid severity.");
        for (const auto& r : reports)
            if (r.diseaseId == id) {
                int f = indexId(farms, r.farmId);
                if (f >= 0) require(lowerText(farms[f].crop) == lowerText(c), "Existing reports use this disease on a farm growing a different crop.");
            }
        diseases[i].name = n;
        diseases[i].crop = c;
        diseases[i].symptoms = sy;
        diseases[i].severity = s;
        log("Disease updated");
        cout << "Disease updated.\n";
    }

    // ---------- Reports ----------
    void addReport() {
        ObservationReport r;
        r.id = chooseId(reports, "Report");
        r.farmerId = inputInt("Farmer ID: ");
        r.farmId = inputInt("Farm ID: ");
        int fi = indexId(farms, r.farmId);
        require(indexFarmer(r.farmerId) >= 0 && fi >= 0, "Unknown farmer or farm reference.");
        require(farms[fi].farmerId == r.farmerId, "Farm does not belong to this farmer.");
        string preSymptoms;
        r.diseaseId = inputInt("Disease ID (0 = classify from symptoms): ");
        if (r.diseaseId == 0) {
            preSymptoms = inputLine("Describe observed symptoms: ");
            r.diseaseId = classifySymptoms(preSymptoms, farms[fi].crop, true);
        }
        int di = indexId(diseases, r.diseaseId);
        require(di >= 0, "Unknown disease reference.");
        require(lowerText(farms[fi].crop) == lowerText(diseases[di].crop), "Disease is associated with a different crop than this farm.");
        double remaining = farms[fi].acres - affectedOnFarm(r.farmId);
        require(remaining > 0.000001, "No unaffected area remains on this farm.");
        r.date = inputDate("Date (YYYY-MM-DD): ");
        require(r.date <= todayString(), "Observation date cannot be in the future.");
        r.stage = inputLine("Crop stage: ");
        r.affectedArea = inputDouble("Affected area in acres (max " + to_string(remaining) + "): ", 0.000001, remaining);
        r.symptoms = preSymptoms.empty() ? inputLine("Observed symptoms: ") : preSymptoms;
        r.notes = inputLine("Notes (optional, Enter to skip): ", true);
        addRecord(reports, r);
        reportOrder.push_back(r.id);
        usedReportIds.insert(r.id);
        cropTotals[farms[fi].crop]++;
        log("Report added");
        const Person* who = &farmers[indexFarmer(r.farmerId)];  // runtime polymorphism via base pointer
        cout << "Observation report saved. Reported by " << who->role() << " " << who->getName() << " (" << who->getPhone() << ").\n";
        printAdvisoriesFor(r.diseaseId);
    }
    void listReports() const {
        if (reports.empty()) { cout << "No reports found.\n"; return; }
        vector<ObservationReport> temp = reports;
        sort(temp.begin(), temp.end());
        for (const auto& r : temp)
            cout << "Report " << r.id << " | Farmer " << r.farmerId << " | Farm " << r.farmId << " | Disease " << r.diseaseId
                 << " | " << r.date << " | Stage: " << r.stage << " | Area: " << r.affectedArea << " | Symptoms: " << r.symptoms
                 << " | Notes: " << r.notes << "\n";
    }
    void searchReport() const {
        int id = inputInt("Report ID: "), i = indexId(reports, id);
        if (i < 0) cout << "Report not found.\n";
        else {
            const auto& r = reports[i];
            cout << "Report " << r.id << " | Farmer " << r.farmerId << " | Farm " << r.farmId << " | Disease " << r.diseaseId
                 << " | " << r.date << " | " << r.stage << " | affected acres " << r.affectedArea << " | " << r.symptoms
                 << " | " << r.notes << "\n";
            printAdvisoriesFor(r.diseaseId);
        }
    }
    void updateReport() {
        int id = inputInt("Report ID to update: "), i = indexId(reports, id);
        if (i < 0) throw out_of_range("Report not found.");
        int fi = indexId(farms, reports[i].farmId);
        require(fi >= 0, "Report refers to a missing farm.");
        double remaining = farms[fi].acres - affectedOnFarm(reports[i].farmId, id);
        string date = inputDate("New date (YYYY-MM-DD): ");
        require(date <= todayString(), "Observation date cannot be in the future.");
        string stage = inputLine("New crop stage: ");
        double area = inputDouble("New affected area (max " + to_string(remaining) + "): ", 0.000001, remaining);
        string sym = inputLine("New symptoms: ");
        string notes = inputLine("New notes: ", true);
        reports[i].date = date;
        reports[i].stage = stage;
        reports[i].affectedArea = area;
        reports[i].symptoms = sym;
        reports[i].notes = notes;
        log("Report updated");
        cout << "Report updated.\n";
    }

    // ---------- Advisory ----------
    void addAdvisory() {
        int id = chooseId(advisories, "Advisory");
        int did = inputInt("Disease ID: ");
        require(indexId(diseases, did) >= 0, "Unknown disease reference.");
        Advisory a;
        a.id = id;
        a.diseaseId = did;
        a.guidance = inputLine("Preventive/cultural guidance: ");
        a.recommendation = inputLine("Referral recommendation: ");
        addRecord(advisories, a);
        log("Advisory added");
        cout << "Advisory saved.\n";
    }
    void listAdvisories() const {
        if (advisories.empty()) { cout << "No advisories found.\n"; return; }
        for (const auto& a : advisories)
            cout << "Advisory " << a.id << " Disease " << a.diseaseId << " Guidance: " << a.guidance << " Referral: " << a.recommendation << "\n";
    }
    void searchAdvisory() const {
        int id = inputInt("Advisory ID: "), i = indexId(advisories, id);
        if (i < 0) cout << "Advisory not found.\n";
        else {
            const auto& a = advisories[i];
            cout << "Advisory " << a.id << " Disease " << a.diseaseId << "\n" << a.guidance << "\n" << a.recommendation << "\n";
        }
    }
    void updateAdvisory() {
        int id = inputInt("Advisory ID to update: "), i = indexId(advisories, id);
        if (i < 0) throw out_of_range("Advisory not found.");
        int did = inputInt("New disease ID: ");
        require(indexId(diseases, did) >= 0, "Unknown disease reference.");
        string g = inputLine("New guidance: "), rec = inputLine("New referral recommendation: ");
        advisories[i].diseaseId = did;
        advisories[i].guidance = g;
        advisories[i].recommendation = rec;
        log("Advisory updated");
        cout << "Advisory updated.\n";
    }

    // ---------- Officer ----------
    void addOfficer() {
        int id = chooseId(officers, "Officer");
        string n = inputLine("Name: "), p = inputPhone("Phone: "), l = inputLine("Location: ");
        addRecord(officers, Officer(id, n, p, l));
        log("Officer added");
        cout << "Officer saved.\n";
    }
    void listOfficers() const {
        if (officers.empty()) { cout << "No officers found.\n"; return; }
        for (const auto& o : officers) { showPerson(o); cout << "----------------\n"; }
    }
    void searchOfficer() const {
        int id = inputInt("Officer ID: "), k = indexOfficer(id);
        if (k < 0) cout << "Officer not found.\n";
        else officers[k].display();
    }
    void updateOfficer() {
        int id = inputInt("Officer ID to update: "), k = indexOfficer(id);
        if (k < 0) throw out_of_range("Officer not found.");
        string n = inputLine("New name: "), p = inputPhone("New phone: "), l = inputLine("New location: ");
        officers[k].update(n, p, l);
        log("Officer updated");
        cout << "Officer updated.\n";
    }

    // ---------- Visits ----------
    void addVisit() {
        Visit v;
        v.id = chooseId(visits, "Visit");
        v.reportId = inputInt("Report ID: ");
        v.officerId = inputInt("Officer ID: ");
        require(indexId(reports, v.reportId) >= 0 && indexOfficer(v.officerId) >= 0, "Unknown report or officer reference.");
        v.date = inputDate("Visit date (YYYY-MM-DD): ");
        require(v.date >= reports[indexId(reports, v.reportId)].date, "Visit date cannot be before the observation date.");
        v.status = "Pending";
        v.outcome = "Not yet visited";
        addRecord(visits, v);
        pendingQueue.push(v.id);
        log("Follow-up visit added");
        const Person* off = &officers[indexOfficer(v.officerId)];  // runtime polymorphism via base pointer
        cout << "Visit created. Assigned " << off->role() << ": " << off->getName() << " (" << off->getPhone()
             << "). Charge: Rs." << v.charge << "\n";
    }
    void listVisits() const {
        if (visits.empty()) { cout << "No visits found.\n"; return; }
        for (const auto& v : visits) printVisit(v);
    }
    void searchVisit() const {
        int id = inputInt("Visit ID: "), i = indexId(visits, id);
        if (i < 0) cout << "Visit not found.\n";
        else printVisit(visits[i]);
    }
    void updateVisit() {
        int id = inputInt("Visit ID to update: "), i = indexId(visits, id);
        if (i < 0) throw out_of_range("Visit not found.");
        Visit& v = visits[i];
        require(v.status != "Cancelled", "Cancelled visits cannot be reopened.");
        string s = inputLine("New status (Pending/Completed): ");
        require(s == "Pending" || s == "Completed", "Invalid status.");
        require(!(v.status == "Completed" && s == "Pending"), "Completed visit cannot return to Pending.");
        string outcome = inputLine("Outcome: ");
        v.status = s;
        v.outcome = outcome;
        log("Visit updated");
        cout << "Visit updated.\n";
    }
    void cancelVisit() {
        int id = inputInt("Visit ID to cancel: "), i = indexId(visits, id);
        if (i < 0) throw out_of_range("Visit not found.");
        Visit& v = visits[i];
        require(v.status == "Pending", "Only pending visits can be cancelled.");
        double refund = v.paid;
        v.paid = 0;
        v.status = "Cancelled";
        v.outcome = "Cancelled";
        log("Visit cancelled; payment reversed");
        cout << "Visit cancelled. Refund/reversal amount: Rs." << refund << ". Outstanding balance restored to Rs." << v.balance() << ".\n";
    }
    void processQueue() {
        if (pendingQueue.empty()) { cout << "No pending visits.\n"; return; }
        int processed = 0;
        while (!pendingQueue.empty()) {
            int id = pendingQueue.front();
            pendingQueue.pop();
            int i = indexId(visits, id);
            if (i >= 0 && visits[i].status == "Pending") {
                visits[i].status = "Completed";
                visits[i].outcome = "Processed in FIFO queue";
                cout << "Queued visit processed in FIFO order: " << id << "\n";
                log("Pending visit processed");
                ++processed;
            }
        }
        cout << "Total visits processed: " << processed << "\n";
    }
    void payment() {
        int id = inputInt("Visit ID: "), i = indexId(visits, id);
        if (i < 0) throw out_of_range("Visit not found.");
        Visit& v = visits[i];
        require(v.status != "Cancelled", "Cannot pay for a cancelled visit.");
        require(v.balance() > 0.000001, "No outstanding balance remains.");
        cout << "Charge: " << v.charge << " Paid: " << v.paid << " Balance: " << v.balance() << "\n";
        double amt = inputDouble("Payment amount: ", 0.01, v.balance());
        v = v + amt;
        log("Payment recorded");
        cout << "Payment saved. Paid: " << v.paid << " Balance: " << v.balance() << "\n";
    }

    // ---------- Reports / analysis ----------
    void summary() const {
        if (reports.empty()) { cout << "No reports available for summary.\n"; return; }
        map<string, int> crops, locations, severity, byDate;
        for (const auto& r : reports) {
            int f = indexId(farms, r.farmId), d = indexId(diseases, r.diseaseId);
            if (f >= 0) { crops[farms[f].crop]++; locations[farms[f].location]++; }
            if (d >= 0) severity[diseases[d].severity]++;
            byDate[r.date]++;
        }
        auto show = [](const string& t, const map<string, int>& m) {
            cout << "\n" << t << "\n";
            for (auto& p : m) cout << p.first << ": " << p.second << "\n";
        };
        show("Disease trends by crop", crops);
        show("Disease trends by location", locations);
        show("Severity summary", severity);
        show("Date-wise observation summary", byDate);
        unique_ptr<int[]> monthly(new int[12]());
        int half[2][6] = {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}};
        for (const auto& r : reports) {
            int m = stoi(r.date.substr(5, 2));
            monthly[m - 1]++;
            half[(m - 1) / 6][(m - 1) % 6]++;
        }
        cout << "\nMonthly observation trend (Jan..Dec)\n";
        const int* p = monthly.get();
        for (int k = 0; k < 12; ++k) cout << *(p + k) << ' ';
        cout << "\nHalf-year matrix (row 1: Jan-Jun, row 2: Jul-Dec)\n";
        for (auto& row : half) { for (int n : row) cout << n << ' '; cout << '\n'; }
        int pending = (int)count_if(visits.begin(), visits.end(), [](const Visit& v) { return v.status == "Pending"; });
        cout << "Pending follow-ups: " << pending << "\n";
        cout << "Advisory history records: " << advisories.size() << "\n";
    }
    void advisoryHistory() const {
        if (advisories.empty()) { cout << "No advisory history available.\n"; return; }
        for (const auto& a : advisories) {
            int d = indexId(diseases, a.diseaseId);
            cout << "Advisory " << a.id << " | Disease: " << (d >= 0 ? diseases[d].name : "Unknown") << " | " << a.guidance
                 << " | Referral: " << a.recommendation << "\n";
        }
    }
    void pendingReport() const {
        string today = todayString();
        int pending = 0, overdue = 0, lowArea = 0;
        cout << "PENDING FOLLOW-UPS (not yet due)\n";
        for (const auto& v : visits)
            if (v.status == "Pending" && !(validDate(v.date) && v.date < today)) { printVisit(v); ++pending; }
        if (!pending) cout << "No pending follow-ups that are still on schedule.\n";
        cout << "OVERDUE FOLLOW-UPS\n";
        for (const auto& v : visits)
            if (v.status == "Pending" && validDate(v.date) && v.date < today) { printVisit(v); ++overdue; }
        if (!overdue) cout << "No overdue follow-ups.\n";
        cout << "Pending (not due): " << pending << "\nOverdue: " << overdue << "\n";
        cout << "LOW REMAINING AFFECTED-AREA EXCEPTIONS\n";
        for (const auto& f : farms) {
            double affected = affectedOnFarm(f.id);
            if (affected <= 0) continue;
            double remaining = f.acres - affected;
            if (remaining <= f.acres * 0.20 + 1e-9) {
                cout << "Farm ID: " << f.id << " Crop: " << f.crop << " Total acres: " << f.acres << " Affected acres: " << affected
                     << " Remaining unaffected acres: " << remaining << "\n";
                ++lowArea;
            }
        }
        if (!lowArea) cout << "No low remaining-area exceptions.\n";
    }
    void filterCrop() const {
        string c = inputLine("Crop name: ");
        int n = 0;
        for (const auto& r : reports) {
            int f = indexId(farms, r.farmId);
            if (f >= 0 && lowerText(farms[f].crop) == lowerText(c)) {
                cout << "Matching report: " << r.id << " on " << r.date << "\n";
                ++n;
            }
        }
        if (!n) cout << "No matching reports.\n";
    }

    static bool byDate(const ObservationReport& a, const ObservationReport& b) { return a < b; }
    static bool byArea(const ObservationReport& a, const ObservationReport& b) {
        return a.affectedArea < b.affectedArea || (a.affectedArea == b.affectedArea && a.id < b.id);
    }
    static bool byId(const ObservationReport& a, const ObservationReport& b) { return a.id < b.id; }
    static bool byFarm(const ObservationReport& a, const ObservationReport& b) {
        return a.farmId < b.farmId || (a.farmId == b.farmId && a.id < b.id);
    }
    void sortReports() const {
        if (reports.empty()) { cout << "No reports to sort.\n"; return; }
        cout << "Sort by: 1 Date  2 Affected area  3 Report ID  4 Farm ID\n";
        int c = inputInt("Field: ");
        bool (*cmp)(const ObservationReport&, const ObservationReport&) = nullptr;
        switch (c) {
            case 1: cmp = &System::byDate; break;
            case 2: cmp = &System::byArea; break;
            case 3: cmp = &System::byId; break;
            case 4: cmp = &System::byFarm; break;
            default: throw invalid_argument("Invalid sort field.");
        }
        vector<ObservationReport> v = reports;
        sort(v.begin(), v.end(), cmp);
        for (const auto& r : v)
            cout << "Report " << r.id << " | " << r.date << " | Farm " << r.farmId << " | Area " << r.affectedArea << "\n";
    }
    static bool highArea(const ObservationReport& r) { return r.affectedArea >= 1.0; }
    void highAreaReports() const {
        bool (*filter)(const ObservationReport&) = &System::highArea;
        int n = 0;
        for (const auto& r : reports)
            if (filter(r)) {
                cout << "High affected area report: " << r.id << " (" << r.affectedArea << " acres)\n";
                ++n;
            }
        if (!n) cout << "No high affected area reports.\n";
    }
    void algorithmReport() const {
        if (reports.empty()) { cout << "No reports available.\n"; return; }
        vector<int> ids;
        for (const auto& r : reports) ids.push_back(r.id);
        sort(ids.begin(), ids.end());
        int key = inputInt("Report ID to find: ");
        cout << (find(ids.begin(), ids.end(), key) != ids.end() ? "Report ID exists.\n" : "Report ID not found.\n");
        cout << "Reports with affected area >= 1 acre: "
             << count_if(reports.begin(), reports.end(), [](const ObservationReport& r) { return r.affectedArea >= 1.0; }) << "\n";
        auto it = max_element(reports.begin(), reports.end(),
                              [](const auto& a, const auto& b) { return a.affectedArea < b.affectedArea; });
        cout << "Maximum affected area: " << it->affectedArea << " acres (Report " << it->id << ")\n";
    }
    void demonstrateRecords() const {
        cout << "Total farmers (inline function): " << totalFarmers() << "\nRecursive report count: " << recursiveSize(reports) << "\n";
        int matrix[2][6] = {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}};
        int monthly[12] = {};
        for (const auto& r : reports) {
            int m = stoi(r.date.substr(5, 2));
            monthly[m - 1]++;
            matrix[(m - 1) / 6][(m - 1) % 6]++;
        }
        cout << "Monthly report counts: ";
        for (int n : monthly) cout << n << ' ';
        cout << "\nHalf-year matrix:\n";
        for (auto& row : matrix) { for (int n : row) cout << n << ' '; cout << '\n'; }
        cout << "Pointer traversal of monthly counts: ";
        const int* ptr = monthly;
        for (int i = 0; i < 12; ++i) cout << *(ptr + i) << ' ';
        cout << "\n";
        unique_ptr<int[]> dynamicCounts(new int[12]{});
        for (int i = 0; i < 12; ++i) dynamicCounts[i] = monthly[i];
        cout << "Dynamic monthly array allocated and released safely.\n";
        if (!farmers.empty()) {
            unique_ptr<Person> baseView = make_unique<Farmer>(farmers.front());
            cout << "Polymorphic base-pointer display (" << baseView->role() << "):\n";
            baseView->display();
        }
        set<string> uniqueCrops;
        for (const auto& f : farms) uniqueCrops.insert(f.crop);
        cout << "Unique crop types: " << uniqueCrops.size() << "\n";
        cout << "Reports per crop (map): ";
        for (auto& p : cropTotals) cout << p.first << "=" << p.second << " ";
        cout << "\nReport insertion order (list): ";
        for (int id : reportOrder) cout << id << ' ';
        cout << "\n";
    }
    void showCounts() const {
        RecordCounter<Farmer> farmerCounter;
        RecordCounter<Farm> farmCounter;
        RecordCounter<Disease> diseaseCounter;
        RecordCounter<ObservationReport> reportCounter;
        RecordCounter<Advisory> advisoryCounter;
        RecordCounter<Officer> officerCounter;
        RecordCounter<Visit> visitCounter;
        cout << "Farmers: " << farmerCounter.count(farmers) << " Farms: " << farmCounter.count(farms)
             << " Diseases: " << diseaseCounter.count(diseases) << " Reports: " << reportCounter.count(reports)
             << " Advisories: " << advisoryCounter.count(advisories) << " Officers: " << officerCounter.count(officers)
             << " Visits: " << visitCounter.count(visits) << " Actions: " << actions << "\n";
        stack<string> copy = history;
        cout << "Recent activity (latest first):\n";
        int shown = 0;
        while (!copy.empty() && shown < 5) { cout << "  - " << copy.top() << "\n"; copy.pop(); ++shown; }
        if (shown == 0) cout << "  (none)\n";
    }

    // ---------- File handling ----------
    void validateLoaded(const vector<Farmer>& a, const vector<Farm>& b, const vector<Disease>& c,
                        const vector<ObservationReport>& d, const vector<Advisory>& e, const vector<Officer>& f,
                        const vector<Visit>& g) const {
        auto uniq = [&](const auto& v, const string& nm) {
            set<int> seen;
            for (const auto& x : v) {
                int id = getIdOf(x);
                if (id <= 0 || !seen.insert(id).second) throw runtime_error("Corrupted data: bad or duplicate " + nm + " ID.");
            }
        };
        auto has = [&](const auto& v, int id) {
            for (const auto& x : v) if (getIdOf(x) == id) return true;
            return false;
        };
        uniq(a, "farmer"); uniq(b, "farm"); uniq(c, "disease"); uniq(d, "report");
        uniq(e, "advisory"); uniq(f, "officer"); uniq(g, "visit");
        map<int, int> perFarmer;
        for (const auto& x : b) {
            if (!has(a, x.farmerId)) throw runtime_error("Corrupted data: farm refers to unknown farmer.");
            if (x.acres <= 0) throw runtime_error("Corrupted data: invalid farm acreage.");
            if (++perFarmer[x.farmerId] > MAX_FARMS_PER_FARMER) throw runtime_error("Corrupted data: farm capacity exceeded.");
        }
        for (const auto& x : c)
            if (!validSeverity(x.severity)) throw runtime_error("Corrupted data: invalid severity.");
        map<int, double> areaPerFarm;
        for (const auto& x : d) {
            const Farm* fm = nullptr;
            for (const auto& y : b) if (y.id == x.farmId) fm = &y;
            if (!has(a, x.farmerId) || !fm || !has(c, x.diseaseId)) throw runtime_error("Corrupted data: report refers to unknown record.");
            if (fm->farmerId != x.farmerId) throw runtime_error("Corrupted data: report farm/farmer mismatch.");
            if (!validDate(x.date) || x.affectedArea <= 0) throw runtime_error("Corrupted data: invalid report date or area.");
            areaPerFarm[x.farmId] += x.affectedArea;
            if (areaPerFarm[x.farmId] > fm->acres + 1e-9) throw runtime_error("Corrupted data: affected area exceeds farm acreage.");
        }
        for (const auto& x : e)
            if (!has(c, x.diseaseId)) throw runtime_error("Corrupted data: advisory refers to unknown disease.");
        for (const auto& x : g) {
            if (!has(d, x.reportId) || !has(f, x.officerId)) throw runtime_error("Corrupted data: visit refers to unknown record.");
            if (!validDate(x.date)) throw runtime_error("Corrupted data: invalid visit date.");
            if (x.status != "Pending" && x.status != "Completed" && x.status != "Cancelled") throw runtime_error("Corrupted data: invalid visit status.");
            if (x.charge < 0 || x.paid < 0 || x.paid > x.charge + 1e-9) throw runtime_error("Corrupted data: invalid payment values.");
        }
    }
    void classifyMenu() const {
        string sym = inputLine("Describe observed symptoms: ");
        string crop = inputLine("Crop (Enter for any): ", true);
        int id = classifySymptoms(sym, crop, false);
        int i = indexId(diseases, id);
        cout << "Best match: Disease " << id << " - " << diseases[i].name << " (" << diseases[i].severity << " severity)\n";
        printAdvisoriesFor(id);
        cout << "Note: this is an educational suggestion, not a professional diagnosis.\n";
    }
    void saveText() const {
        ofstream o("crop_data.txt");
        if (!o) throw runtime_error("Cannot open crop_data.txt for writing.");
        o << setprecision(17);
        o << farmers.size() << '\n';
        for (auto& f : farmers) o << f.getId() << ' ' << quoted(f.getName()) << ' ' << quoted(f.getPhone()) << ' ' << quoted(f.getAddress()) << '\n';
        o << farms.size() << '\n';
        for (auto& f : farms) o << f.id << ' ' << f.farmerId << ' ' << quoted(f.crop) << ' ' << quoted(f.location) << ' ' << f.acres << '\n';
        o << diseases.size() << '\n';
        for (auto& d : diseases) o << d.id << ' ' << quoted(d.name) << ' ' << quoted(d.crop) << ' ' << quoted(d.symptoms) << ' ' << quoted(d.severity) << '\n';
        o << reports.size() << '\n';
        for (auto& r : reports)
            o << r.id << ' ' << r.farmerId << ' ' << r.farmId << ' ' << r.diseaseId << ' ' << quoted(r.date) << ' ' << quoted(r.stage) << ' '
              << r.affectedArea << ' ' << quoted(r.symptoms) << ' ' << quoted(r.notes) << '\n';
        o << advisories.size() << '\n';
        for (auto& a : advisories) o << a.id << ' ' << a.diseaseId << ' ' << quoted(a.guidance) << ' ' << quoted(a.recommendation) << '\n';
        o << officers.size() << '\n';
        for (auto& x : officers) o << x.getId() << ' ' << quoted(x.getName()) << ' ' << quoted(x.getPhone()) << ' ' << quoted(x.getLocation()) << '\n';
        o << visits.size() << '\n';
        for (auto& v : visits)
            o << v.id << ' ' << v.reportId << ' ' << v.officerId << ' ' << quoted(v.date) << ' ' << quoted(v.status) << ' ' << quoted(v.outcome) << ' '
              << v.charge << ' ' << v.paid << '\n';
        o.flush();
        if (!o) throw runtime_error("Text file write failed.");
        dirty = false;
        cout << "Saved to crop_data.txt\n";
    }
    void loadText() {
        ifstream in("crop_data.txt");
        if (!in) throw runtime_error("crop_data.txt is unavailable.");
        vector<Farmer> a;
        vector<Farm> b;
        vector<Disease> c;
        vector<ObservationReport> d;
        vector<Advisory> e;
        vector<Officer> f;
        vector<Visit> g;
        size_t n;
        if (!(in >> n) || n > 100000) throw runtime_error("Invalid farmer count.");
        for (size_t k = 0; k < n; k++) {
            int id; string x, y, z;
            in >> id >> quoted(x) >> quoted(y) >> quoted(z);
            if (!in) throw runtime_error("Text file is incomplete or corrupted.");
            a.emplace_back(id, x, y, z);
        }
        if (!(in >> n) || n > 100000) throw runtime_error("Invalid farm count.");
        for (size_t k = 0; k < n; k++) {
            Farm x;
            in >> x.id >> x.farmerId >> quoted(x.crop) >> quoted(x.location) >> x.acres;
            if (!in) throw runtime_error("Text file is incomplete or corrupted.");
            b.push_back(x);
        }
        if (!(in >> n) || n > 100000) throw runtime_error("Invalid disease count.");
        for (size_t k = 0; k < n; k++) {
            Disease x;
            in >> x.id >> quoted(x.name) >> quoted(x.crop) >> quoted(x.symptoms) >> quoted(x.severity);
            if (!in) throw runtime_error("Text file is incomplete or corrupted.");
            c.push_back(x);
        }
        if (!(in >> n) || n > 100000) throw runtime_error("Invalid report count.");
        for (size_t k = 0; k < n; k++) {
            ObservationReport x;
            in >> x.id >> x.farmerId >> x.farmId >> x.diseaseId >> quoted(x.date) >> quoted(x.stage) >> x.affectedArea >> quoted(x.symptoms) >> quoted(x.notes);
            if (!in) throw runtime_error("Text file is incomplete or corrupted.");
            d.push_back(x);
        }
        if (!(in >> n) || n > 100000) throw runtime_error("Invalid advisory count.");
        for (size_t k = 0; k < n; k++) {
            Advisory x;
            in >> x.id >> x.diseaseId >> quoted(x.guidance) >> quoted(x.recommendation);
            if (!in) throw runtime_error("Text file is incomplete or corrupted.");
            e.push_back(x);
        }
        if (!(in >> n) || n > 100000) throw runtime_error("Invalid officer count.");
        for (size_t k = 0; k < n; k++) {
            int id; string x, y, z;
            in >> id >> quoted(x) >> quoted(y) >> quoted(z);
            if (!in) throw runtime_error("Text file is incomplete or corrupted.");
            f.emplace_back(id, x, y, z);
        }
        if (!(in >> n) || n > 100000) throw runtime_error("Invalid visit count.");
        for (size_t k = 0; k < n; k++) {
            Visit x;
            in >> x.id >> x.reportId >> x.officerId >> quoted(x.date) >> quoted(x.status) >> quoted(x.outcome) >> x.charge >> x.paid;
            if (!in) throw runtime_error("Text file is incomplete or corrupted.");
            g.push_back(x);
        }
        validateLoaded(a, b, c, d, e, f, g);
        farmers.swap(a); farms.swap(b); diseases.swap(c); reports.swap(d);
        advisories.swap(e); officers.swap(f); visits.swap(g);
        rebuildDerived();
        dirty = false;
        cout << "All records loaded from text file.\n";
    }
    void saveBinary() const {
        ofstream o("crop_data.bin", ios::binary);
        if (!o) throw runtime_error("Cannot open binary file for writing.");
        size_t n = farmers.size();
        writePod(o, n);
        for (auto& f : farmers) { writePod(o, f.getId()); writeStr(o, f.getName()); writeStr(o, f.getPhone()); writeStr(o, f.getAddress()); }
        n = farms.size(); writePod(o, n);
        for (auto& f : farms) { writePod(o, f.id); writePod(o, f.farmerId); writeStr(o, f.crop); writeStr(o, f.location); writePod(o, f.acres); }
        n = diseases.size(); writePod(o, n);
        for (auto& d : diseases) { writePod(o, d.id); writeStr(o, d.name); writeStr(o, d.crop); writeStr(o, d.symptoms); writeStr(o, d.severity); }
        n = reports.size(); writePod(o, n);
        for (auto& r : reports) {
            writePod(o, r.id); writePod(o, r.farmerId); writePod(o, r.farmId); writePod(o, r.diseaseId);
            writeStr(o, r.date); writeStr(o, r.stage); writePod(o, r.affectedArea); writeStr(o, r.symptoms); writeStr(o, r.notes);
        }
        n = advisories.size(); writePod(o, n);
        for (auto& a : advisories) { writePod(o, a.id); writePod(o, a.diseaseId); writeStr(o, a.guidance); writeStr(o, a.recommendation); }
        n = officers.size(); writePod(o, n);
        for (auto& x : officers) { writePod(o, x.getId()); writeStr(o, x.getName()); writeStr(o, x.getPhone()); writeStr(o, x.getLocation()); }
        n = visits.size(); writePod(o, n);
        for (auto& v : visits) {
            writePod(o, v.id); writePod(o, v.reportId); writePod(o, v.officerId);
            writeStr(o, v.date); writeStr(o, v.status); writeStr(o, v.outcome); writePod(o, v.charge); writePod(o, v.paid);
        }
        o.flush();
        if (!o) throw runtime_error("Binary file write failed.");
        dirty = false;
        cout << "Saved to crop_data.bin\n";
    }
    void loadBinary() {
        ifstream in("crop_data.bin", ios::binary);
        if (!in) throw runtime_error("crop_data.bin is unavailable.");
        vector<Farmer> a;
        vector<Farm> b;
        vector<Disease> c;
        vector<ObservationReport> d;
        vector<Advisory> e;
        vector<Officer> f;
        vector<Visit> g;
        size_t n;
        auto getCount = [&]() {
            size_t z;
            readPod(in, z);
            if (z > 100000) throw runtime_error("Invalid record count in binary file.");
            return z;
        };
        n = getCount();
        for (size_t k = 0; k < n; k++) {
            int id; string x, y, z;
            readPod(in, id); readStr(in, x); readStr(in, y); readStr(in, z);
            a.emplace_back(id, x, y, z);
        }
        n = getCount();
        for (size_t k = 0; k < n; k++) {
            Farm x;
            readPod(in, x.id); readPod(in, x.farmerId); readStr(in, x.crop); readStr(in, x.location); readPod(in, x.acres);
            b.push_back(x);
        }
        n = getCount();
        for (size_t k = 0; k < n; k++) {
            Disease x;
            readPod(in, x.id); readStr(in, x.name); readStr(in, x.crop); readStr(in, x.symptoms); readStr(in, x.severity);
            c.push_back(x);
        }
        n = getCount();
        for (size_t k = 0; k < n; k++) {
            ObservationReport x;
            readPod(in, x.id); readPod(in, x.farmerId); readPod(in, x.farmId); readPod(in, x.diseaseId);
            readStr(in, x.date); readStr(in, x.stage); readPod(in, x.affectedArea); readStr(in, x.symptoms); readStr(in, x.notes);
            d.push_back(x);
        }
        n = getCount();
        for (size_t k = 0; k < n; k++) {
            Advisory x;
            readPod(in, x.id); readPod(in, x.diseaseId); readStr(in, x.guidance); readStr(in, x.recommendation);
            e.push_back(x);
        }
        n = getCount();
        for (size_t k = 0; k < n; k++) {
            int id; string x, y, z;
            readPod(in, id); readStr(in, x); readStr(in, y); readStr(in, z);
            f.emplace_back(id, x, y, z);
        }
        n = getCount();
        for (size_t k = 0; k < n; k++) {
            Visit x;
            readPod(in, x.id); readPod(in, x.reportId); readPod(in, x.officerId);
            readStr(in, x.date); readStr(in, x.status); readStr(in, x.outcome); readPod(in, x.charge); readPod(in, x.paid);
            g.push_back(x);
        }
        validateLoaded(a, b, c, d, e, f, g);
        farmers.swap(a); farms.swap(b); diseases.swap(c); reports.swap(d);
        advisories.swap(e); officers.swap(f); visits.swap(g);
        rebuildDerived();
        dirty = false;
        cout << "All records loaded from binary file.\n";
    }
    void autoLoad() {
        ifstream t("crop_data.txt");
        if (t.good()) {
            t.close();
            try { loadText(); return; }
            catch (const exception& e) { cout << "Warning: could not load text file (" << e.what() << ").\n"; }
        }
        ifstream b("crop_data.bin", ios::binary);
        if (b.good()) {
            b.close();
            try { loadBinary(); return; }
            catch (const exception& e) { cout << "Warning: could not load binary file (" << e.what() << ").\n"; }
        }
        cout << "No usable previous data file found. Starting a new database.\n";
    }

    // ---------- Menu ----------
    void menu() {
        int choice;
        do {
            cout << "\n===== CROP DISEASE REPORTING & FARMER ADVISORY =====\n"
                    "Educational records only - not a substitute for professional diagnosis.\n"
                    "1 Add Farmer\n2 Display Farmers\n3 Search Farmer\n4 Update Farmer\n"
                    "5 Add Farm\n6 Display Farms\n7 Search Farm\n8 Update Farm\n"
                    "9 Add Disease\n10 Display Diseases\n11 Search Disease\n12 Update Disease\n"
                    "13 Add Observation Report\n14 Display Reports\n15 Search Report\n16 Update Report\n"
                    "17 Add Advisory\n18 Display Advisories\n19 Search Advisory\n20 Update Advisory\n"
                    "21 Add Officer\n22 Display Officers\n23 Search Officer\n24 Update Officer\n"
                    "25 Add Follow-up Visit\n26 Display Visits\n27 Search Visit\n28 Update Visit\n"
                    "29 Cancel Visit\n30 Process Pending Visits\n31 Payment and Balance\n"
                    "32 Summary Reports\n33 Advisory History\n34 Pending Follow-ups Report\n"
                    "35 Filter Reports by Crop\n36 Sort Reports\n37 High Affected Area Reports\n"
                    "38 STL Algorithm Demonstration\n39 C++ Concepts Demonstration\n"
                    "40 Display Record Counts & Activity\n41 Save Text File\n42 Load Text File\n"
                    "43 Save Binary File\n44 Load Binary File\n45 Exit\n46 Classify Symptoms (suggest disease)\n";
            choice = inputInt("Enter choice: ");
            try {
                switch (choice) {
                    case 1: addFarmer(); break;
                    case 2: listFarmers(); break;
                    case 3: searchFarmer(); break;
                    case 4: updateFarmer(); break;
                    case 5: addFarm(); break;
                    case 6: listFarms(); break;
                    case 7: searchFarm(); break;
                    case 8: updateFarm(); break;
                    case 9: addDisease(); break;
                    case 10: listDiseases(); break;
                    case 11: searchDisease(); break;
                    case 12: updateDisease(); break;
                    case 13: addReport(); break;
                    case 14: listReports(); break;
                    case 15: searchReport(); break;
                    case 16: updateReport(); break;
                    case 17: addAdvisory(); break;
                    case 18: listAdvisories(); break;
                    case 19: searchAdvisory(); break;
                    case 20: updateAdvisory(); break;
                    case 21: addOfficer(); break;
                    case 22: listOfficers(); break;
                    case 23: searchOfficer(); break;
                    case 24: updateOfficer(); break;
                    case 25: addVisit(); break;
                    case 26: listVisits(); break;
                    case 27: searchVisit(); break;
                    case 28: updateVisit(); break;
                    case 29: cancelVisit(); break;
                    case 30: processQueue(); break;
                    case 31: payment(); break;
                    case 32: summary(); break;
                    case 33: advisoryHistory(); break;
                    case 34: pendingReport(); break;
                    case 35: filterCrop(); break;
                    case 36: sortReports(); break;
                    case 37: highAreaReports(); break;
                    case 38: algorithmReport(); break;
                    case 39: demonstrateRecords(); break;
                    case 40: showCounts(); break;
                    case 41: saveText(); break;
                    case 42: confirmDiscard(); loadText(); break;
                    case 43: saveBinary(); break;
                    case 44: confirmDiscard(); loadBinary(); break;
                    case 46: classifyMenu(); break;
                    case 45: saveText(); saveBinary(); cout << "Data saved. Goodbye.\n"; break;
                    default: cout << "Invalid menu choice. Try again.\n";
                }
            }
            catch (const exception& e) {
                cout << "Operation failed: " << e.what() << "\n";
                try { throw; }  // meaningful rethrow: classify the failure
                catch (const invalid_argument&) { cout << "Please correct the entered information and retry.\n"; }
                catch (const exception&) { cout << "The operation was safely cancelled.\n"; }
            }
        } while (choice != 45);
    }
};
int System::actions = 0;

int main() {
    try {
        System app;
        app.autoLoad();
        app.menu();
    }
    catch (const exception& e) {
        cerr << "Fatal application error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}