#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cstdint>
#include <iomanip>
#include <map>
#include <windows.h>
using namespace std;
// Color codes for Windows console
enum ConsoleColor {
    BLACK = 0,
    BLUE = 1,
    GREEN = 2,
    CYAN = 3,
    RED = 4,
    MAGENTA = 5,
    YELLOW = 6,
    WHITE = 7,
    GRAY = 8,
    BRIGHT_BLUE = 9,
    BRIGHT_GREEN = 10,
    BRIGHT_CYAN = 11,
    BRIGHT_RED = 12,
    BRIGHT_MAGENTA = 13,
    BRIGHT_YELLOW = 14,
    BRIGHT_WHITE = 15
};

void setColor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

void resetColor() {
    setColor(WHITE);
}

void printHeader(const string& text) {
    setColor(BRIGHT_CYAN);
    cout << "══════════════════════════════════════════════════════════════" << endl;
    cout << "                     " << text << "                           " << endl;
    cout << "══════════════════════════════════════════════════════════════" << endl;
    resetColor();
}

void printMenuTitle(const string& text) {
    setColor(BRIGHT_YELLOW);
    cout << "\n▓▓▓ " << text << " ▓▓▓" << endl;
    resetColor();
}

void printSuccess(const string& text) {
    setColor(BRIGHT_GREEN);
    cout << "✅ " << text << endl;
    resetColor();
}

void printError(const string& text) {
    setColor(BRIGHT_RED);
    cout << "❌ " << text << endl;
    resetColor();
}

void printWarning(const string& text) {
    setColor(BRIGHT_YELLOW);
    cout << "⚠️ " << text << endl;
    resetColor();
}

void printInfo(const string& text) {
    setColor(BRIGHT_CYAN);
    cout << "💡 " << text << endl;
    resetColor();
}
// ---------------- Venue Hierarchy ----------------
class Venue {
public:
    string venueID;
    string venueName;
    string type;  // "building" or "room"

    Venue() : venueID(""), venueName(""), type("") {}
    Venue(string id, string name, string t) : venueID(id), venueName(name), type(t) {}
    virtual ~Venue() = default;
};
class Room;
class Building : public Venue {
public:
    vector<Room*> rooms;

    Building(string id, string name) : Venue(id, name, "building") {
        buildingID = id;      // Keep for backward compatibility
        buildingName = name;  // Keep for backward compatibility
    }

    // Keep original properties for backward compatibility
    string buildingID;
    string buildingName;
};

class Room : public Venue {
public:
    string roomID;       // Keep for backward compatibility
    string roomName;     // Keep for backward compatibility
    string buildingID;
    string buildingName;
    bool isAllocated;

    // Updated constructors
    Room() : Venue(), isAllocated(false) {
        roomID = "";
        roomName = "";
        buildingID = "";
        buildingName = "";
    }

    Room(const string& id, const string& name)
        : Venue(id, name, "room"), isAllocated(false) {
        roomID = id;      // Maintain backward compatibility
        roomName = name;  // Maintain backward compatibility
        buildingID = "";
        buildingName = "";
    }

    Room(const string& id, const string& name, const string& bID, const string& bName = "")
        : Venue(id, name, "room"), buildingID(bID), buildingName(bName), isAllocated(false) {
        roomID = id;      // Maintain backward compatibility  
        roomName = name;  // Maintain backward compatibility
    }
};

vector<Building> buildingList;

void initializeBuildingsAndRooms(vector<Room*>& sysRooms) {
    for (auto& b : buildingList) {
        for (int i = 1; i <= 5; ++i) {
            string roomId = b.buildingID + "_R" + to_string(i);
            string roomName = "Room " + to_string(i);
            Room* r = new Room(roomId, roomName, b.buildingID, b.buildingName);
            b.rooms.push_back(r);
            sysRooms.push_back(r);
        }
    }
}
// ---------------- Person Hierarchy ----------------
class Person {
public:
    string personID;
    string name;
    string email;
    string role;
    Person() : personID(""), name(""), email(""), role("") {}
    Person(string id, string n, string e, string r) : personID(id), name(n), email(e), role(r) {}
    virtual ~Person() = default;
};
class Instructor;

class TA;
class Section {
public:
    string sectionID;
    string sectionName;
    string roomID;
    string labID;
    string instructorID;
    vector<string> taIDs;
    Instructor* instructor;
    vector<TA*> tas;
    Room* room;

    Section() : sectionID(""), sectionName(""), instructor(nullptr), room(nullptr) {
        roomID = "";
        labID = "";
    }

    Section(string id, string name) : sectionID(id), sectionName(name), instructor(nullptr), room(nullptr) {
        roomID = "";
        labID = "";
    }
};
class Schedule;
class Instructor : public Person {
public:
    string labID;                    // Lab the instructor teaches
    vector<Section*> assignedSections; // Sections the instructor is assigned to
    vector<Schedule*> schedules;

    Instructor() : Person(), labID("") {}
    Instructor(string id, string n, string e) : Person(id, n, e, "Instructor"), labID("") {}
};



class TA : public Person {
public:
    TA() : Person() {}
    TA(string id, string n, string e) : Person(id, n, e, "TA") {}
};

class Attendant : public Person {
public:
    string assignedBuilding;   // NEW — building the attendant is responsible for

    Attendant() : Person() {}
    Attendant(string id, string n, string e) : Person(id, n, e, "Attendant") { assignedBuilding = ""; }
};

class HOD : public Person {
public:
    HOD() : Person() {}
    HOD(string id, string n, string e) : Person(id, n, e, "HOD") {}
};

class AcademicOfficer : public Person {
public:
    AcademicOfficer() : Person() {}
    AcademicOfficer(string id, string n, string e) : Person(id, n, e, "AcademicOfficer") {}
};

// ---------------- Section and Room ----------------


// ---------------- Timing Hierarchy ----------------
class Timing {
public:
    string startTime;
    string endTime;
    Timing() : startTime(""), endTime("") {}
    Timing(string start, string end) : startTime(start), endTime(end) {}
    virtual ~Timing() = default;
};

class Schedule : public Timing {
public:
    string id;
    string sectionID;
    string day;
    string roomID;
    Instructor* instructor;
    Schedule() : Timing(), id(""), sectionID(""), day(""), roomID(""), instructor(NULL) {}
    Schedule(string sid, string sec, string d, string r, string s, string e) : Timing(s, e), id(sid), sectionID(sec), day(d), roomID(r), instructor(NULL) {}
};

class Timesheet : public Timing {
public:
    string id;
    string sectionID;
    string date;
    string attendantID;
    Timesheet() : Timing(), id(""), sectionID(""), date(""), attendantID("") {}
    Timesheet(string id_, string sec, string dt, string s, string e, string att)
        : Timing(s, e), id(id_), sectionID(sec), date(dt), attendantID(att) {}
};

class MakeUpLab : public Timing {
public:
    string reason;
    string id;
    string sectionID;
    string requestedBy;
    string assignedBy;
    string day;  // Add this field

    MakeUpLab() : Timing(), reason(""), id(""), sectionID(""), requestedBy(""), assignedBy(""), day("") {}
    MakeUpLab(string start, string end, string r) : Timing(start, end), reason(r), id(""), sectionID(""), requestedBy(""), assignedBy(""), day("") {}
    MakeUpLab(string start, string end, string r, string d) : Timing(start, end), reason(r), id(""), sectionID(""), requestedBy(""), assignedBy(""), day(d) {}
};

// ---------------- Lab and Course ----------------
class Lab {
public:
    string labID;
    string labName;
    vector<string> sectionIDs;
    vector<Section*> sections;

    Lab() : labID(""), labName("") {}
    Lab(string id, string name) : labID(id), labName(name) {}
    ~Lab() = default;
    void addSection(Section* section) {
      
        sections.push_back(section);

       
        if (std::find(sectionIDs.begin(), sectionIDs.end(), section->sectionID) == sectionIDs.end()) {
            sectionIDs.push_back(section->sectionID);
        }
        section->labID = this->labID;
    }
};

class Course {
public:
    string courseID;
    string courseName;
    Lab* lab;
    string labID;
    Course() : courseID(""), courseName(""), lab(nullptr) {}
    Course(string id, string n) : courseID(id), courseName(n), lab(nullptr) {}
};
void initializeBuildingsOnly() {
    buildingList.clear();
    // Recreate the fixed list of Buildings
    buildingList.push_back(Building("B1", "Science Building"));
    buildingList.push_back(Building("B2", "Engineering Building"));
    buildingList.push_back(Building("B3", "Math Building"));
}

// ---------------- LabSystem ----------------
class LabSystem {
public:
    // in-memory objects
    vector<Person*> people;          // HOD, AO, Instructor, TA, Attendant
    vector<Lab*> labs;
    vector<Section*> sections;
    vector<Room*> rooms;
    vector<Course*> courses;
    vector<Schedule*> schedules;
    vector<Timesheet*> timesheets;
    vector<MakeUpLab*> makeups;

    // files (binary)
    const string peopleFile = "people.dat";
    const string labsFile = "labs.dat";
    const string sectionsFile = "sections.dat";
    const string roomsFile = "rooms.dat";
    const string coursesFile = "courses.dat";
    const string schedulesFile = "schedules.dat";
    const string timesheetsFile = "timesheets.dat";
    const string makeupsFile = "makeups.dat";

    // xls (csv-like) for viewing
    const string scheduleXLS = "schedule.xls";
    const string timesheetXLS = "timesheet.xls";

    LabSystem() {
        loadAll(); // automatic load at startup
    }

    ~LabSystem() {
        // free memory
        for (auto p : people) delete p;
        for (auto l : labs) delete l;
        for (auto s : sections) delete s;
        for (auto r : rooms) delete r;
        for (auto c : courses) delete c;
        for (auto s : schedules) delete s;
        for (auto t : timesheets) delete t;
        for (auto m : makeups) delete m;
    }
    bool isValidDate(const string& date) {
        // Check basic format: YYYY-MM-DD
        if (date.length() != 10) return false;
        if (date[4] != '-' || date[7] != '-') return false;

        // Check if all other characters are digits
        for (int i = 0; i < 10; i++) {
            if (i == 4 || i == 7) continue; // Skip dashes
            if (!isdigit(date[i])) return false;
        }

        // Extract components
        string yearStr = date.substr(0, 4);
        string monthStr = date.substr(5, 2);
        string dayStr = date.substr(8, 2);

        int year, month, day;
        try {
            year = stoi(yearStr);
            month = stoi(monthStr);
            day = stoi(dayStr);
        }
        catch (...) {
            return false;
        }

        // Basic validation
        if (year < 2000 || year > 2100) return false;
        if (month < 1 || month > 12) return false;
        if (day < 1 || day > 31) return false;

        // Month-specific day validation
        if (month == 2) {
            // February - simple check (not accounting for leap years)
            if (day > 29) return false;
        }
        else if (month == 4 || month == 6 || month == 9 || month == 11) {
            // Months with 30 days
            if (day > 30) return false;
        }

        return true;
    }
    bool isValidTime(const string& time) {
        // Check basic format: HH:MM
        if (time.length() != 5) return false;
        if (time[2] != ':') return false;

        // Check if all other characters are digits
        for (int i = 0; i < 5; i++) {
            if (i == 2) continue; // Skip colon
            if (!isdigit(time[i])) return false;
        }

        // Extract components
        string hourStr = time.substr(0, 2);
        string minuteStr = time.substr(3, 2);

        int hour, minute;
        try {
            hour = stoi(hourStr);
            minute = stoi(minuteStr);
        }
        catch (...) {
            return false;
        }

        // Validation
        if (hour < 0 || hour > 23) return false;
        if (minute < 0 || minute > 59) return false;

        return true;
    }
    bool isValidEmail(const string& email) {
        // Basic email format check
        if (email.empty()) return false;

        // Check for @ symbol
        size_t atPos = email.find('@');
        if (atPos == string::npos || atPos == 0 || atPos == email.length() - 1) {
            return false;
        }

        // Check for dot after @
        size_t dotPos = email.find('.', atPos);
        if (dotPos == string::npos || dotPos == email.length() - 1) {
            return false;
        }

        return true;
    }
    bool hasTimeConflict(const string& sectionID, const string& day, const string& startTime, const string& endTime) {
        double newStart = 0.0, newEnd = 0.0;

        try {
            newStart = stod(startTime.substr(0, 2)) + stod(startTime.substr(3, 2)) / 60.0;
            newEnd = stod(endTime.substr(0, 2)) + stod(endTime.substr(3, 2)) / 60.0;
        }
        catch (...) {
            return false; // Invalid time format
        }

        for (auto s : schedules) {
            if (s->sectionID == sectionID && s->day == day) {
                double existingStart = 0.0, existingEnd = 0.0;
                try {
                    existingStart = stod(s->startTime.substr(0, 2)) + stod(s->startTime.substr(3, 2)) / 60.0;
                    existingEnd = stod(s->endTime.substr(0, 2)) + stod(s->endTime.substr(3, 2)) / 60.0;
                }
                catch (...) {
                    continue;
                }

                // Check for overlap
                if (!(newEnd <= existingStart || newStart >= existingEnd)) {
                    return true; // Conflict found
                }
            }
        }
        return false; // No conflict
    }
    bool isValidNumber(const string& input) {
        if (input.empty()) return false;
        for (char c : input) {
            if (!isdigit(c)) return false;
        }
        return true;
    }
    bool isValidName(const string& name) {
        if (name.empty()) return false;
        for (char c : name) {
            if (!isalpha(c) && c != ' ' && c != '.') {
                return false;
            }
        }
        return true;
    }




















    // In LabSystem class
    void linkRoomsToBuildings() {
       
        initializeBuildingsOnly();
        for (auto r : rooms) {
            bool foundBuilding = false;
            for (auto& b : buildingList) {
                if (b.buildingID == r->buildingID) {
                    b.rooms.push_back(r);
                    foundBuilding = true;
                    break;
                }
            }
        }
    }// ---------------- Binary helpers ----------------
    static void writeString(ofstream& ofs, const string& s) {
        uint32_t n = (uint32_t)s.size();
        ofs.write((char*)&n, sizeof(n));
        if (n) ofs.write(s.data(), n);
    }
    static string readString(ifstream& ifs) {
        uint32_t n;
        ifs.read((char*)&n, sizeof(n));
        string s;
        if (n) {
            s.resize(n);
            ifs.read(&s[0], n);
        }
        return s;
    }

    // ---------------- Find helpers ----------------
    Person* findPersonById(const string& id) {
        for (auto p : people) if (p->personID == id) return p;
        return nullptr;
    }
    Instructor* findInstructorById(const string& id) {
        Person* p = findPersonById(id);
        if (!p) return nullptr;
        if (p->role == "Instructor") return dynamic_cast<Instructor*>(p);
        return nullptr;
    }
    TA* findTAById(const string& id) {
        Person* p = findPersonById(id);
        if (!p) return nullptr;
        if (p->role == "TA") return static_cast<TA*>(p);
        return nullptr;
    }
    Lab* findLabById(const string& id) {
        for (auto l : labs) if (l->labID == id) return l;
        return nullptr;
    }
    Section* findSectionById(const string& id) {
        for (auto s : sections) if (s->sectionID == id) return s;
        return nullptr;
    }
    Room* findRoomById(const string& id) {
        for (auto r : rooms) if (r->roomID == id) return r;
        return nullptr;
    }
    Schedule* findScheduleById(const string& id) {
        for (auto s : schedules) if (s->id == id) return s;
        return nullptr;
    }

