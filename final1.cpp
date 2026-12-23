#include <bits/stdc++.h>
using namespace std;

struct Student
{
    int id;
    string name;
    string password;
    string department;
    string semester;
    string teachSkill;
    string learnSkill;
};

struct Note
{
    int noteId;
    int authorId;
    string authorName;
    string subjectOrSkill;
    string title;
    string content;
    string photoPath;
    string pdfPath;
};

vector<Student> students;
vector<Note> notes;
int nextId = 1;
int loggedInStudentIndex = -1;
string STUDENTS_FILE = "students.txt";
string NOTES_FILE = "notes.txt";

bool saveStudentsToFile();
bool loadStudentsFromFile();
bool saveNotesToFile();
bool loadNotesFromFile();

string toLowerCase(string str)
{
    for (int i = 0; i < (int)str.length(); i++)
    {
        str[i] = tolower((unsigned char)str[i]);
    }
    return str;
}

void clearInputBuffer()
{
    cin.ignore(1000, '\n');
}

bool isLoggedIn()
{
    if (loggedInStudentIndex < 0)
    {
        return false;
    }
    else if (loggedInStudentIndex >= (int)students.size())
    {
        return false;
    }
    else
    {
        return true;
    }
}

int findStudentIndexById(int id)
{
    for (int i = 0; i < (int)students.size(); i++)
    {
        if (students[i].id == id)
        {
            return i;
        }
    }
    return -1;
}

bool loginStudent()
{
    if (students.empty())
    {
        cout << "\nNo registered accounts found. Please register a student first.\n";
        return false;
    }

    cout << "\n========== Student Login ==========\n";

    const int maxAttempts = 3;
    for (int attempt = 1; attempt <= maxAttempts; attempt++)
    {
        int id;
        string password;

        cout << "Student ID: ";
        if (!(cin >> id))
        {
            cin.clear();
            clearInputBuffer();
            cout << "Invalid Student ID format.\n";
            continue;
        }
        clearInputBuffer();

        cout << "Password  : ";
        getline(cin, password);

        int idx = findStudentIndexById(id);
        if (idx != -1 && students[idx].password == password)
        {
            loggedInStudentIndex = idx;
            cout << "\nLogin successful. Welcome, " << students[idx].name << "!\n";
            return true;
        }

        int remaining = maxAttempts - attempt;
        cout << "Invalid Student ID or password.";
        if (remaining > 0)
        {
            cout << " Attempts remaining: " << remaining << "\n";
        }
        else
        {
            cout << "\n";
        }
    }

    cout << "\nLogin failed after " << maxAttempts << " attempts.\n";
    return false;
}

void logoutStudent()
{
    if (!isLoggedIn())
    {
        cout << "\nYou are not currently logged in.\n";
        return;
    }

    cout << "\nLogged out from account: " << students[loggedInStudentIndex].name << ".\n";
    loggedInStudentIndex = -1;
}

void viewCurrentProfile()
{
    if (!isLoggedIn())
    {
        cout << "\nPlease log in first to view your profile.\n";
        return;
    }

    cout << "\n========== My Profile ==========\n";
    cout << "Student ID     : " << students[loggedInStudentIndex].id << "\n";
    cout << "Name           : " << students[loggedInStudentIndex].name << "\n";
    cout << "Department     : " << students[loggedInStudentIndex].department << "\n";
    cout << "Semester       : " << students[loggedInStudentIndex].semester << "\n";
    cout << "Can Teach      : " << students[loggedInStudentIndex].teachSkill << "\n";
    cout << "Wants to Learn : " << students[loggedInStudentIndex].learnSkill << "\n";
    cout << "================================\n";
}