    // ---------------- XLS utilities ----------------
    void ensureScheduleXLSHeader() {
        // Always recreate the file with the correct header
        ofstream ofs(scheduleXLS, ios::trunc); // ios::trunc will overwrite the file
        ofs << "ScheduleID,SectionID,LabName,InstructorName,Day,RoomID,Start,End\n";
        ofs.close();
        cout << "✅ Created new schedule file with correct format.\n";
    }

    void rebuildScheduleXLS() {
        ofstream ofs(scheduleXLS, ios::trunc);
        if (!ofs.is_open()) {
            cout << "❌ CRITICAL ERROR: Cannot open schedule file for writing!" << endl;
            cout << "File may be open in another program (Excel, etc.)" << endl;
            return;
        }

        ofs << "ScheduleID,SectionID,LabName,InstructorName,Day,RoomID,Start,End\n";

        for (auto s : schedules) {
            Section* sec = findSectionById(s->sectionID);
            Lab* lab = sec ? findLabById(sec->labID) : nullptr;
            Instructor* inst = sec ? sec->instructor : nullptr;

            string labName = lab ? lab->labName : "N/A";
            string instName = inst ? inst->name : "N/A";

            ofs << s->id << "," << s->sectionID << "," << labName << "," << instName
                << "," << s->day << "," << s->roomID << "," << s->startTime << "," << s->endTime << "\n";
        }

        ofs.close();
        cout << "✅ Schedule file rebuilt with " << schedules.size() << " schedules.\n";
    }
    // Inside LabSystem::appendScheduleXLS(Schedule* s)
    void appendScheduleXLS(Schedule* s) {
        Section* sec = findSectionById(s->sectionID);
        Lab* lab = sec ? findLabById(sec->labID) : nullptr;
        Instructor* inst = sec ? sec->instructor : nullptr;

        string labName = lab ? lab->labName : "N/A";
        string instName = inst ? inst->name : "N/A";

        // Check if file exists and has correct format
        ifstream ifs(scheduleXLS);
        bool needsNewFile = !ifs.is_open();
        if (ifs.is_open()) {
            string firstLine;
            getline(ifs, firstLine);
            if (firstLine != "ScheduleID,SectionID,LabName,InstructorName,Day,RoomID,Start,End") {
                needsNewFile = true;
            }
            ifs.close();
        }

        if (needsNewFile) {
            ensureScheduleXLSHeader();
        }

        ofstream ofs(scheduleXLS, ios::app);
        if (!ofs.is_open()) {
            cout << "⚠️  Append failed, rebuilding schedule file..." << endl;
            rebuildScheduleXLS();
            return;
        }

        ofs << s->id << "," << s->sectionID << "," << labName << "," << instName
            << "," << s->day << "," << s->roomID << "," << s->startTime << "," << s->endTime << "\n";

        ofs.close();
        cout << "✅ Schedule saved to file: " << s->id << "\n";
    }

    void ensureTimesheetXLSHeader() {
        // Always recreate the file with the correct header
        ofstream ofs(timesheetXLS, ios::trunc);
        ofs << "TimesheetID,SectionID,LabName,InstructorName,Date,Start,End,AttendantID\n";
        ofs.close();
        cout << "✅ Created new timesheet file with correct format.\n";
    }
    Section* findSectionByIdCaseInsensitive(const string& id) {
        string lowerId = id;
        transform(lowerId.begin(), lowerId.end(), lowerId.begin(), ::tolower);

        for (auto s : sections) {
            string sectionIdLower = s->sectionID;
            transform(sectionIdLower.begin(), sectionIdLower.end(), sectionIdLower.begin(), ::tolower);

            if (sectionIdLower == lowerId) {
                return s;
            }
        }
        return nullptr;
    }
    void appendTimesheetXLS(Timesheet* t, const string& labName, const string& instName) {
        // Check if this timesheet ID already exists in the file
        ifstream ifs(timesheetXLS);
        string line;
        bool timesheetExists = false;

        if (ifs.is_open()) {
            // Skip header
            getline(ifs, line);

            while (getline(ifs, line)) {
                if (!line.empty()) {
                    stringstream ss(line);
                    string existingId;
                    getline(ss, existingId, ',');

                    if (existingId == t->id) {
                        timesheetExists = true;
                        break;
                    }
                }
            }
            ifs.close();
        }

        // If timesheet already exists, rebuild the entire file
        if (timesheetExists) {
            rebuildTimesheetXLS();
            return;
        }

        // Otherwise, append the new timesheet
        ofstream ofs(timesheetXLS, ios::app);
        if (!ofs.is_open()) {
            cout << "❌ Error: Could not open timesheet file for writing.\n";
            return;
        }

        ofs << t->id << "," << t->sectionID << "," << labName << "," << instName
            << "," << t->date << "," << t->startTime << "," << t->endTime << "," << t->attendantID << "\n";

        ofs.close();
        cout << "✅ Timesheet saved to file: " << t->id << "\n";
    }


    void viewScheduleXLS() {
        ifstream ifs(scheduleXLS);
        if (!ifs) { cout << "No schedule file found.\n"; return; }
        string line;
        while (getline(ifs, line)) cout << line << "\n";
        ifs.close();
    }
    void viewTimesheetXLS() {
        ifstream ifs(timesheetXLS);
        if (!ifs) { cout << "No timesheet file found.\n"; return; }
        string line;
        while (getline(ifs, line)) cout << line << "\n";
        ifs.close();
    }
    void clearAllSchedules() {
        cout << "🔄 Clearing all schedules...\n";

        // Clear from memory
        for (auto s : schedules) delete s;
        schedules.clear();
        cout << "✅ Cleared schedules from memory.\n";

        // Clear makeup labs that are related to schedules
        vector<MakeUpLab*> remainingMakeups;
        for (auto m : makeups) {
            if (m->assignedBy.empty()) {
                remainingMakeups.push_back(m); // Keep unassigned makeup requests
            }
            else {
                delete m; // Delete assigned makeup labs
            }
        }
        makeups = remainingMakeups;

        // COMPLETELY CLEAN SCHEDULE FILE
        remove(scheduleXLS.c_str());
        ofstream ofs(scheduleXLS, ios::trunc);
        if (!ofs.is_open()) {
            cout << "❌ Cannot open schedule file for writing.\n";
            return;
        }
        ofs << "ScheduleID,SectionID,LabName,InstructorName,Day,RoomID,Start,End\n";
        ofs.close();

        saveAll();
        cout << "✅ Successfully cleared all schedules and cleaned Excel file.\n";
    }
    // ---------------- Save functions (write entire collections) ----------------
    void savePeople() {
        ofstream ofs(peopleFile, ios::binary | ios::trunc);
        uint32_t n = (uint32_t)people.size();
        ofs.write((char*)&n, sizeof(n));
        for (auto p : people) {
            writeString(ofs, p->role);
            writeString(ofs, p->personID);
            writeString(ofs, p->name);
            writeString(ofs, p->email);

            // Save additional role-specific data
            if (p->role == "Attendant") {
                Attendant* att = static_cast<Attendant*>(p);
                writeString(ofs, att->assignedBuilding);
            }
            else {
                // For other roles, save empty string to maintain file structure
                writeString(ofs, "");
            }
        }
    }
    void saveLabs() {
        ofstream ofs(labsFile, ios::binary | ios::trunc);
        uint32_t n = (uint32_t)labs.size();
        ofs.write((char*)&n, sizeof(n));

        for (auto l : labs) {
            writeString(ofs, l->labID);
            writeString(ofs, l->labName);

            // Save section IDs
            uint32_t k = (uint32_t)l->sections.size();
            ofs.write((char*)&k, sizeof(k));
            for (auto s : l->sections) {
                writeString(ofs, s->sectionID);
            }
        }
    }
    void saveSections() {
        ofstream ofs(sectionsFile, ios::binary | ios::trunc);
        uint32_t n = (uint32_t)sections.size();
        ofs.write((char*)&n, sizeof(n));

        for (auto s : sections) {
            writeString(ofs, s->sectionID);
            writeString(ofs, s->sectionName);
            writeString(ofs, s->instructor ? s->instructor->personID : string(""));

            // Save room ID
            writeString(ofs, s->room ? s->room->roomID : string(""));

            // Save TA IDs
            uint32_t k = (uint32_t)s->tas.size();
            ofs.write((char*)&k, sizeof(k));
            for (auto ta : s->tas) {
                writeString(ofs, ta->personID);
            }
        }
    }
    void saveRooms() {
        ofstream ofs(roomsFile, ios::binary | ios::trunc);
        if (!ofs) return;

        uint32_t n = (uint32_t)rooms.size();
        ofs.write((char*)&n, sizeof(n));

        for (auto r : rooms) {
            writeString(ofs, r->roomID);
            writeString(ofs, r->roomName);
            writeString(ofs, r->buildingID);   // NEW
            ofs.write((char*)&r->isAllocated, sizeof(r->isAllocated)); // NEW
        }
    }

    void saveCourses() {
        ofstream ofs(coursesFile, ios::binary | ios::trunc);
        uint32_t n = (uint32_t)courses.size();
        ofs.write((char*)&n, sizeof(n));
        for (auto c : courses) {
            writeString(ofs, c->courseID);
            writeString(ofs, c->courseName);
            writeString(ofs, c->lab ? c->lab->labID : string(""));
        }
    }
    void saveSchedules() {
        ofstream ofs(schedulesFile, ios::binary | ios::trunc);
        uint32_t n = (uint32_t)schedules.size();
        ofs.write((char*)&n, sizeof(n));
        for (auto s : schedules) {
            writeString(ofs, s->id);
            writeString(ofs, s->sectionID);
            writeString(ofs, s->day);
            writeString(ofs, s->roomID);
            writeString(ofs, s->startTime);
            writeString(ofs, s->endTime);
        }
    }
    void saveTimesheets() {
        ofstream ofs(timesheetsFile, ios::binary | ios::trunc);
        uint32_t n = (uint32_t)timesheets.size();
        ofs.write((char*)&n, sizeof(n));
        for (auto t : timesheets) {
            writeString(ofs, t->id);
            writeString(ofs, t->sectionID);
            writeString(ofs, t->date);
            writeString(ofs, t->startTime);
            writeString(ofs, t->endTime);
            writeString(ofs, t->attendantID);
        }
    }
    void saveMakeups() {
        ofstream ofs(makeupsFile, ios::binary);
        if (!ofs) return;
        uint32_t n = makeups.size();
        ofs.write((char*)&n, sizeof(n));
        for (auto m : makeups) {
            writeString(ofs, m->id);
            writeString(ofs, m->sectionID);
            writeString(ofs, m->startTime);
            writeString(ofs, m->endTime);
            writeString(ofs, m->reason);
            writeString(ofs, m->requestedBy);
            writeString(ofs, m->assignedBy);
            writeString(ofs, m->day);  // Save day field
        }
    }
    void saveAll() {
        savePeople();


        saveRooms();
        saveSections();
        saveLabs();
        saveCourses();
        saveSchedules();
        saveTimesheets();
        saveMakeups();
    }

    // ---------------- Load functions ----------------
    void loadPeople() {
        // clear existing
        for (auto p : people) delete p;
        people.clear();
        ifstream ifs(peopleFile, ios::binary);
        if (!ifs) {
            cout << "No people file found. Starting with empty people list." << endl;
            return;
        }

        uint32_t n;
        ifs.read((char*)&n, sizeof(n));

        // Check if we're at the end of file (for backward compatibility)
        if (ifs.eof()) {
            cout << "People file is empty or corrupted." << endl;
            return;
        }

        for (uint32_t i = 0; i < n; ++i) {
            string role = readString(ifs);
            string id = readString(ifs);
            string nm = readString(ifs);
            string em = readString(ifs);

            Person* p = nullptr;

            // Try to read additional data, but handle case where it might not exist
            string additionalData = "";
            if (ifs.peek() != EOF) {
                additionalData = readString(ifs);
            }

            if (role == "Instructor") {
                p = new Instructor(id, nm, em);
            }
            else if (role == "TA") {
                p = new TA(id, nm, em);
            }
            else if (role == "Attendant") {
                p = new Attendant(id, nm, em);
                Attendant* att = static_cast<Attendant*>(p);
                att->assignedBuilding = additionalData;
            }
            else if (role == "HOD") {
                p = new HOD(id, nm, em);
            }
            else if (role == "AcademicOfficer") {
                p = new AcademicOfficer(id, nm, em);
            }
            else {
                p = new Person(id, nm, em, role);
            }
            people.push_back(p);

            cout << "Loaded: " << p->name << " (" << p->role << ")";
            if (role == "Attendant") {
                cout << " -> Building: '" << additionalData << "'";
            }
            cout << endl;
        }
    }

    void loadSections() {
        for (auto s : sections) delete s;
        sections.clear();

        ifstream ifs(sectionsFile, ios::binary);
        if (!ifs) return;

        uint32_t n;
        ifs.read((char*)&n, sizeof(n));

        for (uint32_t i = 0; i < n; ++i) {
            string id = readString(ifs);
            string name = readString(ifs);
            string instrId = readString(ifs);
            string roomId = readString(ifs);

            Section* s = new Section(id, name);
            s->instructorID = instrId;
            s->roomID = roomId;

            uint32_t k; ifs.read((char*)&k, sizeof(k));
            for (uint32_t j = 0; j < k; ++j) {
                string taId = readString(ifs);
                s->taIDs.push_back(taId);
            }

            sections.push_back(s);
        }
        // ✅ NO DEBUG PRINT - Clean and silent
    }



    void loadRooms() {
        for (auto r : rooms) delete r;
        rooms.clear();

        ifstream ifs(roomsFile, ios::binary);
        if (!ifs) return;

        uint32_t n;
        ifs.read((char*)&n, sizeof(n));

        for (uint32_t i = 0; i < n; ++i) {

            string id = readString(ifs);
            string name = readString(ifs);

            // NEW FIELDS
            string building = readString(ifs);
            bool allocated;
            ifs.read((char*)&allocated, sizeof(allocated));

            Room* r = new Room(id, name);
            r->buildingID = building;     // NEW
            r->isAllocated = allocated;   // NEW

            rooms.push_back(r);
        }
    }

    void loadSchedules() {
        for (auto s : schedules) delete s;
        schedules.clear();
        ifstream ifs(schedulesFile, ios::binary);
        if (!ifs) return;
        uint32_t n; ifs.read((char*)&n, sizeof(n));
        for (uint32_t i = 0; i < n; ++i) {
            string id = readString(ifs);
            string secid = readString(ifs);
            string day = readString(ifs);
            string roomid = readString(ifs);
            string st = readString(ifs);
            string en = readString(ifs);
            Schedule* s = new Schedule(id, secid, day, roomid, st, en);
            schedules.push_back(s);
        }
    }

    void loadTimesheets() {
        for (auto t : timesheets) delete t;
        timesheets.clear(); // Clear vector successfully

        ifstream ifs(timesheetsFile, ios::binary);
        if (!ifs) return;

        uint32_t n; ifs.read((char*)&n, sizeof(n));
        for (uint32_t i = 0; i < n; ++i) {
            string id = readString(ifs);
            string secid = readString(ifs);
            string date = readString(ifs);
            string st = readString(ifs);
            string en = readString(ifs);
            string att = readString(ifs);

            // Ensure no external data dependency here
            Timesheet* t = new Timesheet(id, secid, date, st, en, att);
            timesheets.push_back(t); // Data should be pushed successfully
        }
    }

    void loadMakeups() {
        for (auto m : makeups) delete m;
        makeups.clear();
        ifstream ifs(makeupsFile, ios::binary);
        if (!ifs) return;

        uint32_t n;
        ifs.read((char*)&n, sizeof(n));

        // FIX: Explicit cast to avoid warning
        for (uint32_t i = 0; i < n; ++i) {
            string id = readString(ifs);
            string secid = readString(ifs);
            string st = readString(ifs);
            string en = readString(ifs);
            string reason = readString(ifs);
            string req = readString(ifs);
            string assigned = readString(ifs);
            string day = readString(ifs);

            MakeUpLab* m = new MakeUpLab(st, en, reason);
            m->id = id;
            m->sectionID = secid;
            m->requestedBy = req;
            m->assignedBy = assigned;
            m->day = day;
            makeups.push_back(m);
        }
    }

    void loadLabs() {
        for (auto l : labs) delete l;
        labs.clear();

        ifstream ifs(labsFile, ios::binary);
        if (!ifs) return;

        uint32_t n;
        ifs.read((char*)&n, sizeof(n));

        for (uint32_t i = 0; i < n; ++i) {
            string labid = readString(ifs);
            string name = readString(ifs);
            Lab* l = new Lab(labid, name);

            uint32_t k;
            ifs.read((char*)&k, sizeof(k));
            for (uint32_t j = 0; j < k; ++j) {
                string secId = readString(ifs);
                if (!secId.empty()) {
                    Section* s = findSectionById(secId);
                    if (s) {
                        l->addSection(s);
                        s->labID = labid;
                    }
                }
            }
            labs.push_back(l);
        }
        // ✅ NO DEBUG PRINT - Clean and silent
    }

    void loadCourses() {
        for (auto c : courses) delete c;
        courses.clear();
        ifstream ifs(coursesFile, ios::binary);
        if (!ifs) return;
        uint32_t n; ifs.read((char*)&n, sizeof(n));
        for (uint32_t i = 0; i < n; ++i) {
            string cid = readString(ifs);
            string cname = readString(ifs);
            string labid = readString(ifs);
            Course* c = new Course(cid, cname);
            courses.push_back(c);
        }
    }

    void relinkAfterLoad() {
        // ---------------- Relink Sections to Labs ----------------
        for (auto lab : labs) {
            lab->sections.clear();
            for (const string& secID : lab->sectionIDs) {
                Section* s = findSectionById(secID);
                if (s) {
                    lab->sections.push_back(s);
                    s->labID = lab->labID;
                }
            }
        }

        // ---------------- Relink Room, Instructor, and TAs for Sections ----------------
        for (auto sec : sections) {
            if (!sec->roomID.empty()) {
                sec->room = findRoomById(sec->roomID);
            }
            if (!sec->instructorID.empty()) {
                sec->instructor = findInstructorById(sec->instructorID);
                
            }
            sec->tas.clear();
            for (const string& taID : sec->taIDs) {
                TA* ta = findTAById(taID);
                if (ta) sec->tas.push_back(ta);
            }
        }

        // ---------------- Relink Labs to Courses ----------------
        for (auto course : courses) {
            if (!course->labID.empty()) {
                Lab* lab = findLabById(course->labID);
                if (lab) course->lab = lab;
            }
        }
        // ✅ NO "Rooms successfully relinked" MESSAGE
    }
    // load everything

    void fixInvalidTimeFormats() {
        cout << "🔧 Checking for invalid time formats..." << endl;
        int fixedCount = 0;

        for (auto s : schedules) {
            // Fix semicolons in time formats
            if (s->startTime.find(';') != string::npos) {
                cout << "Fixing start time: " << s->startTime << " -> ";
                replace(s->startTime.begin(), s->startTime.end(), ';', ':');
                cout << s->startTime << endl;
                fixedCount++;
            }
            if (s->endTime.find(';') != string::npos) {
                cout << "Fixing end time: " << s->endTime << " -> ";
                replace(s->endTime.begin(), s->endTime.end(), ';', ':');
                cout << s->endTime << endl;
                fixedCount++;
            }
        }

        for (auto m : makeups) {
            if (m->startTime.find(';') != string::npos) {
                replace(m->startTime.begin(), m->startTime.end(), ';', ':');
                fixedCount++;
            }
            if (m->endTime.find(';') != string::npos) {
                replace(m->endTime.begin(), m->endTime.end(), ';', ':');
                fixedCount++;
            }
        }

        if (fixedCount > 0) {
            rebuildScheduleXLS();
            saveAll();
            cout << "✅ Fixed " << fixedCount << " invalid time formats." << endl;
        }
        else {
            cout << "✅ No invalid time formats found." << endl;
        }
    }
    void loadAll() {
        cout << "🔄 Loading all data..." << endl;

        loadPeople();     // people first

        // If we have attendants but no building data, rebuild the file
        bool needsRebuild = false;
        for (auto p : people) {
            if (p->role == "Attendant") {
                Attendant* att = static_cast<Attendant*>(p);
                if (att->assignedBuilding.empty()) {
                    needsRebuild = true;
                    break;
                }
            }
        }

        if (needsRebuild) {
            cout << "⚠️  Old file format detected. Rebuilding..." << endl;
            rebuildPeopleFile();
        }

        loadRooms();
        linkRoomsToBuildings();
        loadSections();
        loadLabs();
        loadCourses();
        loadSchedules();
        loadTimesheets();
        loadMakeups();
        relinkAfterLoad();

        cout << "✅ All data loaded successfully." << endl;
        fixInvalidTimeFormats();
    }
    void rebuildPeopleFile() {
        cout << "🔄 Rebuilding people file with new structure..." << endl;

        // Save current people to temporary memory
        vector<Person*> tempPeople = people;

        // Delete the old file
        remove(peopleFile.c_str());

        // Clear and reload to create new file structure
        people.clear();
        people = tempPeople;

        // Save with new structure
        savePeople();

        cout << "✅ People file rebuilt with new structure." << endl;
    }
    double timeToDouble(const string& time) {
        try {
            return stod(time.substr(0, 2)) + stod(time.substr(3, 2)) / 60.0;
        }
        catch (...) {
            return 0.0;
        }
    }

    bool hasSectionTimeConflict(const string& sectionID, const string& day, const string& startTime, const string& endTime, const string& excludeScheduleId) {
        double newStart = 0.0, newEnd = 0.0;

        try {
            newStart = stod(startTime.substr(0, 2)) + stod(startTime.substr(3, 2)) / 60.0;
            newEnd = stod(endTime.substr(0, 2)) + stod(endTime.substr(3, 2)) / 60.0;
        }
        catch (...) {
            return false;
        }

        string lowerDay = day;
        transform(lowerDay.begin(), lowerDay.end(), lowerDay.begin(), ::tolower);

        for (auto s : schedules) {
            string scheduleDayLower = s->day;
            transform(scheduleDayLower.begin(), scheduleDayLower.end(), scheduleDayLower.begin(), ::tolower);

            if (s->sectionID == sectionID && scheduleDayLower == lowerDay && s->id != excludeScheduleId) {
                double existingStart = 0.0, existingEnd = 0.0;
                try {
                    existingStart = stod(s->startTime.substr(0, 2)) + stod(s->startTime.substr(3, 2)) / 60.0;
                    existingEnd = stod(s->endTime.substr(0, 2)) + stod(s->endTime.substr(3, 2)) / 60.0;
                }
                catch (...) {
                    continue;
                }

                if (!(newEnd <= existingStart || newStart >= existingEnd)) {
                    return true;
                }
            }
        }
        return false;
    }

    bool hasExactScheduleConflict(const string& sectionID, const string& day,const string& roomID, const string& startTime,const string& endTime) {
        // Convert input to lowercase for case-insensitive comparison
        string lowerDay = day;
        transform(lowerDay.begin(), lowerDay.end(), lowerDay.begin(), ::tolower);

        for (auto s : schedules) {
            string scheduleDayLower = s->day;
            transform(scheduleDayLower.begin(), scheduleDayLower.end(), scheduleDayLower.begin(), ::tolower);

            // Check for exact duplicate (case-insensitive for day)
            if (s->sectionID == sectionID &&
                scheduleDayLower == lowerDay &&
                s->roomID == roomID &&
                s->startTime == startTime &&
                s->endTime == endTime) {
                return true; // Exact duplicate found
            }

            // Check for time overlaps with same section and day (case-insensitive)
            if (s->sectionID == sectionID && scheduleDayLower == lowerDay) {
                double newStart = timeToDouble(startTime);
                double newEnd = timeToDouble(endTime);
                double existingStart = timeToDouble(s->startTime);
                double existingEnd = timeToDouble(s->endTime);

                if (!(newEnd <= existingStart || newStart >= existingEnd)) {
                    return true; // Time overlap found
                }
            }
        }
        return false;
    }
    bool hasRoomTimeConflict(const string& roomID, const string& day, const string& startTime, const string& endTime, const string& excludeScheduleId) {
        double newStart = 0.0, newEnd = 0.0;

        try {
            newStart = stod(startTime.substr(0, 2)) + stod(startTime.substr(3, 2)) / 60.0;
            newEnd = stod(endTime.substr(0, 2)) + stod(endTime.substr(3, 2)) / 60.0;
        }
        catch (...) {
            return false;
        }

        string lowerDay = day;
        transform(lowerDay.begin(), lowerDay.end(), lowerDay.begin(), ::tolower);

        for (auto s : schedules) {
            string scheduleDayLower = s->day;
            transform(scheduleDayLower.begin(), scheduleDayLower.end(), scheduleDayLower.begin(), ::tolower);

            if (s->roomID == roomID && scheduleDayLower == lowerDay && s->id != excludeScheduleId) {
                double existingStart = 0.0, existingEnd = 0.0;
                try {
                    existingStart = stod(s->startTime.substr(0, 2)) + stod(s->startTime.substr(3, 2)) / 60.0;
                    existingEnd = stod(s->endTime.substr(0, 2)) + stod(s->endTime.substr(3, 2)) / 60.0;
                }
                catch (...) {
                    continue;
                }

                bool timeOverlap = !(newEnd <= existingStart || newStart >= existingEnd);
                if (timeOverlap) {
                    return true;
                }
            }
        }
        return false;
    }
    bool hasInstructorTimeConflict(const string& instructorID, const string& day, const string& startTime, const string& endTime, const string& excludeScheduleId = "") {
        double newStart = 0.0, newEnd = 0.0;

        try {
            newStart = stod(startTime.substr(0, 2)) + stod(startTime.substr(3, 2)) / 60.0;
            newEnd = stod(endTime.substr(0, 2)) + stod(endTime.substr(3, 2)) / 60.0;
        }
        catch (...) {
            return false;
        }

        string lowerDay = day;
        transform(lowerDay.begin(), lowerDay.end(), lowerDay.begin(), ::tolower);

        for (auto s : schedules) {
            string scheduleDayLower = s->day;
            transform(scheduleDayLower.begin(), scheduleDayLower.end(), scheduleDayLower.begin(), ::tolower);

            if (s->instructor && s->instructor->personID == instructorID &&
                scheduleDayLower == lowerDay && s->id != excludeScheduleId) {
                double existingStart = 0.0, existingEnd = 0.0;
                try {
                    existingStart = stod(s->startTime.substr(0, 2)) + stod(s->startTime.substr(3, 2)) / 60.0;
                    existingEnd = stod(s->endTime.substr(0, 2)) + stod(s->endTime.substr(3, 2)) / 60.0;
                }
                catch (...) {
                    continue;
                }

                bool timeOverlap = !(newEnd <= existingStart || newStart >= existingEnd);
                if (timeOverlap) {
                    return true;
                }
            }
        }
        return false;
    }
    bool hasTimesheetConflict(const string& sectionID, const string& date, const string& startTime, const string& endTime, const string& excludeTimesheetId) {
        double newStart = 0.0, newEnd = 0.0;

        try {
            newStart = stod(startTime.substr(0, 2)) + stod(startTime.substr(3, 2)) / 60.0;
            newEnd = stod(endTime.substr(0, 2)) + stod(endTime.substr(3, 2)) / 60.0;
        }
        catch (...) {
            return false;
        }

        string lowerDate = date;
        transform(lowerDate.begin(), lowerDate.end(), lowerDate.begin(), ::tolower);

        for (auto t : timesheets) {
            string timesheetDateLower = t->date;
            transform(timesheetDateLower.begin(), timesheetDateLower.end(), timesheetDateLower.begin(), ::tolower);

            if (t->sectionID == sectionID && timesheetDateLower == lowerDate && t->id != excludeTimesheetId) {
                double existingStart = 0.0, existingEnd = 0.0;
                try {
                    existingStart = stod(t->startTime.substr(0, 2)) + stod(t->startTime.substr(3, 2)) / 60.0;
                    existingEnd = stod(t->endTime.substr(0, 2)) + stod(t->endTime.substr(3, 2)) / 60.0;
                }
                catch (...) {
                    continue;
                }

                bool timeOverlap = !(newEnd <= existingStart || newStart >= existingEnd);
                if (timeOverlap) {
                    return true;
                }
            }
        }
        return false;
    }

    void showDetailedConflicts(const string& sectionID, const string& roomID, const string& instructorID, const string& day, const string& startTime, const string& endTime) {
        double newStart = 0.0, newEnd = 0.0;
        try {
            newStart = stod(startTime.substr(0, 2)) + stod(startTime.substr(3, 2)) / 60.0;
            newEnd = stod(endTime.substr(0, 2)) + stod(endTime.substr(3, 2)) / 60.0;
        }
        catch (...) {
            return;
        }

        // Check schedule conflicts
        for (auto s : schedules) {
            if (s->day == day) {
                double existingStart = 0.0, existingEnd = 0.0;
                try {
                    existingStart = stod(s->startTime.substr(0, 2)) + stod(s->startTime.substr(3, 2)) / 60.0;
                    existingEnd = stod(s->endTime.substr(0, 2)) + stod(s->endTime.substr(3, 2)) / 60.0;
                }
                catch (...) {
                    continue;
                }

                bool timeOverlap = !(newEnd <= existingStart || newStart >= existingEnd);
                bool isConflict = false;
                string conflictType;

                if (s->sectionID == sectionID && timeOverlap) {
                    isConflict = true;
                    conflictType = "SECTION";
                }
                else if (s->roomID == roomID && timeOverlap) {
                    isConflict = true;
                    conflictType = "ROOM";
                }
                else if (s->instructor && s->instructor->personID == instructorID && timeOverlap) {
                    isConflict = true;
                    conflictType = "INSTRUCTOR";
                }

                if (isConflict) {
                    cout << "  - " << conflictType << " CONFLICT: " << s->id
                        << " | " << s->sectionID << " | " << s->roomID
                        << " | " << s->startTime << "-" << s->endTime
                        << " | Instructor: " << (s->instructor ? s->instructor->name : "N/A") << "\n";
                }
            }
        }

        // Check timesheet conflicts
        for (auto t : timesheets) {
            if (t->date == day) {
                double existingStart = 0.0, existingEnd = 0.0;
                try {
                    existingStart = stod(t->startTime.substr(0, 2)) + stod(t->startTime.substr(3, 2)) / 60.0;
                    existingEnd = stod(t->endTime.substr(0, 2)) + stod(t->endTime.substr(3, 2)) / 60.0;
                }
                catch (...) {
                    continue;
                }

                bool timeOverlap = !(newEnd <= existingStart || newStart >= existingEnd);
                if (t->sectionID == sectionID && timeOverlap) {
                    cout << "  - TIMESHEET CONFLICT: " << t->id
                        << " | " << t->sectionID << " | " << t->date
                        << " | " << t->startTime << "-" << t->endTime << "\n";
                }
            }
        }
    }
    