void registerStudent()
{
    Student s;

    cout << "\n===== Student Registration =====\n";

    cout << "Enter Student ID: ";
    if (!(cin >> s.id))
    {
        cin.clear();
        clearInputBuffer();
        cout << "Invalid Student ID.\n";
        return;
    }
    clearInputBuffer();

    cout << "Enter Name: ";
    getline(cin, s.name);

    if (findStudentIndexById(s.id) != -1)
    {
        cout << "A student with ID " << s.id << " is already registered.\n";
        return;
    }

    while (true)
    {
        string confirmPassword;
        cout << "Create Password: ";
        getline(cin, s.password);

        if (s.password.empty())
        {
            cout << "Password cannot be empty. Try again.\n";
        }
        else
        {
            cout << "Confirm Password: ";
            getline(cin, confirmPassword);

            if (s.password == confirmPassword)
            {
                break;
            }
            else
            {
                cout << "Passwords do not match. Try again.\n";
            }
        }
    }

    cout << "Enter Department: ";
    getline(cin, s.department);

    cout << "Enter Semester: ";
    getline(cin, s.semester);

    cout << "Skill you can teach: ";
    getline(cin, s.teachSkill);

    cout << "Skill you want to learn: ";
    getline(cin, s.learnSkill);

    students.push_back(s);
    loggedInStudentIndex = (int)students.size() - 1;

    saveStudentsToFile();

    cout << "\nStudent registered successfully! You are now logged in as " << s.name << ".\n";
}

void findMatches()
{
    if (students.size() < 2)
    {
        cout << "\nAt least two students are required for matching.\n";
        return;
    }

    bool found = false;

    cout << "\n========== Skill Matches ==========\n";

    for (size_t i = 0; i < students.size(); i++)
    {
        for (size_t j = i + 1; j < students.size(); j++)
        {
            string aTeach = toLowerCase(students[i].teachSkill);
            string aLearn = toLowerCase(students[i].learnSkill);

            string bTeach = toLowerCase(students[j].teachSkill);
            string bLearn = toLowerCase(students[j].learnSkill);

            if (aTeach == bLearn && bTeach == aLearn)
            {
                cout << "\nMatch Found!\n";

                cout << students[i].name
                     << " can teach " << students[i].teachSkill
                     << " to " << students[j].name << endl;

                cout << students[j].name
                     << " can teach " << students[j].teachSkill
                     << " to " << students[i].name << endl;

                cout << "---------------------------------\n";

                found = true;
            }
        }
    }

    if (!found)
    {
        cout << "\nNo mutual skill match found.\n";
    }
}

void searchSkill()
{
    string skill;

    clearInputBuffer();

    cout << "\nEnter skill you want to search: ";
    getline(cin, skill);

    skill = toLowerCase(skill);

    bool found = false;

    cout << "\nStudents who can teach " << skill << ":\n";

    for (size_t i = 0; i < students.size(); i++)
    {
        if (toLowerCase(students[i].teachSkill) == skill)
        {
            cout << "\nID         : " << students[i].id;
            cout << "\nName       : " << students[i].name;
            cout << "\nDepartment : " << students[i].department;
            cout << "\nSkill      : " << students[i].teachSkill;
            cout << "\n-----------------------------\n";

            found = true;
        }
    }

    if (!found)
    {
        cout << "\nNo student found with this skill.\n";
    }
}

void shareNote()
{
    if (!isLoggedIn())
    {
        cout << "\nPlease log in first to share a note.\n";
        if (!loginStudent())
        {
            return;
        }
    }

    Note n;
    n.noteId = nextId++;
    n.authorId = students[loggedInStudentIndex].id;
    n.authorName = students[loggedInStudentIndex].name;

    cout << "\n===== Share a Note =====\n";
    cout << "Posting as: " << n.authorName << "\n";

    cout << "Enter Subject / Skill Topic: ";
    getline(cin, n.subjectOrSkill);

    cout << "Enter Note Title: ";
    getline(cin, n.title);

    cout << "Enter Note Content / Summary(In 1 line): ";
    getline(cin, n.content);

    cout << "\nNote: Upload your photo or PDF to Google Drive (or another cloud platform) first.\n";
    cout << "\nThen paste the shareable link/path here.\n";

    string choice;
    cout << "Do you want to attach a photo, pdf, both, or none? (photo/pdf/both/none): ";
    cout << "\nEnter Choice: ";
    getline(cin, choice);
    choice = toLowerCase(choice);

    n.photoPath = "";
    n.pdfPath = "";

    if (choice == "photo" || choice == "both")
    {
        cout << "Enter Photo Path: ";
        getline(cin, n.photoPath);
    }

    if (choice == "pdf" || choice == "both")
    {
        cout << "Enter PDF Path: ";
        getline(cin, n.pdfPath);
    }

    notes.push_back(n);

    saveNotesToFile();

    cout << "\nNote shared successfully! (Note ID: " << n.noteId << ")\n";
    if (!n.photoPath.empty())
    {
        cout << "Photo attached: " << n.photoPath << "\n";
    }
    if (!n.pdfPath.empty())
    {
        cout << "PDF attached: " << n.pdfPath << "\n";
    }
}