    // ---------------- HOD Menu Helper Functions ----------------
    void addAcademicOfficer() {
        string n, e;

        // Auto-generate unique Academic Officer ID
        int aoCount = 0;
        for (auto person : people) {
            if (person->role == "AcademicOfficer") {
                aoCount++;
            }
        }
        string id = "AO" + to_string(aoCount + 1);
        cout << "Auto-generated Academic Officer ID: " << id << endl;

        // Get remaining details
        cout << "Name: "; cin.ignore(); getline(cin, n);
        cout << "Email: "; getline(cin, e);

        // Create and save new officer
        people.push_back(new AcademicOfficer(id, n, e));
        saveAll();
        cout << "✅ Academic Officer added and saved.\n";
    }

    void deleteAcademicOfficer() {
        cout << "List of Academic Officers:\n";
        vector<AcademicOfficer*> aos;
        vector<int> indices;

        for (size_t i = 0; i < people.size(); ++i) {
            if (people[i]->role == "AcademicOfficer") {
                aos.push_back(static_cast<AcademicOfficer*>(people[i]));
                indices.push_back(i);
                cout << indices.size() << ". " << people[i]->name << " (" << people[i]->personID << ")\n";
            }
        }

        if (aos.empty()) {
            cout << "No Academic Officers found.\n";
            return;
        }

        int choice;
        cout << "Select Academic Officer to delete: "; cin >> choice;
        if (choice < 1 || choice >(int)aos.size()) {
            cout << "Invalid selection.\n";
            return;
        }

        int indexToDelete = indices[choice - 1];
        delete people[indexToDelete];
        people.erase(people.begin() + indexToDelete);
        saveAll();
        cout << "Academic Officer deleted and saved.\n";
    }
    double calculatePositiveDuration(const string& startTime, const string& endTime) {
        try {
            double startHour = stod(startTime.substr(0, 2)) + stod(startTime.substr(3, 2)) / 60.0;
            double endHour = stod(endTime.substr(0, 2)) + stod(endTime.substr(3, 2)) / 60.0;

            double duration = endHour - startHour;

            // Handle overnight sessions (end time next day)
            if (duration < 0) {
                duration += 24.0; // Add 24 hours for next day
            }

            return duration;
        }
        catch (...) {
            return 0.0; // Return 0 if time format is invalid
        }
    }
    void generateCompleteScheduleReport() {
        printHeader("COMPLETE LAB SCHEDULE REPORT - ENTIRE WEEK");

        if (schedules.empty()) {
            printWarning("No schedule data available.");
            return;
        }

        auto toLower = [](string s) {
            transform(s.begin(), s.end(), s.begin(), ::tolower);
            return s;
            };

        vector<string> days = { "MONDAY", "TUESDAY", "WEDNESDAY", "THURSDAY", "FRIDAY", "SATURDAY", "SUNDAY" };
        int totalSessions = 0;

        for (const auto& day : days) {
            setColor(BRIGHT_MAGENTA);
            cout << "\n▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄" << endl;
            cout << "                   " << day << "                   " << endl;
            cout << "▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀" << endl;
            resetColor();

            bool found = false;
            string lowerDay = toLower(day);

            for (auto s : schedules) {
                if (toLower(s->day) == lowerDay) {
                    Section* sec = findSectionById(s->sectionID);
                    Room* room = findRoomById(s->roomID);
                    Instructor* inst = sec ? sec->instructor : nullptr;
                    Lab* lab = sec ? findLabById(sec->labID) : nullptr;

                    setColor(BRIGHT_WHITE);
                    cout << "🕒 " << s->startTime << " - " << s->endTime;
                    setColor(BRIGHT_GREEN);
                    cout << " | 📚 " << (lab ? lab->labName : "N/A");
                    setColor(BRIGHT_CYAN);
                    cout << " | 👥 " << s->sectionID;
                    if (sec) cout << " (" << sec->sectionName << ")";
                    setColor(BRIGHT_YELLOW);
                    if (room) cout << " | 🏠 " << room->roomName;
                    setColor(BRIGHT_MAGENTA);
                    if (inst) cout << " | 👨‍🏫 " << inst->name;
                    cout << endl;
                    resetColor();

                    found = true;
                    totalSessions++;
                }
            }

            if (!found) {
                setColor(GRAY);
                cout << "📭 No labs scheduled" << endl;
                resetColor();
            }
        }

        setColor(BRIGHT_GREEN);
        cout << "\n══════════════════════════════════════════════════════════════" << endl;
        cout << "📊 REPORT SUMMARY:" << endl;
        cout << "══════════════════════════════════════════════════════════════" << endl;
        cout << "📋 Total Scheduled Sessions: " << totalSessions << endl;
        cout << "📅 Total Days with Sessions: " << schedules.size() << endl;
        cout << "🏫 Total Labs in System: " << labs.size() << endl;
        resetColor();
    }

    void generateCompleteTimesheetReport() {
        printHeader("COMPLETE TIMESHEET REPORT - ENTIRE WEEK");

        if (timesheets.empty()) {
            printWarning("No timesheet data available.");
            return;
        }

        // Group by date
        vector<string> dates;
        vector<vector<Timesheet*>> groupedSheets;

        for (auto t : timesheets) {
            if (find(dates.begin(), dates.end(), t->date) == dates.end()) {
                dates.push_back(t->date);
            }
        }

        for (const auto& date : dates) {
            vector<Timesheet*> sheetsForDate;
            for (auto t : timesheets) {
                if (t->date == date) {
                    sheetsForDate.push_back(t);
                }
            }
            groupedSheets.push_back(sheetsForDate);
        }

        // Display organized by date
        for (size_t i = 0; i < dates.size(); i++) {
            setColor(BRIGHT_BLUE);
            cout << "\n▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄" << endl;
            cout << "                   📅 " << dates[i] << "                   " << endl;
            cout << "▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀" << endl;
            resetColor();

            for (auto t : groupedSheets[i]) {
                Section* sec = findSectionById(t->sectionID);
                Lab* lab = sec ? findLabById(sec->labID) : nullptr;
                Person* att = findPersonById(t->attendantID);
                Instructor* inst = sec ? sec->instructor : nullptr;

                setColor(BRIGHT_WHITE);
                cout << "🕒 " << t->startTime << " - " << t->endTime;
                setColor(BRIGHT_GREEN);
                cout << " | 📚 " << (lab ? lab->labName : "N/A");
                setColor(BRIGHT_CYAN);
                cout << " | 👥 " << t->sectionID;
                if (sec) cout << " (" << sec->sectionName << ")";
                setColor(BRIGHT_YELLOW);
                if (inst) cout << " | 👨‍🏫 " << inst->name;
                setColor(BRIGHT_MAGENTA);
                if (att) cout << " | 👤 " << att->name;

                // Calculate duration
                double duration = calculatePositiveDuration(t->startTime, t->endTime);
                setColor(BRIGHT_CYAN);
                cout << " | ⏱️ " << fixed << setprecision(2) << duration << " hours";
                cout << endl;
                resetColor();
            }
        }

        setColor(BRIGHT_GREEN);
        cout << "\n══════════════════════════════════════════════════════════════" << endl;
        cout << "📊 REPORT SUMMARY:" << endl;
        cout << "══════════════════════════════════════════════════════════════" << endl;
        cout << "📋 Total Timesheet Entries: " << timesheets.size() << endl;
        cout << "📅 Total Dates with Entries: " << dates.size() << endl;
        cout << "🏫 Total Labs with Activity: " << labs.size() << endl;
        resetColor();
    }
    
    void generateLabTimesheetReport() {
        if (labs.empty()) {
            printError("No labs available in the system!");
            return;
        }

        printMenuTitle("AVAILABLE LABS");
        for (size_t i = 0; i < labs.size(); i++) {
            setColor(BRIGHT_WHITE);
            cout << i + 1 << ". ";
            setColor(BRIGHT_CYAN);
            cout << labs[i]->labName;
            setColor(GRAY);
            cout << " (" << labs[i]->labID << ")";
            setColor(BRIGHT_GREEN);
            cout << " - " << labs[i]->sections.size() << " sections" << endl;
        }
        resetColor();

        int labChoice;
        setColor(BRIGHT_CYAN);
        cout << "\nSelect Lab by number: ";
        resetColor();

        // ✅ FIXED: Input validation with proper numeric_limits
        if (!(cin >> labChoice)) {
            cin.clear(); // Clear error flag
            cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n'); // Note the parentheses
            printError("Invalid input! Please enter a number.");
            return;
        }

        if (labChoice < 1 || labChoice > static_cast<int>(labs.size())) {
            printError("Invalid selection! Please choose from the available labs.");
            return;
        }

        // ... rest of your function continues here
        Lab* lab = labs[labChoice - 1];
        string labId = lab->labID;
        // ... etc


        printHeader("TIMESHEET REPORT FOR: " + lab->labName + " (" + labId + ")");

        // Get all sections in this lab
        vector<string> labSectionIDs;
        for (auto section : lab->sections) {
            labSectionIDs.push_back(section->sectionID);
        }

        if (labSectionIDs.empty()) {
            printWarning("No sections found for this lab.");
            return;
        }

        // Get timesheets for this lab
        vector<Timesheet*> labTimesheets;
        for (auto t : timesheets) {
            if (find(labSectionIDs.begin(), labSectionIDs.end(), t->sectionID) != labSectionIDs.end()) {
                labTimesheets.push_back(t);
            }
        }

        if (labTimesheets.empty()) {
            printWarning("No timesheet data available for this lab.");
            return;
        }

        // Calculate totals
        map<string, vector<Timesheet*>> dateGroups;
        double totalContactHours = 0.0;
        int totalSessions = 0;

        setColor(BRIGHT_YELLOW);
        cout << "\n📋 DETAILED TIMESHEET ENTRIES:" << endl;
        cout << "──────────────────────────────────────────────────────────────" << endl;
        resetColor();

        for (auto t : labTimesheets) {
            dateGroups[t->date].push_back(t);
            Section* sec = findSectionById(t->sectionID);
            Person* att = findPersonById(t->attendantID);

            // Calculate duration
            double duration = calculatePositiveDuration(t->startTime, t->endTime);
            totalContactHours += duration;
        

            totalSessions++;

            setColor(BRIGHT_WHITE);
            cout << "📅 " << t->date;
            setColor(BRIGHT_CYAN);
            cout << " | 🕒 " << t->startTime << " - " << t->endTime;
            setColor(BRIGHT_GREEN);
            cout << " | 👥 " << t->sectionID;
            if (sec) cout << " (" << sec->sectionName << ")";
            setColor(BRIGHT_MAGENTA);
            cout << " | ⏱️ " << fixed << setprecision(2) << duration << " hours";
            if (att) {
                setColor(BRIGHT_YELLOW);
                cout << " | 👤 " << att->name;
            }

            // Mark leaves
            if (duration <= 0.1) {
                setColor(BRIGHT_RED);
                cout << " | 🚫 LEAVE";
            }
            cout << endl;
            resetColor();
        }

        // Calculate leaves
        int leaveCount = 0;
        for (auto t : labTimesheets) {
            try {
                double startHour = stod(t->startTime.substr(0, 2)) + stod(t->startTime.substr(3, 2)) / 60.0;
                double endHour = stod(t->endTime.substr(0, 2)) + stod(t->endTime.substr(3, 2)) / 60.0;
                double duration = endHour - startHour;
                if (duration <= 0.1) leaveCount++;
            }
            catch (...) {}
        }

        setColor(BRIGHT_GREEN);
        cout << "\n══════════════════════════════════════════════════════════════" << endl;
        cout << "📊 LAB REPORT SUMMARY:" << endl;
        cout << "══════════════════════════════════════════════════════════════" << endl;
        setColor(BRIGHT_WHITE);
        cout << "🏫 Lab: " << lab->labName << " (" << labId << ")" << endl;
        cout << "👥 Total Sections: " << lab->sections.size() << endl;
        cout << "📋 Total Timesheet Entries: " << labTimesheets.size() << endl;
        setColor(BRIGHT_CYAN);
        cout << "⏱️ Total Contact Hours: " << fixed << setprecision(2) << totalContactHours << " hours" << endl;
        cout << "📊 Total Lab Sessions: " << totalSessions << endl;
        setColor(BRIGHT_RED);
        cout << "🚫 Estimated Leaves: " << leaveCount << endl;
        setColor(BRIGHT_GREEN);
        cout << "📅 Dates with Activity: " << dateGroups.size() << endl;
        resetColor();
    }
    // ---------------- Functionalities ----------------
    void addSchedule() {
        // Auto-generate unique Schedule ID
        string sid = "SCH" + to_string(schedules.size() + 1);
        cout << "Auto-generated Schedule ID: " << sid << endl;

        // ---------------- Select Lab ----------------
        if (labs.empty()) {
            cout << "❌ No labs available. Add labs first.\n";
            return;
        }

        cout << "\nAvailable Labs:\n";
        for (size_t i = 0; i < labs.size(); ++i)
            cout << i + 1 << ". " << labs[i]->labID << " | " << labs[i]->labName << "\n";

        int labChoice;
        cout << "Select Lab by number: ";
        cin >> labChoice;
        if (labChoice < 1 || labChoice >(int)labs.size()) {
            cout << "Invalid selection.\n";
            return;
        }
        Lab* lab = labs[labChoice - 1];

        // ---------------- Select Section ----------------
        if (lab->sections.empty()) {
            cout << "❌ This lab has no sections. Add sections first.\n";
            return;
        }

        cout << "\nSections in lab " << lab->labName << ":\n";
        for (size_t i = 0; i < lab->sections.size(); ++i)
            cout << i + 1 << ". " << lab->sections[i]->sectionID << "\n";

        int secChoice;
        cout << "Select Section by number: ";
        cin >> secChoice;
        if (secChoice < 1 || secChoice >(int)lab->sections.size()) {
            cout << "Invalid selection.\n";
            return;
        }
        Section* sec = lab->sections[secChoice - 1];

        // ---------------- Use Instructor from Section ----------------
        if (!sec->instructor) {
            cout << "❌ Section " << sec->sectionID << " has no instructor assigned yet.\n";
            return;
        }
        Instructor* inst = sec->instructor;
        cout << "Instructor automatically selected: " << inst->name << " (" << inst->personID << ")\n";

        // ---------------- Get Day ----------------
        string day;
        cout << "Day: "; cin >> day;

        Room* room = sec->room;
        if (!room) {
            cout << "❌ Section has no room assigned.\n";
            return;
        }
        cout << "Room: " << room->roomID << " (assigned)\n";

        // ---------------- Get Start Time with Validation ----------------
        string st, en;
        bool validStartTime = false;
        while (!validStartTime) {
            cout << "Start Time (HH:MM): ";
            cin >> st;
            if (isValidTime(st)) {
                validStartTime = true;
            }
            else {
                printError("Invalid time format! Please use HH:MM format (e.g., 09:30)");
            }
        }

        // ---------------- Get End Time with Validation ----------------
        bool validEndTime = false;
        while (!validEndTime) {
            cout << "End Time (HH:MM): ";
            cin >> en;
            if (isValidTime(en)) {
                validEndTime = true;
            }
            else {
                printError("Invalid time format! Please use HH:MM format (e.g., 11:30)");
            }
        }

        // ================= ENHANCED CONFLICT DETECTION =================
        cout << "\n🔍 Checking for conflicts...\n";

        bool hasConflict = false;
        vector<string> conflictReasons;

        // First check for exact duplicates
        if (hasExactScheduleConflict(sec->sectionID, day, room->roomID, st, en)) {
            hasConflict = true;
            conflictReasons.push_back("EXACT DUPLICATE: This exact schedule already exists");
            cout << "✓ Exact duplicate check: ❌ CONFLICT" << endl;
        }
        else {
            cout << "✓ Exact duplicate check: ✅ OK" << endl;
        }

        // 1. Check SECTION conflicts (same section, same day, overlapping time) - NO EXCLUSION for new schedules
        bool sectionConflict = hasSectionTimeConflict(sec->sectionID, day, st, en, "");
        cout << "✓ Section conflict check: " << (sectionConflict ? "❌ CONFLICT" : "✅ OK") << endl;
        if (sectionConflict) {
            hasConflict = true;
            conflictReasons.push_back("Section " + sec->sectionID + " already has class on " + day + " at overlapping time");
        }

        // 2. Check ROOM conflicts (same room, same day, overlapping time) - NO EXCLUSION for new schedules
        bool roomConflict = hasRoomTimeConflict(room->roomID, day, st, en, "");
        cout << "✓ Room conflict check: " << (roomConflict ? "❌ CONFLICT" : "✅ OK") << endl;
        if (roomConflict) {
            hasConflict = true;
            conflictReasons.push_back("Room " + room->roomID + " already booked on " + day + " at overlapping time");
        }

        // 3. Check INSTRUCTOR conflicts (same instructor, same day, overlapping time) - NO EXCLUSION for new schedules
        bool instructorConflict = hasInstructorTimeConflict(inst->personID, day, st, en, "");
        cout << "✓ Instructor conflict check: " << (instructorConflict ? "❌ CONFLICT" : "✅ OK") << endl;
        if (instructorConflict) {
            hasConflict = true;
            conflictReasons.push_back("Instructor " + inst->name + " already teaching on " + day + " at overlapping time");
        }

        // Debug: Show what we're checking against
        cout << "📋 Checking against " << schedules.size() << " existing schedules:\n";
        for (auto s : schedules) {
            cout << "  - " << s->id << " | " << s->sectionID << " | " << s->day
                << " | " << s->roomID << " | " << s->startTime << "-" << s->endTime << endl;
        }

        if (hasConflict) {
            printError("❌ Schedule conflicts detected! Cannot add schedule.");
            cout << "Conflict reasons:\n";
            for (const auto& reason : conflictReasons) {
                cout << "  • " << reason << "\n";
            }

            // Show detailed conflicts
            cout << "\n📋 Conflicting schedules:\n";
            showDetailedConflicts(sec->sectionID, room->roomID, inst->personID, day, st, en);
            return;
        }

        cout << "✅ No conflicts detected. Proceeding with schedule creation...\n";

        // ---------------- Create Schedule ----------------
        Schedule* s = new Schedule(sid, sec->sectionID, day, room->roomID, st, en);
        s->instructor = inst;

        schedules.push_back(s);
        inst->schedules.push_back(s);

        // ---------------- Save and XLS ----------------
        appendScheduleXLS(s);
        saveAll();

        // ---------------- Display confirmation ----------------
        cout << "\n✅ Schedule added successfully (No conflicts detected):\n";
        cout << "Schedule ID: " << s->id
            << ", Lab: " << lab->labName
            << ", Section: " << sec->sectionID
            << ", Instructor: " << inst->name
            << ", Day: " << s->day
            << ", Room: " << s->roomID
            << ", Start: " << s->startTime
            << ", End: " << s->endTime << "\n";
    }

    void viewSchedule() {
        printHeader("SCHEDULE VIEW");

        ifstream ifs(scheduleXLS);
        if (!ifs.is_open()) {
            printError("No schedule file found!");
            return;
        }

        string line;
        vector<vector<string>> data;
        vector<string> headers;

        // Read all data
        int lineCount = 0;
        while (getline(ifs, line)) {
            if (line.empty()) continue;

            vector<string> row;
            stringstream ss(line);
            string cell;

            while (getline(ss, cell, ',')) {
                row.push_back(cell);
            }

            if (lineCount == 0) {
                headers = row;
            }
            else {
                data.push_back(row);
            }
            lineCount++;
        }
        ifs.close();

        if (data.empty()) {
            printWarning("No schedules found in file.");
            return;
        }

        // Calculate column widths
        vector<int> colWidths(headers.size(), 0);
        for (size_t i = 0; i < headers.size(); i++) {
            colWidths[i] = max(colWidths[i], static_cast<int>(headers[i].length()));
        }
        for (auto& row : data) {
            for (size_t i = 0; i < row.size(); i++) {
                colWidths[i] = max(colWidths[i], static_cast<int>(row[i].length()));
            }
        }

        // Add some padding
        for (size_t i = 0; i < colWidths.size(); i++) {
            colWidths[i] += 2;
        }

        // Print colored table header
        setColor(BRIGHT_CYAN);
        cout << "┌";
        for (size_t i = 0; i < colWidths.size(); i++) {
            for (int j = 0; j < colWidths[i]; j++) {
                cout << "─";
            }
            if (i < colWidths.size() - 1) cout << "┬";
        }
        cout << "┐" << endl;

        cout << "│";
        for (size_t i = 0; i < headers.size(); i++) {
            cout << " " << setw(colWidths[i] - 1) << left << headers[i] << "│";
        }
        cout << endl;

        // Print separator
        cout << "├";
        for (size_t i = 0; i < colWidths.size(); i++) {
            for (int j = 0; j < colWidths[i]; j++) {
                cout << "─";
            }
            if (i < colWidths.size() - 1) cout << "┼";
        }
        cout << "┤" << endl;
        resetColor();

        // Print data rows with alternating colors
        for (size_t rowIdx = 0; rowIdx < data.size(); rowIdx++) {
            auto& row = data[rowIdx];

            // Alternate row colors for better readability
            if (rowIdx % 2 == 0) {
                setColor(BRIGHT_WHITE);
            }
            else {
                setColor(GRAY);
            }

            cout << "│";
            for (size_t i = 0; i < row.size(); i++) {
                // Color specific columns differently
                if (i == 2) setColor(BRIGHT_GREEN); // LabName
                else if (i == 3) setColor(BRIGHT_YELLOW); // InstructorName
                else if (i == 4) setColor(BRIGHT_MAGENTA); // Day
                else if (rowIdx % 2 == 0) setColor(BRIGHT_WHITE);
                else setColor(GRAY);

                cout << " " << setw(colWidths[i] - 1) << left << row[i] << "│";
            }
            cout << endl;
        }

        // Print bottom border
        setColor(BRIGHT_CYAN);
        cout << "└";
        for (size_t i = 0; i < colWidths.size(); i++) {
            for (int j = 0; j < colWidths[i]; j++) {
                cout << "─";
            }
            if (i < colWidths.size() - 1) cout << "┴";
        }
        cout << "┘" << endl;
        resetColor();

        setColor(BRIGHT_GREEN);
        cout << "\n📊 TOTAL SCHEDULES: " << data.size() << endl;
        resetColor();
    }

    Timesheet* findTimesheetById(const string& id) {
        for (auto t : timesheets) if (t->id == id) return t;
        return nullptr;
    }

    void addTimesheet(Attendant* loggedInAttendant) {
        // Auto-generate unique Timesheet ID
        string tid = "TS" + to_string(timesheets.size() + 1);
        cout << "Auto-generated Timesheet ID: " << tid << endl;

        // Get attendant's assigned building
        string attendantBuilding = loggedInAttendant->assignedBuilding;
        if (attendantBuilding.empty()) {
            printError("❌ You are not assigned to any building. Contact Academic Officer.");
            return;
        }

        cout << "🏢 Your Assigned Building: " << attendantBuilding << endl;

        // ---------------- Select Lab (only from attendant's building) ----------------
        vector<Lab*> availableLabs;
        cout << "\nAvailable Labs in Your Building:\n";

        for (size_t i = 0; i < labs.size(); ++i) {
            // Check if any section of this lab is in attendant's building
            bool labInBuilding = false;
            for (auto sec : labs[i]->sections) {
                if (sec->room && sec->room->buildingID == attendantBuilding) {
                    labInBuilding = true;
                    break;
                }
            }

            if (labInBuilding) {
                availableLabs.push_back(labs[i]);
                cout << availableLabs.size() << ". " << labs[i]->labID << " | " << labs[i]->labName << "\n";
            }
        }

        if (availableLabs.empty()) {
            printError("❌ No labs available in your assigned building: " + attendantBuilding);
            cout << "Contact Academic Officer to assign labs to your building.\n";
            return;
        }

        int labChoice;
        cout << "Select Lab by number: ";
        cin >> labChoice;
        if (labChoice < 1 || labChoice >(int)availableLabs.size()) {
            cout << "Invalid selection.\n";
            return;
        }
        Lab* lab = availableLabs[labChoice - 1];

        // ---------------- Select Section (only from attendant's building) ----------------
        vector<Section*> availableSections;
        cout << "\nSections in " << lab->labName << " (Your Building):\n";

        for (size_t i = 0; i < lab->sections.size(); ++i) {
            Section* sec = lab->sections[i];
            if (sec->room && sec->room->buildingID == attendantBuilding) {
                availableSections.push_back(sec);
                cout << availableSections.size() << ". " << sec->sectionID;

                // Show room info
                if (sec->room) {
                    cout << " (Room: " << sec->room->roomID << ")";
                }
                cout << "\n";
            }
        }

        if (availableSections.empty()) {
            printError("❌ No sections available in your building for this lab.");
            return;
        }

        int secChoice;
        cout << "Select Section by number: ";
        cin >> secChoice;
        if (secChoice < 1 || secChoice >(int)availableSections.size()) {
            cout << "Invalid selection.\n";
            return;
        }
        Section* sec = availableSections[secChoice - 1];

        // ---------------- Use Instructor from Section ----------------
        if (!sec->instructor) {
            cout << "❌ Section " << sec->sectionID << " has no instructor assigned yet.\n";
            return;
        }
        Instructor* inst = sec->instructor;
        cout << "Instructor automatically selected: " << inst->name << " (" << inst->personID << ")\n";

        // ---------------- Get Date with Validation ----------------
        string date, st, en;

        bool validDate = false;
        while (!validDate) {
            cout << "Date (YYYY-MM-DD): ";
            cin >> date;
            if (isValidDate(date)) {
                validDate = true;
            }
            else {
                printError("Invalid date format! Please use YYYY-MM-DD format (e.g., 2024-11-22)");
            }
        }

        // ---------------- Get Start Time with Validation ----------------
        bool validStartTime = false;
        while (!validStartTime) {
            cout << "Start Time (HH:MM): ";
            cin >> st;
            if (isValidTime(st)) {
                validStartTime = true;
            }
            else {
                printError("Invalid time format! Please use HH:MM format (e.g., 09:30)");
            }
        }

        // ---------------- Get End Time with Validation ----------------
        bool validEndTime = false;
        while (!validEndTime) {
            cout << "End Time (HH:MM): ";
            cin >> en;
            if (isValidTime(en)) {
                validEndTime = true;
            }
            else {
                printError("Invalid time format! Please use HH:MM format (e.g., 11:30)");
            }
        }

        // ================= TIMESHEET CONFLICT DETECTION =================
        bool hasConflict = false;
        vector<string> conflictReasons;

        // 1. Check if section already has timesheet at same date/time
        if (hasTimesheetConflict(sec->sectionID, date, st, en, "")) {
            hasConflict = true;
            conflictReasons.push_back("Section " + sec->sectionID + " already has timesheet on " + date + " at overlapping time");
        }

        // 2. Check if room is already booked for schedule at same date/time
        if (sec->room && hasRoomTimeConflict(sec->room->roomID, date, st, en, "")) {
            hasConflict = true;
            conflictReasons.push_back("Room " + sec->room->roomID + " already has schedule on " + date + " at overlapping time");
        }

        // 3. Check if instructor is already scheduled at same date/time
        if (sec->instructor && hasInstructorTimeConflict(sec->instructor->personID, date, st, en, "")) {
            hasConflict = true;
            conflictReasons.push_back("Instructor " + sec->instructor->name + " already scheduled on " + date + " at overlapping time");
        }

        if (hasConflict) {
            printError("❌ Timesheet conflicts detected! Cannot add timesheet.");
            cout << "Conflict reasons:\n";
            for (const auto& reason : conflictReasons) {
                cout << "  • " << reason << "\n";
            }

            // Show detailed conflicts
            cout << "\n📋 Conflicting activities:\n";
            showDetailedConflicts(sec->sectionID, sec->room ? sec->room->roomID : "",
                sec->instructor ? sec->instructor->personID : "", date, st, en);
            return;
        }

        // Automatically use logged-in attendant's ID
        string aid = loggedInAttendant->personID;
        cout << "Attendant automatically selected: " << loggedInAttendant->name << " (" << aid << ")\n";

        // ---------------- Create Timesheet ----------------
        Timesheet* t = new Timesheet(tid, sec->sectionID, date, st, en, aid);

        // Get lab and instructor info for the file
        string labName = lab->labName;
        string instName = inst->name;

        timesheets.push_back(t);
        appendTimesheetXLS(t, labName, instName);
        saveAll();

        // ---------------- Display confirmation ----------------
        cout << "\n✅ Timesheet added successfully (No conflicts detected):\n";
        cout << "Timesheet ID: " << t->id
            << ", Lab: " << labName
            << ", Section: " << sec->sectionID
            << ", Instructor: " << instName
            << ", Date: " << t->date
            << ", Start: " << t->startTime
            << ", End: " << t->endTime
            << ", Attendant: " << loggedInAttendant->name << " (" << aid << ")\n";

        // Show building and room info
        if (sec->room) {
            cout << "🏢 Building: " << sec->room->buildingID
                << " | 🚪 Room: " << sec->room->roomID << "\n";
        }
    }
    void rebuildTimesheetXLS() {
        // Clear and recreate the timesheet file with updated data
        ofstream ofs(timesheetXLS, ios::trunc);
        if (!ofs.is_open()) {
            cout << "❌ Error: Could not open timesheet file for writing.\n";
            return;
        }

        // Write header
        ofs << "TimesheetID,SectionID,LabName,InstructorName,Date,Start,End,AttendantID\n";

        // Write all timesheets with updated data
        for (auto t : timesheets) {
            Section* sec = findSectionById(t->sectionID);
            Lab* lab = sec ? findLabById(sec->labID) : nullptr;
            Instructor* inst = sec ? sec->instructor : nullptr;

            string labName = lab ? lab->labName : "N/A";
            string instName = inst ? inst->name : "N/A";

            ofs << t->id << "," << t->sectionID << "," << labName << "," << instName
                << "," << t->date << "," << t->startTime << "," << t->endTime << "," << t->attendantID << "\n";
        }

        ofs.close();
        cout << "✅ Timesheet file rebuilt with updated data.\n";
    }
    void updateTimesheet(Attendant* loggedInAttendant) {
        if (timesheets.empty()) {
            cout << "No timesheets available to update.\n";
            return;
        }

        // Get attendant's assigned building
        string attendantBuilding = loggedInAttendant->assignedBuilding;
        if (attendantBuilding.empty()) {
            printError("❌ You are not assigned to any building.");
            return;
        }

        // Show only timesheets created by this attendant FOR THEIR BUILDING
        cout << "\nYour Timesheets (Your Building Only):\n";
        vector<Timesheet*> userTimesheets;

        for (auto t : timesheets) {
            if (t->attendantID == loggedInAttendant->personID) {
                // Check if this timesheet is for a section in attendant's building
                Section* sec = findSectionById(t->sectionID);
                if (sec && sec->room && sec->room->buildingID == attendantBuilding) {
                    userTimesheets.push_back(t);
                }
            }
        }

        if (userTimesheets.empty()) {
            cout << "No timesheets found for your building: " << attendantBuilding << "\n";
            return;
        }

        for (size_t i = 0; i < userTimesheets.size(); ++i) {
            Section* sec = findSectionById(userTimesheets[i]->sectionID);
            Lab* lab = sec ? findLabById(sec->labID) : nullptr;
            string labName = lab ? lab->labName : "N/A";

            cout << i + 1 << ". " << userTimesheets[i]->id
                << " | " << labName
                << " | " << userTimesheets[i]->sectionID
                << " | " << userTimesheets[i]->date
                << " | Room: " << (sec && sec->room ? sec->room->roomID : "N/A") << "\n";
        }

        int choice;
        cout << "Select timesheet to update: ";
        cin >> choice;
        if (choice < 1 || choice >(int)userTimesheets.size()) {
            cout << "Invalid selection.\n";
            return;
        }

        Timesheet* t = userTimesheets[choice - 1];

        cout << "Current Timesheet: " << t->id
            << " | Date: " << t->date
            << " | Time: " << t->startTime << " - " << t->endTime << "\n";

        cout << "New Start Time: "; cin >> t->startTime;
        cout << "New End Time: "; cin >> t->endTime;

        // Save the updated timesheet to binary file
        saveAll();

        // REBUILD the entire XLS file with updated data
        rebuildTimesheetXLS();

        cout << "✅ Timesheet updated and saved.\n";
    }
    