void showNotesIndex()
{
    if (notes.empty())
    {
        cout << "\nNo notes available yet.\n";
        return;
    }

    cout << "\n===== Notes Index =====\n";
    for (size_t i = 0; i < notes.size(); i++)
    {
        Note n = notes[i];
        cout << "ID: " << n.noteId
             << " | Title: " << n.title
             << " | Author: " << n.authorName << "\n";
    }
}

void printNoteDetails(Note n)
{
    cout << "\nNote ID                    : " << n.noteId;
    cout << "\nShared By                  : " << n.authorName;
    cout << "\nAuthor ID(Student ID)      : " << n.authorId;
    cout << "\nSubject/Skill              : " << n.subjectOrSkill;
    cout << "\nTitle                      : " << n.title;
    cout << "\nSummary                    : " << n.content;
    if (!n.photoPath.empty())
    {
        cout << "\nPhoto Path     : " << n.photoPath;
    }
    if (!n.pdfPath.empty())
    {
        cout << "\nPDF Path       : " << n.pdfPath;
    }
    if (n.photoPath.empty() && n.pdfPath.empty())
    {
        cout << "\nAttachments    : None";
    }
    cout << "\n----------------------------------\n";
}

void viewNotes()
{
    if (notes.empty())
    {
        cout << "\nNo notes shared yet.\n";
        return;
    }

    showNotesIndex();

    cout << "\n========== Shared Notes ==========\n";

    for (size_t i = 0; i < notes.size(); ++i)
    {
        printNoteDetails(notes[i]);
    }
}

void searchNoteById()
{
    if (notes.empty())
    {
        cout << "\nNo notes available to search.\n";
        return;
    }

    showNotesIndex();

    int targetId;
    cout << "\nEnter Note ID to search: ";
    if (!(cin >> targetId))
    {
        cin.clear();
        clearInputBuffer();
        cout << "\nInvalid Note ID input.\n";
        return;
    }

    for (size_t i = 0; i < notes.size(); ++i)
    {
        if (notes[i].noteId == targetId)
        {
            cout << "\n========== Note Found ==========\n";
            printNoteDetails(notes[i]);
            return;
        }
    }

    cout << "\nNo note found with Note ID " << targetId << ".\n";
}

bool saveStudentsToFile()
{
    ofstream out(STUDENTS_FILE);
    if (!out.is_open())
    {
        return false;
    }

    out << students.size() << '\n';
    for (int i = 0; i < (int)students.size(); i++)
    {
        out << students[i].id << '\n';
        out << students[i].name << '\n';
        out << students[i].password << '\n';
        out << students[i].department << '\n';
        out << students[i].semester << '\n';
        out << students[i].teachSkill << '\n';
        out << students[i].learnSkill << '\n';
    }
    return true;
}