    void viewTimesheet() {
        printHeader("TIMESHEET VIEW");

        ifstream ifs(timesheetXLS);
        if (!ifs.is_open()) {
            printError("No timesheet file found!");
            return;
        }

        string line;
        vector<vector<string>> data;
        vector<string> headers;

        // Read all data
        int lineCount = 0;
        while (getline(ifs, line)) {
            if (line.empty()) continue;

            vector<string> row;
            stringstream ss(line);
            string cell;

            while (getline(ss, cell, ',')) {
                row.push_back(cell);
            }

            if (lineCount == 0) {
                headers = row;
            }
            else {
                data.push_back(row);
            }
            lineCount++;
        }
        ifs.close();

        if (data.empty()) {
            printWarning("No timesheets found in file.");
            return;
        }

        // Calculate column widths
        vector<int> colWidths(headers.size(), 0);
        for (size_t i = 0; i < headers.size(); i++) {
            colWidths[i] = max(colWidths[i], static_cast<int>(headers[i].length()));
        }
        for (auto& row : data) {
            for (size_t i = 0; i < row.size(); i++) {
                colWidths[i] = max(colWidths[i], static_cast<int>(row[i].length()));
            }
        }

        // Add some padding
        for (size_t i = 0; i < colWidths.size(); i++) {
            colWidths[i] += 2;
        }

        // Print colored table header
        setColor(BRIGHT_BLUE);
        cout << "┌";
        for (size_t i = 0; i < colWidths.size(); i++) {
            for (int j = 0; j < colWidths[i]; j++) {
                cout << "─";
            }
            if (i < colWidths.size() - 1) cout << "┬";
        }
        cout << "┐" << endl;

        cout << "│";
        for (size_t i = 0; i < headers.size(); i++) {
            cout << " " << setw(colWidths[i] - 1) << left << headers[i] << "│";
        }
        cout << endl;

        // Print separator
        cout << "├";
        for (size_t i = 0; i < colWidths.size(); i++) {
            for (int j = 0; j < colWidths[i]; j++) {
                cout << "─";
            }
            if (i < colWidths.size() - 1) cout << "┼";
        }
        cout << "┤" << endl;
        resetColor();

        // Print data rows with alternating colors
        for (size_t rowIdx = 0; rowIdx < data.size(); rowIdx++) {
            auto& row = data[rowIdx];

            // Alternate row colors
            if (rowIdx % 2 == 0) {
                setColor(BRIGHT_WHITE);
            }
            else {
                setColor(GRAY);
            }

            cout << "│";
            for (size_t i = 0; i < row.size(); i++) {
                // Color specific columns
                if (i == 2) setColor(BRIGHT_GREEN); // LabName
                else if (i == 3) setColor(BRIGHT_YELLOW); // InstructorName
                else if (i == 4) setColor(BRIGHT_MAGENTA); // Date
                else if (i >= 5 && i <= 6) setColor(BRIGHT_CYAN); // Time columns
                else if (rowIdx % 2 == 0) setColor(BRIGHT_WHITE);
                else setColor(GRAY);

                cout << " " << setw(colWidths[i] - 1) << left << row[i] << "│";
            }
            cout << endl;
        }

        // Print bottom border
        setColor(BRIGHT_BLUE);
        cout << "└";
        for (size_t i = 0; i < colWidths.size(); i++) {
            for (int j = 0; j < colWidths[i]; j++) {
                cout << "─";
            }
            if (i < colWidths.size() - 1) cout << "┴";
        }
        cout << "┘" << endl;
        resetColor();

        setColor(BRIGHT_GREEN);
        cout << "\n📈 TOTAL TIMESHEETS: " << data.size() << endl;
        resetColor();
    }

    void clearAllTimesheets() {
        cout << "🔄 Clearing all timesheets...\n";

        // Clear from memory
        for (auto t : timesheets) delete t;
        timesheets.clear();
        cout << "✅ Cleared timesheets from memory.\n";

        // COMPLETELY CLEAN TIMESHEET FILE
        remove(timesheetXLS.c_str());
        ofstream ofs(timesheetXLS, ios::trunc);
        if (!ofs.is_open()) {
            cout << "❌ Cannot open timesheet file for writing.\n";
            return;
        }
        ofs << "TimesheetID,SectionID,LabName,InstructorName,Date,Start,End,AttendantID\n";
        ofs.close();

        saveAll();
        cout << "✅ Successfully cleared all timesheets and cleaned Excel file.\n";
    }
    void assignInstructorToSection() {
        string secid, instid;
        cout << "Section ID: "; cin >> secid;
        Section* sec = findSectionById(secid);
        if (!sec) { cout << "Section not found.\n"; return; }
        cout << "Instructor ID: "; cin >> instid;
        Instructor* inst = findInstructorById(instid);
        if (!inst) { cout << "Instructor not found.\n"; return; }
        sec->instructor = inst;
        saveAll();
        cout << "Instructor assigned to section and saved.\n";
    }

    void assignTAToSection() {
        string secid, taid;
        cout << "Section ID: "; cin >> secid;
        Section* sec = findSectionById(secid);
        if (!sec) { cout << "Section not found.\n"; return; }
        cout << "TA ID: "; cin >> taid;
        TA* ta = findTAById(taid);
        if (!ta) { cout << "TA not found.\n"; return; }
        sec->tas.push_back(ta);
        saveAll();
        cout << "TA assigned to section and saved.\n";
    }

    void requestMakeUpLab(Person* requester) {
        Instructor* instr = dynamic_cast<Instructor*>(requester);
        if (!instr) {
            cout << "Only instructors can request makeup labs.\n";
            return;
        }

        // Auto-generate unique Makeup Lab ID
        string mid = "M" + to_string(makeups.size() + 1);
        cout << "Auto-generated Makeup Lab ID: " << mid << endl;

        // Find sections where this instructor is assigned
        vector<Section*> teachingSections;
        for (auto lab : labs) {
            for (auto sec : lab->sections) {
                if (sec->instructor == instr || sec->instructorID == instr->personID) {
                    teachingSections.push_back(sec);
                }
            }
        }

        if (teachingSections.empty()) {
            cout << "❌ You are not teaching any sections. Cannot request a makeup lab.\n";
            return;
        }

        // Show sections that this instructor teaches
        cout << "\nYour Teaching Sections:\n";
        for (size_t i = 0; i < teachingSections.size(); ++i) {
            Section* sec = teachingSections[i];
            Lab* lab = findLabById(sec->labID);
            string labName = lab ? lab->labName : "N/A";

            cout << i + 1 << ". " << sec->sectionID << " (" << labName << ")\n";
        }

        // Let instructor select which section to request makeup for
        int secChoice;
        cout << "Select Section by number: ";
        cin >> secChoice;
        if (secChoice < 1 || secChoice > static_cast<int>(teachingSections.size())) {
            cout << "Invalid selection.\n";
            return;
        }

        // Automatically get the selected section
        Section* selectedSection = teachingSections[secChoice - 1];
        string secid = selectedSection->sectionID;

        cout << "Section automatically selected: " << secid << endl;

        // Get remaining details with PROPER VALIDATION
        string start, end, reason, day;

        cout << "Day: ";
        cin >> day;

        // Validate start time
        bool validStartTime = false;
        while (!validStartTime) {
            cout << "Start Time (HH:MM): ";
            cin >> start;
            if (isValidTime(start)) {
                validStartTime = true;
            }
            else {
                printError("Invalid time format! Please use HH:MM format (e.g., 09:30)");
            }
        }

        // Validate end time
        bool validEndTime = false;
        while (!validEndTime) {
            cout << "End Time (HH:MM): ";
            cin >> end;
            if (isValidTime(end)) {
                validEndTime = true;
            }
            else {
                printError("Invalid time format! Please use HH:MM format (e.g., 11:30)");
            }
        }

        cout << "Reason: ";
        cin.ignore();
        getline(cin, reason);

        // Create Makeup Lab request
        MakeUpLab* m = new MakeUpLab(start, end, reason, day);
        m->id = mid;
        m->sectionID = secid;
        m->requestedBy = requester->personID;
        m->assignedBy = "";

        makeups.push_back(m);
        saveAll();

        // Display confirmation
        Lab* lab = findLabById(selectedSection->labID);
        string labName = lab ? lab->labName : "N/A";

        cout << "\n✅ Makeup Lab requested successfully!\n";
        cout << "Makeup Lab ID: " << m->id << endl;
        cout << "Lab: " << labName << endl;
        cout << "Section: " << m->sectionID << endl;
        cout << "Day: " << m->day << endl;
        cout << "Time: " << m->startTime << " - " << m->endTime << endl;
        cout << "Reason: " << m->reason << endl;
        cout << "Status: Pending Academic Officer approval\n";
    }


    void assignMakeUpLab() {
        cout << "List of requested makeup labs (unassigned):\n";
        vector<int> indices;
        for (size_t i = 0; i < makeups.size(); ++i) {
            if (makeups[i]->assignedBy.empty()) {
                cout << indices.size() + 1 << ". ID: " << makeups[i]->id
                    << ", Section: " << makeups[i]->sectionID
                    << ", Day: " << makeups[i]->day  // Added day
                    << ", Requested By: " << makeups[i]->requestedBy
                    << ", Reason: " << makeups[i]->reason << "\n";
                indices.push_back((int)i);
            }
        }
        if (indices.empty()) { cout << "None pending.\n"; return; }
        int sel;
        cout << "Select number to assign: "; cin >> sel;
        if (sel < 1 || sel >(int)indices.size()) { cout << "Invalid.\n"; return; }
        string aid; cout << "Enter your PersonID (AO assigning): "; cin >> aid;
        makeups[indices[sel - 1]]->assignedBy = aid;
        saveAll();
        cout << "Makeup lab assigned and saved.\n";
    }

// Add Lab and Sections with Building & Room Selection
    void addLabWithSections() {
        string labName;
        int numSections;

        // Auto-generate unique Lab ID
        string labId = "L" + to_string(labs.size() + 1);
        cout << "Auto-generated Lab ID: " << labId << endl;

        cout << "Lab Name: "; cin.ignore(); getline(cin, labName);
        Lab* lab = new Lab(labId, labName);

        cout << "Number of sections for this lab: "; cin >> numSections;

        for (int i = 0; i < numSections; ++i) {
            // Auto-generate Section ID in format: [lab_name]-S[section_number]
            string secId = labName + "-S" + to_string(i + 1);
            cout << "Auto-generated Section ID: " << secId << endl;

            // ---------------- Select Building ----------------
            Building* selectedBuilding = nullptr;
            while (true) {
                cout << "\nAvailable Buildings:\n";
                int count = 1;
                vector<Building*> availableBuildings;
                for (auto& b : buildingList) {
                    // Check if building has at least one unallocated room
                    bool hasFreeRoom = false;
                    for (auto r : b.rooms) {
                        if (!r->isAllocated) { hasFreeRoom = true; break; }
                    }
                    if (hasFreeRoom) {
                        cout << count << ". " << b.buildingID << "\n";
                        availableBuildings.push_back(&b);
                        count++;
                    }
                }
                if (availableBuildings.empty()) {
                    cout << "No buildings with available rooms. Please add more buildings.\n";
                    return;
                }

                cout << "Select Building: "; int bChoice; cin >> bChoice;
                if (bChoice < 1 || bChoice >(int)availableBuildings.size()) {
                    cout << "Invalid selection. Try again.\n";
                    continue;
                }
                selectedBuilding = availableBuildings[bChoice - 1];
                break;
            }

            // ---------------- Select Room ----------------
            Room* selectedRoom = nullptr;
            while (true) {
                cout << "\nAvailable Rooms in " << selectedBuilding->buildingID << ":\n";
                int count = 1;
                vector<Room*> freeRooms;
                for (auto r : selectedBuilding->rooms) {
                    if (!r->isAllocated) {
                        cout << count << ". " << r->roomID << "\n";
                        freeRooms.push_back(r);
                        count++;
                    }
                }

                if (freeRooms.empty()) {
                    cout << "No available rooms in this building. Select another building.\n";
                    // Go back to building selection by breaking to outer building selection loop
                    selectedBuilding = nullptr;
                    break;
                }

                cout << "Select Room: "; int rChoice; cin >> rChoice;
                if (rChoice < 1 || rChoice >(int)freeRooms.size()) {
                    cout << "Invalid selection. Try again.\n";
                    continue;
                }
                selectedRoom = freeRooms[rChoice - 1];
                selectedRoom->isAllocated = true;  // mark as allocated
                break;
            }

            // If no room was selected (all rooms full in that building), restart section
            if (!selectedRoom) {
                cout << "Going back to building selection for section " << secId << "...\n";
                i--; // Decrement counter to retry this section
                continue;
            }

            // ---------------- Create Section ----------------
            Section* section = new Section(secId, secId); // name = secId
            section->room = selectedRoom;
            section->labID = lab->labID;

            sections.push_back(section);
            lab->addSection(section);

            cout << "DEBUG: Lab " << lab->labName << " now has " << lab->sections.size() << " sections.\n";
            cout << "Section " << secId << " assigned to "
                << selectedBuilding->buildingID << " | "
                << selectedRoom->roomID << "\n";

            // Show current progress
            cout << "\n--- Progress: " << (i + 1) << "/" << numSections << " sections created ---\n";
        }

        labs.push_back(lab);
        saveAll();
        cout << "Lab '" << labName << "' with " << numSections << " sections added and saved.\n";
    }

    // Add Instructor and assign to unalloted section
    void addInstructorAndAssignSection() {
        string name, email;

        // Count only instructors to generate ID
        int instructorCount = 0;
        for (auto person : people) {
            Instructor* inst = dynamic_cast<Instructor*>(person);
            if (inst != nullptr) {
                instructorCount++;
            }
        }

        // Auto-generate unique Instructor ID
        string id = "I" + to_string(instructorCount + 1);
        cout << "Auto-generated Instructor ID: " << id << endl;

        cout << "Name: "; cin.ignore(); getline(cin, name);
        cout << "Email: "; getline(cin, email);

        // Step 1: Show labs from the existing labs vector
        if (labs.empty()) {
            cout << "No labs exist. Please add labs first.\n";
            return;
        }

        cout << "\nAvailable Labs:\n";
        for (size_t i = 0; i < labs.size(); ++i) {
            cout << i + 1 << ". " << labs[i]->labName << " (" << labs[i]->labID << ")\n";
        }

        cout << "Select lab number to assign: ";
        int labChoice; cin >> labChoice;
        if (labChoice < 1 || labChoice >(int)labs.size()) {
            cout << "Invalid lab selection.\n";
            return;
        }

        Lab* selectedLab = labs[labChoice - 1];

        // Step 2: Show sections of the selected lab without instructors
        vector<Section*> availableSections;
        cout << "\nSections of " << selectedLab->labName << " without instructor:\n";
        for (auto sec : selectedLab->sections) {   // use the lab's own sections
            if (!sec->instructor) {
                availableSections.push_back(sec);
                cout << availableSections.size() << ". " << sec->sectionID << " (" << sec->sectionName << ")\n";
            }
        }

        if (availableSections.empty()) {
            cout << "All sections in this lab already have instructors.\n";
            return;
        }

        cout << "Select section number to assign: ";
        int choice; cin >> choice;
        if (choice < 1 || choice >(int)availableSections.size()) {
            cout << "Invalid selection.\n";
            return;
        }

        // Step 3: Create instructor and assign
        Instructor* inst = new Instructor(id, name, email);
        inst->labID = selectedLab->labID;          // assign lab
        Section* sec = availableSections[choice - 1];
        sec->instructor = inst;                    // assign instructor to section
        sec->instructorID = id;                    // store instructor ID in section
        inst->assignedSections.push_back(sec);    // record section in instructor

        people.push_back(inst);                    // add instructor to people list
        saveAll();

        cout << "Instructor " << name << " (" << id << ") added and assigned to lab " << selectedLab->labName
            << " and section " << sec->sectionID << ".\n";
    }

    // Add TA and assign to one or more sections
    void addTAAndAssignSections() {
        string name, email;

        // Count only TAs to generate ID
        int taCount = 0;
        for (auto person : people) {
            if (person->role == "TA") {
                taCount++;
            }
        }

        // Auto-generate unique TA ID
        string id = "TA" + to_string(taCount + 1);
        cout << "Auto-generated TA ID: " << id << endl;

        cout << "Name: "; cin.ignore(); getline(cin, name);
        cout << "Email: "; getline(cin, email);

        TA* ta = new TA(id, name, email);

        cout << "\nAvailable Sections:\n";
        for (size_t i = 0; i < sections.size(); ++i) {
            cout << i + 1 << ". " << sections[i]->sectionID << " (" << sections[i]->sectionName << ")\n";
        }

        cout << "Enter number of sections to assign this TA: "; int num; cin >> num;
        for (int i = 0; i < num; ++i) {
            cout << "Select section number: "; int choice; cin >> choice;
            if (choice < 1 || choice >(int)sections.size()) {
                cout << "Invalid selection.\n";
                --i;
                continue;
            }
            sections[choice - 1]->tas.push_back(ta);
            // Removed the assignedSections line since TA class doesn't have it
        }

        people.push_back(ta);
        saveAll();
        cout << "TA " << name << " (" << id << ") added and assigned to " << num << " sections.\n";
    }

    // Add Attendant and assign to a building without attendant
    void addAttendantAndAssignBuilding() {
        string name, email;

        // Count only attendants to generate ID
        int attendantCount = 0;
        for (auto p : people) {
            if (p->role == "Attendant") {
                attendantCount++;
            }
        }

        // Auto-generate unique Attendant ID
        string id = "A" + to_string(attendantCount + 1);
        cout << "Auto-generated Attendant ID: " << id << endl;

        cout << "Name: "; cin.ignore(); getline(cin, name);
        cout << "Email: "; getline(cin, email);

        // List buildings that do NOT already have an attendant
        vector<Building*> availableBuildings;
        for (auto& b : buildingList) {
            bool hasAttendant = false;
            for (auto p : people) {
                if (p->role == "Attendant") {
                    Attendant* att = static_cast<Attendant*>(p);
                    if (att->assignedBuilding == b.buildingID) {
                        hasAttendant = true;
                        break;
                    }
                }
            }
            if (!hasAttendant) availableBuildings.push_back(&b);
        }

        if (availableBuildings.empty()) {
            cout << "No buildings available. All buildings already have attendants.\n";
            return;
        }

        cout << "\nAvailable Buildings:\n";
        for (size_t i = 0; i < availableBuildings.size(); ++i) {
            cout << i + 1 << ". " << availableBuildings[i]->buildingID
                << " - " << availableBuildings[i]->buildingName << "\n";
        }

        cout << "Select building number to assign: ";
        int choice; cin >> choice;
        if (choice < 1 || choice >(int)availableBuildings.size()) {
            cout << "Invalid selection.\n";
            return;
        }

        Attendant* att = new Attendant(id, name, email);
        att->assignedBuilding = availableBuildings[choice - 1]->buildingID;
        people.push_back(att);

        // ✅ CRITICAL: Save after assigning building
        saveAll();

        cout << "Attendant " << name << " (" << id << ") added and assigned to building "
            << availableBuildings[choice - 1]->buildingID << ".\n";
    }
    
    void debugBuildingAssignments() {
        cout << "\n=== DEBUG BUILDING ASSIGNMENTS ===\n";
        cout << "Total attendants: " << endl;
        for (auto p : people) {
            if (p->role == "Attendant") {
                Attendant* att = static_cast<Attendant*>(p);
                cout << "  - " << att->name << " (" << att->personID << ") -> Building: '"
                    << att->assignedBuilding << "'" << endl;
            }
        }
        cout << "=== END DEBUG ===\n";
    }
    // ================= CONFLICT DETECTION FUNCTIONS =================
    
   
  
    // Assign Makeup Lab with Approve/Disapprove and schedule conflict check
    void assignMakeUpLabWithValidation() {
        cout << "List of requested makeup labs (unassigned):\n";
        vector<int> indices;
        for (size_t i = 0; i < makeups.size(); ++i) {
            if (makeups[i]->assignedBy.empty()) {
                cout << indices.size() + 1 << ". ID: " << makeups[i]->id
                    << ", Section: " << makeups[i]->sectionID
                    << ", Day: " << makeups[i]->day
                    << ", Requested By: " << makeups[i]->requestedBy
                    << ", Reason: " << makeups[i]->reason
                    << ", Start: " << makeups[i]->startTime
                    << ", End: " << makeups[i]->endTime << "\n";
                indices.push_back(static_cast<int>(i));
            }
        }

        if (indices.empty()) {
            cout << "No pending makeup lab requests.\n";
            return;
        }

        int sel;
        cout << "Select makeup lab to process: ";
        cin >> sel;

        if (sel < 1 || sel > static_cast<int>(indices.size())) {
            cout << "Invalid selection.\n";
            return;
        }

        MakeUpLab* m = makeups[indices[sel - 1]];

        // DEBUG: Check if section exists
        Section* sec = findSectionByIdCaseInsensitive(m->sectionID);
        if (!sec) {
            cout << "❌ SECTION NOT FOUND: '" << m->sectionID << "'" << endl;
            cout << "Available sections:" << endl;
            for (auto s : sections) {
                cout << "  - '" << s->sectionID << "'" << endl;
            }
            return;
        }

        cout << "Found section: " << sec->sectionID << " (from lab: " << sec->labID << ")" << endl;

        cout << "1 - Approve, 2 - Disapprove: ";
        int choice;
        cin >> choice;

        if (choice == 2) {
            m->assignedBy = "Disapproved";
            saveAll();
            cout << "❌ Makeup lab request disapproved.\n";
            return;
        }

        // ================= ENHANCED CONFLICT DETECTION FOR MAKEUP LAB =================
        string roomId = sec->room ? sec->room->roomID : "TBD";
        Instructor* instructor = sec->instructor;

        cout << "\n🔍 Checking for conflicts...\n";

        bool hasConflict = false;
        vector<string> conflictReasons;

        // First check for exact duplicates
        if (hasExactScheduleConflict(sec->sectionID, m->day, roomId, m->startTime, m->endTime)) {
            hasConflict = true;
            conflictReasons.push_back("EXACT DUPLICATE: This exact schedule already exists");
            cout << "✓ Exact duplicate check: ❌ CONFLICT" << endl;
        }
        else {
            cout << "✓ Exact duplicate check: ✅ OK" << endl;
        }

        // 1. Check SECTION conflicts
        bool sectionConflict = hasSectionTimeConflict(sec->sectionID, m->day, m->startTime, m->endTime, "");
        cout << "✓ Section conflict check: " << (sectionConflict ? "❌ CONFLICT" : "✅ OK") << endl;
        if (sectionConflict) {
            hasConflict = true;
            conflictReasons.push_back("Section " + sec->sectionID + " already has class on " + m->day + " at overlapping time");
        }

        // 2. Check ROOM conflicts
        bool roomConflict = hasRoomTimeConflict(roomId, m->day, m->startTime, m->endTime, "");
        cout << "✓ Room conflict check: " << (roomConflict ? "❌ CONFLICT" : "✅ OK") << endl;
        if (roomConflict) {
            hasConflict = true;
            conflictReasons.push_back("Room " + roomId + " already booked on " + m->day + " at overlapping time");
        }

        // 3. Check INSTRUCTOR conflicts
        if (instructor) {
            bool instructorConflict = hasInstructorTimeConflict(instructor->personID, m->day, m->startTime, m->endTime, "");
            cout << "✓ Instructor conflict check: " << (instructorConflict ? "❌ CONFLICT" : "✅ OK") << endl;
            if (instructorConflict) {
                hasConflict = true;
                conflictReasons.push_back("Instructor " + instructor->name + " already teaching on " + m->day + " at overlapping time");
            }
        }

        // Debug: Show what we're checking against
        cout << "📋 Checking against " << schedules.size() << " existing schedules:\n";
        for (auto s : schedules) {
            cout << "  - " << s->id << " | " << s->sectionID << " | " << s->day
                << " | " << s->roomID << " | " << s->startTime << "-" << s->endTime << endl;
        }

        if (hasConflict) {
            printError("❌ Multiple conflicts detected! Cannot approve makeup lab.");
            cout << "Conflict reasons:\n";
            for (const auto& reason : conflictReasons) {
                cout << "  • " << reason << "\n";
            }
            return;
        }

        // ================= APPROVE MAKEUP LAB =================
        string scheduleId = "SCH" + to_string(schedules.size() + 1);

        Schedule* s = new Schedule(scheduleId, sec->sectionID, m->day, roomId, m->startTime, m->endTime);

        if (instructor) {
            s->instructor = instructor;
            instructor->schedules.push_back(s);
        }

        schedules.push_back(s);
        m->assignedBy = "Approved";

        // Force rebuild of the entire schedule file
        rebuildScheduleXLS();
        saveAll();

        cout << "\n✅ Makeup lab approved successfully (No conflicts detected)!\n";
        cout << "New Schedule Created:\n";
        cout << "Schedule ID: " << s->id << endl;
        cout << "Section: " << s->sectionID << " (from lab: " << sec->labID << ")" << endl;
        cout << "Day: " << s->day << endl;
        cout << "Room: " << s->roomID << endl;
        cout << "Time: " << s->startTime << " - " << s->endTime << endl;
        if (s->instructor) {
            cout << "Instructor: " << s->instructor->name << endl;
        }

        cout << "📋 Total schedules now: " << schedules.size() << endl;
    }
    void completeSystemReset() {
        printWarning("⚠️  CRITICAL WARNING: COMPLETE SYSTEM RESET");
        setColor(BRIGHT_RED);
        cout << "╔══════════════════════════════════════════════════════════════╗" << endl;
        cout << "║                    SYSTEM RESET ALERT                       ║" << endl;
        cout << "╚══════════════════════════════════════════════════════════════╝" << endl;
        resetColor();

        cout << "This will PERMANENTLY DELETE:\n";
        cout << "❌ All Labs and Sections\n";
        cout << "❌ All Schedules and Timesheets\n";
        cout << "❌ All Makeup Lab Requests\n";
        cout << "❌ ALL USERS EXCEPT HOD\n";
        cout << "❌ All Excel Report Files\n\n";

        cout << "Type 'CONFIRM RESET' to proceed: ";
        string confirmation;
        cin.ignore();
        getline(cin, confirmation);

        if (confirmation != "CONFIRM RESET") {
            printInfo("Reset cancelled by user.");
            return;
        }

        // ================= STEP 1: CLEAR ALL DATA FROM MEMORY =================
        cout << "\n🔄 Clearing memory data...\n";

        for (auto l : labs) delete l;
        labs.clear();

        for (auto s : sections) delete s;
        sections.clear();

        for (auto s : schedules) delete s;
        schedules.clear();

        for (auto t : timesheets) delete t;
        timesheets.clear();

        for (auto m : makeups) delete m;
        makeups.clear();

        for (auto c : courses) delete c;
        courses.clear();

        // ================= STEP 2: DELETE ALL USERS EXCEPT HOD =================
        vector<Person*> remainingPeople;
        for (auto p : people) {
            if (p->role == "HOD") {
                remainingPeople.push_back(p);
            }
            else {
                delete p;
            }
        }
        people = remainingPeople;

        // ================= STEP 3: RESET ROOM ALLOCATIONS =================
        for (auto r : rooms) {
            r->isAllocated = false;
        }

        // ================= STEP 4: COMPLETELY DESTROY AND RECREATE EXCEL FILES =================
        cout << "\n🔄 Cleaning Excel files...\n";

        // Method 1: Try to delete files first
        int schedRemoveResult = remove(scheduleXLS.c_str());
        int timesheetRemoveResult = remove(timesheetXLS.c_str());

        // Method 2: Force recreate files with proper error checking
        ofstream schedFile(scheduleXLS, ios::out | ios::trunc);
        if (!schedFile.is_open()) {
            cout << "❌ ERROR: Could not open schedule file for cleaning!\n";
            cout << "File may be open in another program (Excel, etc.)\n";
        }
        else {
            schedFile << "ScheduleID,SectionID,LabName,InstructorName,Day,RoomID,Start,End\n";
            schedFile.close();
            cout << "✅ Schedule Excel file completely cleaned.\n";
        }

        ofstream timesheetFile(timesheetXLS, ios::out | ios::trunc);
        if (!timesheetFile.is_open()) {
            cout << "❌ ERROR: Could not open timesheet file for cleaning!\n";
            cout << "File may be open in another program (Excel, etc.)\n";
        }
        else {
            timesheetFile << "TimesheetID,SectionID,LabName,InstructorName,Date,Start,End,AttendantID\n";
            timesheetFile.close();
            cout << "✅ Timesheet Excel file completely cleaned.\n";
        }

        // ================= STEP 5: VERIFY CLEAN STATE =================
        cout << "\n🔍 Verifying clean state...\n";

        // Verify memory is clean
        bool memoryClean = (labs.empty() && sections.empty() && schedules.empty() &&
            timesheets.empty() && makeups.empty() && courses.empty());

        // Verify Excel files are clean (only headers)
        ifstream verifySched(scheduleXLS);
        int schedLineCount = 0;
        string line;
        while (getline(verifySched, line)) {
            if (!line.empty()) schedLineCount++;
        }
        verifySched.close();

        ifstream verifyTimesheet(timesheetXLS);
        int timesheetLineCount = 0;
        while (getline(verifyTimesheet, line)) {
            if (!line.empty()) timesheetLineCount++;
        }
        verifyTimesheet.close();

        bool excelClean = (schedLineCount == 1 && timesheetLineCount == 1);

        // ================= STEP 6: SAVE EMPTY STATE TO BINARY FILES =================
        saveAll();

        // ================= STEP 7: DISPLAY FINAL VERIFICATION =================
        printSuccess("╔══════════════════════════════════════════════════════════════╗");
        printSuccess("║                    RESET COMPLETE                           ║");
        printSuccess("╚══════════════════════════════════════════════════════════════╝");

        setColor(BRIGHT_GREEN);
        cout << "📊 FINAL VERIFICATION:\n";
        cout << "✅ Memory Data: " << (memoryClean ? "CLEAN" : "DIRTY") << "\n";
        cout << "✅ Schedule Excel: " << (schedLineCount == 1 ? "CLEAN" : "DIRTY")
            << " (" << schedLineCount << " lines)\n";
        cout << "✅ Timesheet Excel: " << (timesheetLineCount == 1 ? "CLEAN" : "DIRTY")
            << " (" << timesheetLineCount << " lines)\n";
        cout << "✅ HOD Accounts: " << people.size() << "\n";
        cout << "✅ Rooms Available: " << rooms.size() << "\n";
        resetColor();

        if (!memoryClean || !excelClean) {
            printError("⚠️  WARNING: Some data may not have been completely cleared!");
            cout << "Please check that Excel files are not open in another program.\n";
        }
        else {
            printSuccess("🎉 System reset completed successfully!");
        }
    }
    void displaySystemOverview() {
        printHeader("SYSTEM OVERVIEW");

        int hodCount = 0, aoCount = 0, instructorCount = 0, taCount = 0, attendantCount = 0;

        for (auto person : people) {
            if (person->role == "HOD") hodCount++;
            else if (person->role == "AcademicOfficer") aoCount++;
            else if (person->role == "Instructor") instructorCount++;
            else if (person->role == "TA") taCount++;
            else if (person->role == "Attendant") attendantCount++;
        }

        cout << "👑 HOD: " << hodCount << " (Department Head)\n";
        cout << "📋 Academic Officers: " << aoCount << "\n";
        cout << "👨‍🏫 Instructors: " << instructorCount << "\n";
        cout << "👥 TAs: " << taCount << "\n";
        cout << "👤 Attendants: " << attendantCount << "\n";
        cout << "🏫 Labs: " << labs.size() << "\n";
        cout << "📚 Sections: " << sections.size() << "\n";
        cout << "📅 Schedules: " << schedules.size() << "\n";
        cout << "⏰ Timesheets: " << timesheets.size() << "\n";
        cout << "🔧 Makeup Requests: " << makeups.size() << "\n";
    }
    // --------------- Menus ---------------
    void hodMenu(HOD* hod) {
        int c;
        do {
            printMenuTitle("HOD MENU - DEPARTMENT HEAD");
            setColor(BRIGHT_WHITE);
            cout << "1. VIEW SCHEDULE ENTRIES" << endl;
            cout << "2. VIEW TIMESHEET ENTRIES" << endl;
            cout << "3. ADD ACADEMIC OFFICER" << endl;
            cout << "4. DELETE ACADEMIC OFFICER" << endl;
            cout << "5. COMPLETE LAB SCHEDULE REPORT FOR ENTIRE WEEK" << endl;
            cout << "6. COMPLETE TIMESHEET REPORT FOR ENTIRE WEEK" << endl;
            cout << "7. TIMESHEET REPORT FOR PARTICULAR LAB" << endl;
            cout << "8. SYSTEM OVERVIEW" << endl;
            cout << "9. COMPLETE SYSTEM RESET" << endl;  // 👈 ADD THIS OPTION
            cout << "10. EXIT" << endl;
            resetColor();

            setColor(BRIGHT_CYAN);
            cout << "Choice: ";
            resetColor();

            cin >> c;
            switch (c) {
            case 1: viewSchedule(); break;
            case 2: viewTimesheet(); break;
            case 3: addAcademicOfficer(); break;
            case 4: deleteAcademicOfficer(); break;
            case 5: generateCompleteScheduleReport(); break;
            case 6: generateCompleteTimesheetReport(); break;
            case 7: generateLabTimesheetReport(); break;
            case 8: displaySystemOverview(); break;
            case 9: completeSystemReset(); break;  // 👈 CALL THE FUNCTION
            case 10: printInfo("Returning to role selection..."); break;
            default: printError("Invalid choice!"); break;
            }
        } while (c != 10);
    }