bool loadStudentsFromFile()
{
    ifstream in(STUDENTS_FILE);
    if (!in.is_open())
    {
        return false;
    }

    students.clear();
    loggedInStudentIndex = -1;
    int count = 0;
    if (!(in >> count))
    {
        return false;
    }
    in.ignore(1000, '\n');

    for (int i = 0; i < count; i++)
    {
        Student s;
        string idLine;
        if (!getline(in, idLine))
        {
            break;
        }
        s.id = stoi(idLine);

        if (!getline(in, s.name) ||
            !getline(in, s.password) ||
            !getline(in, s.department) ||
            !getline(in, s.semester) ||
            !getline(in, s.teachSkill) ||
            !getline(in, s.learnSkill))
        {
            break;
        }

        students.push_back(s);
    }
    return true;
}

bool saveNotesToFile()
{
    ofstream out(NOTES_FILE);
    if (!out.is_open())
    {
        return false;
    }

    out << notes.size() << '\n';
    for (int i = 0; i < (int)notes.size(); i++)
    {
        out << notes[i].noteId << '\n';
        out << notes[i].authorId << '\n';
        out << notes[i].authorName << '\n';
        out << notes[i].subjectOrSkill << '\n';
        out << notes[i].title << '\n';
        out << notes[i].content << '\n';
        out << notes[i].photoPath << '\n';
        out << notes[i].pdfPath << '\n';
    }
    return true;
}

bool loadNotesFromFile()
{
    ifstream in(NOTES_FILE);
    if (!in.is_open())
    {
        return false;
    }

    notes.clear();
    nextId = 1;

    int count = 0;
    if (!(in >> count))
    {
        return false;
    }
    in.ignore(1000, '\n');

    for (int i = 0; i < count; i++)
    {
        Note n;
        string idLine, authorIdLine;
        if (!getline(in, idLine) || !getline(in, authorIdLine))
        {
            break;
        }
        n.noteId = stoi(idLine);
        n.authorId = stoi(authorIdLine);

        if (!getline(in, n.authorName) ||
            !getline(in, n.subjectOrSkill) ||
            !getline(in, n.title) ||
            !getline(in, n.content) ||
            !getline(in, n.photoPath) ||
            !getline(in, n.pdfPath))
        {
            break;
        }

        notes.push_back(n);

        if (n.noteId >= nextId)
        {
            nextId = n.noteId + 1;
        }
    }
    return true;
}

int main()
{
    int choice;

    loadStudentsFromFile();
    loadNotesFromFile();

    cout << "=====================================\n";
    cout << "     STUDENT SKILL EXCHANGE SYSTEM\n";
    cout << "=====================================\n";

    do
    {
        cout << "\n========== MAIN MENU ==========\n";
        if (isLoggedIn())
        {
            cout << "Status: Logged in as " << students[loggedInStudentIndex].name
                 << " (ID: " << students[loggedInStudentIndex].id << ")\n";
        }
        else
        {
            cout << "Status: Guest (Not logged in)\n";
        }
        cout << "-------------------------------\n";
        cout << "1. Login\n";
        cout << "2. Register Student\n";
        cout << "3. Search Skill\n";
        cout << "4. Find Skill Match\n";
        cout << "5. Share Note\n";
        cout << "6. View All Shared Notes\n";
        cout << "7. Search Note by ID\n";
        cout << "8. My Profile\n";
        cout << "9. Logout\n";
        cout << "10. Exit\n";

        cout << "\nEnter your choice: ";
        if (!(cin >> choice))
        {
            cin.clear();
            clearInputBuffer();
            cout << "\nInvalid input! Please enter a number.\n";
            choice = 0;
            continue;
        }
        clearInputBuffer();

        switch (choice)
        {
        case 1:
            loginStudent();
            break;

        case 2:
            registerStudent();
            break;

        case 3:
            searchSkill();
            break;

        case 4:
            findMatches();
            break;

        case 5:
            shareNote();
            break;

        case 6:
            viewNotes();
            break;

        case 7:
            searchNoteById();
            break;

        case 8:
            viewCurrentProfile();
            break;

        case 9:
            logoutStudent();
            break;

        case 10:
            saveStudentsToFile();
            saveNotesToFile();
            cout << "\nThank you for using Skill Exchange System!\n";
            break;

        default:
            cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 10);

    return 0;
}