    void aoMenu() {
        int c;
        do {
            printMenuTitle("ACADEMIC OFFICER MENU");
            setColor(BRIGHT_WHITE);
            cout << "1. VIEW SCHEDULE" << endl;
            cout << "2. VIEW TIMESHEET" << endl;
            cout << "3. ADD TA AND ASSIGN SECTIONS" << endl;
            cout << "4. ADD ATTENDANT AND ASSIGN BUILDING" << endl;
            cout << "5. ASSIGN MAKEUP LAB" << endl;
            cout << "6. ADD SCHEDULE" << endl;
            cout << "7. ADD LAB WITH SECTIONS" << endl;
            cout << "8. ADD INSTRUCTOR AND ASSIGN SECTION" << endl;
            cout << "9. CLEAR ALL SCHEDULES" << endl;
            cout << "10.EXIT TO ROLE SELECTION" << endl;
            resetColor();

            setColor(BRIGHT_CYAN);
            cout << "Choice: ";
            resetColor();

            cin >> c;
            switch (c) {
            case 1: viewSchedule();; break;
            case 2: viewTimesheet(); break;
            case 3: addTAAndAssignSections(); break;
            case 4: addAttendantAndAssignBuilding(); break;
            case 5: assignMakeUpLabWithValidation(); break;
            case 6: addSchedule(); break;
            case 7: addLabWithSections(); break;
            case 8: addInstructorAndAssignSection(); break;
            case 9: clearAllSchedules(); break;
            case 10: printInfo("Returning to role selection..."); break;
            default: printError("Invalid choice!"); break;
            }
        } while (c != 10);
    }

    void instructorMenu(Instructor* inst) {
        int c;
        do {
            printMenuTitle("INSTRUCTOR MENU");
            setColor(BRIGHT_WHITE);
            cout << "1. REQUEST MAKEUP LAB" << endl;
            cout << "2. VIEW SCHEDULE" << endl;
            cout << "3. VIEW TIMESHEETS" << endl;
            cout << "4. EXIT TO ROLE SELECTION" << endl;
            resetColor();

            setColor(BRIGHT_CYAN);
            cout << "Choice: ";
            resetColor();

            cin >> c;
            switch (c) {
            case 1: requestMakeUpLab(inst); break;
            case 2: viewSchedule(); break;
            case 3: viewTimesheet(); break;
            case 4: printInfo("Returning to role selection..."); break;
            default: printError("Invalid choice!"); break;
            }
        } while (c != 4);
    }

    void attendantMenu(Attendant* attendant) {
        // Debug: Show what's actually loaded
        debugBuildingAssignments();

        // Show building assignment
        setColor(BRIGHT_CYAN);
        cout << "👤 " << attendant->name << " | 🏢 Building: "
            << (attendant->assignedBuilding.empty() ? "Not Assigned" : attendant->assignedBuilding) << endl;
        resetColor();
        int c;
        do {
            printMenuTitle("ATTENDANT MENU");
            setColor(BRIGHT_WHITE);
            cout << "1. VIEW SCHEDULE ENTRIES" << endl;
            cout << "2. VIEW TIMESHEET ENTRIES" << endl;
            cout << "3. ADD TIMESHEET" << endl;
            cout << "4. UPDATE TIMESHEET" << endl;
            cout << "5. CLEAR ALL TIMESHEETS" << endl;
            cout << "6. EXIT TO ROLE SELECTION" << endl;
            resetColor();

            setColor(BRIGHT_CYAN);
            cout << "Choice: ";
            resetColor();

            cin >> c;
            switch (c) {
            case 1: viewSchedule(); break;
            case 2: viewTimesheet(); break;
            case 3: addTimesheet(attendant); break;
            case 4: updateTimesheet(attendant); break;
            case 5: clearAllTimesheets(); break;
            case 6: printInfo("Returning to role selection..."); break;
            default: printError("Invalid choice!"); break;
            }
        } while (c != 6);
    }
    void TAMenu(TA* att) {
        int c;
        do {
            printMenuTitle("TA MENU");
            setColor(BRIGHT_WHITE);
            cout << "1. VIEW SCHEDULE ENTRIES" << endl;
            cout << "2. VIEW TIMESHEET ENTRIES" << endl;
            cout << "3. EXIT TO ROLE SELECTION" << endl;
            resetColor();

            setColor(BRIGHT_CYAN);
            cout << "Choice: ";
            resetColor();

            cin >> c;
            switch (c) {
            case 1: viewSchedule(); break;
            case 2: viewTimesheet(); break;
            case 3: printInfo("Returning to role selection..."); break;
            default: printError("Invalid choice!"); break;
            }
        } while (c != 3);
    }
    void debugInstructorAssignments(Instructor* instr) {
        cout << "\n=== DEBUG INSTRUCTOR ASSIGNMENTS ===\n";
        cout << "Instructor: " << instr->name << " (" << instr->personID << ")\n";
        cout << "Lab ID: " << instr->labID << "\n";
        cout << "assignedSections count: " << instr->assignedSections.size() << "\n";

        // Check all sections in the system
        cout << "Sections with this instructor (system-wide search):\n";
        int count = 0;
        for (auto lab : labs) {
            for (auto sec : lab->sections) {
                if (sec->instructor == instr) {
                    cout << "  - " << sec->sectionID << " (pointer match)\n";
                    count++;
                }
                else if (sec->instructorID == instr->personID) {
                    cout << "  - " << sec->sectionID << " (ID match)\n";
                    count++;
                }
            }
        }
        cout << "Total sections found: " << count << "\n";
    }

    // ---------------- Role Selection (main loop) ----------------
    void roleSelectionMenu() {
        while (true) {
            printMenuTitle("SELECT ROLE");
            setColor(BRIGHT_WHITE);
            cout << "1. HOD" << endl;
            cout << "2. ACADEMIC OFFICER" << endl;
            cout << "3. INSTRUCTOR" << endl;
            cout << "4. ATTENDANT" << endl;
            cout << "5. TA" << endl;
            cout << "6. EXIT PROGRAM" << endl;
            resetColor();

            setColor(BRIGHT_CYAN);
            cout << "Choice: ";
            resetColor();

            int r; cin >> r;
            if (r == 6) {
                printInfo("Exiting program...");
                break;
            }

            string roleName;
            if (r == 1) roleName = "HOD";
            else if (r == 2) roleName = "AcademicOfficer";
            else if (r == 3) roleName = "Instructor";
            else if (r == 4) roleName = "Attendant";
            else if (r == 5) roleName = "TA";
            else {
                printError("Invalid choice!");
                continue;
            }

            vector<Person*> rolePersons;
            for (auto p : people) if (p->role == roleName) rolePersons.push_back(p);
            if (rolePersons.empty()) {
                printError("No person with role " + roleName + " found.");
                continue;
            }

            printMenuTitle("SELECT PERSON");
            for (size_t i = 0; i < rolePersons.size(); i++) {
                setColor(BRIGHT_WHITE);
                cout << i + 1 << ". " << rolePersons[i]->name;
                setColor(GRAY);
                cout << " (" << rolePersons[i]->personID << ")" << endl;
            }
            resetColor();

            setColor(BRIGHT_CYAN);
            cout << "Choice: ";
            resetColor();

            int choice; cin >> choice;
            if (choice < 1 || choice >(int)rolePersons.size()) {
                printError("Invalid selection!");
                continue;
            }

            Person* selectedPerson = rolePersons[choice - 1];
            if (roleName == "HOD") hodMenu(static_cast<HOD*>(selectedPerson));
            else if (roleName == "AcademicOfficer") aoMenu();
            else if (roleName == "Instructor") {
                Instructor* inst = static_cast<Instructor*>(selectedPerson);
                setColor(BRIGHT_GREEN);
                cout << "👤 " << inst->name << " (" << inst->personID << ")" << endl;
                resetColor();

                // Show labs teaching
                vector<string> labNames;
                for (auto sec : inst->assignedSections) {
                    Lab* lab = findLabById(sec->labID);
                    if (lab && find(labNames.begin(), labNames.end(), lab->labName) == labNames.end()) {
                        labNames.push_back(lab->labName);
                    }
                }

                if (!labNames.empty()) {
                    setColor(BRIGHT_CYAN);
                    cout << "📚 LABS TEACHING: ";
                    for (size_t i = 0; i < labNames.size(); ++i) {
                        cout << labNames[i];
                        if (i < labNames.size() - 1) cout << ", ";
                    }
                    cout << endl;
                    resetColor();
                }
                instructorMenu(inst);
            }
            else if (roleName == "Attendant") attendantMenu(static_cast<Attendant*>(selectedPerson));
            else if (roleName == "TA") TAMenu(static_cast<TA*>(selectedPerson));
        }
    }
};
int main() {
    LabSystem sys;
    //remove("PEOPLE.DAT");
    //remove("ROOMS.DAT");
    //remove("SECTIONS.DAT");
    //remove("LABS.DAT");
    //remove("TIMESHEETS.DAT");
    // --- 1. HANDLE BUILDING/ROOM STRUCTURE ---
    if (sys.rooms.empty()) {
        setColor(BRIGHT_YELLOW);
        cout << "System data is empty. Initializing default Buildings and Rooms..." << endl;
        resetColor();
        initializeBuildingsOnly();
        initializeBuildingsAndRooms(sys.rooms);
        sys.saveRooms();
    }

    // --- 2. HANDLE SAMPLE USERS ---
    // In main() - when no users exist
    if (sys.people.empty()) {
        setColor(BRIGHT_YELLOW);
        cout << "╔══════════════════════════════════════════════════════════════╗" << endl;
        cout << "║                  INITIAL SYSTEM SETUP                       ║" << endl;
        cout << "╚══════════════════════════════════════════════════════════════╝" << endl;
        resetColor();

        string name, email;
        cout << "Creating Department Head (HOD) Account:\n";
        cout << "Enter HOD Name: ";
        getline(cin, name);

        bool validEmail = false;
        while (!validEmail) {
            cout << "Enter HOD Email: ";
            getline(cin, email);
            if (sys.isValidEmail(email)) {
                validEmail = true;
            }
            else {
                printError("Invalid email format! Please use name@domain.com");
            }
        }

        sys.people.push_back(new HOD("H1", name, email));
        sys.saveAll();

        printSuccess("✅ Department Head (HOD) account created successfully!");
        printInfo("💡 You can now login as HOD to add Academic Officers and manage the system.");
    }


    printHeader("LAB MANAGEMENT SYSTEM");
    setColor(BRIGHT_GREEN);
    cout << "System ready. Data auto-loaded from binary files." << endl;
    resetColor();
    
    sys.roleSelectionMenu();
    return 0;
}



//PROBLEM 1 -> WHEN I CLICK CLEAN SYSTEM IT DO NOT CLEAR THE EXCEL FILES
//PROBLEM 2 -> WHEN I ACCEPT THE MAKEUP LAB REQUEST IT DEOS NOT CHECK ANY CLASHES WITH ALREADY PRESENT SCHEDULE. ALSO F THE INSTRUCTOR IS TEACHING AT THAT TIME OF THAT DAY ELSEWHERE.
//PROBLEM 3 -> WHEN I ADD A NEW SCHEDULE OR TIMESHEET IT DOES NOT CHECK IF THERE'S ALREADY A SCHEDULE OR TIMESHEET PRESENT AT THE SAME TIME OF THE DAY IN THE SAME ROOM OF THE SAME BUILDING.
//             IF THE SCHEDULES OR TIMESHEETS ARE BEING ADDED AT SAME TIME BUT DAY IS DIFFERNT NO ISSUE.
//             IF THE SCHEDULES AND TIMESHEET ARE ADDED AT THE SAME TIME ON THE SAME DAY IN DIFFERENT ROOMS THEN IT IS ALSO NOT AN ISSUE.
//             IF THE SCHEDULES AND TIMESHEET ARE ADDED AT THE SAME TIME ON THE SAME DAY IN SAME ROOMSNOS OF DIFFERNT BUILDING THEN IT IS ALSO NOT AN ISSUE