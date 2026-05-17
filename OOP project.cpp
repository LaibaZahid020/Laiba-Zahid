#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
#include <fstream>
#include <sstream>
using namespace std;

// UNIVERSITY MANAGEMENT SYSTEM
/* ─────────── Forward declarations ─────────── */
class Subject;
class Degree;
class Admission;
class Admin;
class College; 

/* ─────────── Abstract base class ─────────── */
class Person {
public:
    virtual void displayStudentInfo() const = 0 ;
};
class College
{
    std::vector<Degree> degrees;
public:
    static int totaladmissions;
    void AddDegree(Degree& degree);   // body comes later
};
int College::totaladmissions = 0;
/* ─────────── Subject ─────────── */
class Subject {
    string subject_name;
    int    subject_code;
    int    credit_hours;
    int    subject_marks;
    int    obtained_marks;

public:
    Subject() : subject_name(""), subject_code(0), credit_hours(0),
                subject_marks(0), obtained_marks(0) {}

    Subject(string name, int code, int hours,
            int marks, int obtained)
        : subject_name(name), subject_code(code), credit_hours(hours),
          subject_marks(marks), obtained_marks(obtained) {}

    /* setters */
    void setSubjectName (string name)  { subject_name  = name;  }
    void setSubjectCode (int code)     { subject_code  = code;  }
    void setCreditHours (int hours)    { credit_hours  = hours; }
    void setSubjectMarks(int marks)    { subject_marks = marks; }
    void setObtainedMarks(int marks)   { obtained_marks = marks; }

    /* getters */
    string getSubjectName () const { return subject_name;  }
    int    getSubjectCode () const { return subject_code;  }
    int    getCreditHours () const { return credit_hours;  }
    int    getSubjectMarks() const { return subject_marks; }
    int    getObtainedMarks() const { return obtained_marks; }
};

/* pretty‑print a Subject */
ostream& operator<<(ostream& out, const Subject& s) {
    out << "Name: "         << s.getSubjectName ()
        << ", Code: "       << s.getSubjectCode ()
        << ", Credit Hours: " << s.getCreditHours ()
        << ", Total Marks: "  << s.getSubjectMarks ()
        << ", Obtained Marks: " << s.getObtainedMarks ();
    return out;
}

/* ─────────── Student ─────────── */
class Student : public Person 
{
    string CNIC;
    string name;
    string studentID;
    string department;
    double CGPA;
    int    age;
    vector<Subject> subjects;

public:
    Student() {}

    Student(string n, string id, string dept,
            double cgpa, int a, string cnic)
        : CNIC(cnic), name(n), studentID(id),
          department(dept), CGPA(cgpa), age(a) {
        College::totaladmissions++;
    }

    /* setters */
    void setCNIC      (string cnic) { CNIC       = cnic; }
    void setName      (string n)    { name       = n;    }
    void setStudentID (string id)   { studentID  = id;   }
    void setDepartment(string dept) { department = dept; }
    void setCGPA      (double cgpa) { CGPA       = cgpa; }
    void setAge       (int a)       { age        = a;    }
    void setSubjects  (const vector<Subject>& subs) { subjects = subs; }

    /* getters */
    string getCNIC      () const { return CNIC;       }
    string getName      () const { return name;       }
    string getStudentID () const { return studentID;  }
    string getDepartment() const { return department; }
    double getCGPA      () const { return CGPA;       }
    int    getAge       () const { return age;        }

    /* CGPA calculator */
    float calculateCGPA() {
        float weighted = 0.0f;
        int   credits  = 0;
        for (const Subject& sub : subjects) {
            float subjectMarks = static_cast<float>(sub.getObtainedMarks())/ sub.getSubjectMarks();
            weighted += subjectMarks * sub.getCreditHours();
            credits  += sub.getCreditHours();
        }
        if (credits == 0) return 0.0f;
        CGPA = static_cast<float>(weighted / credits);
        return static_cast<float>(CGPA*4.0f);
    }

    /* Person interface */
    void displayStudentInfo() const override {
        cout << "Name: "       << name       << '\n'
             << "Age: "        << age        << '\n'
             << "Student ID: " << studentID  << '\n'
             << "Department: " << department << '\n'
             << "CGPA: "       << CGPA       << '\n'
             << "CNIC: "       << CNIC       << '\n';
    }
    void setSubjects(int n)
    {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // clear leftover '\n'
                for (int i=0; i<n; i++) {
                    string sn;
                    int tm, om, sc, ch;
                    cout<<"Enter the Name of Subject\n";
                    cin.ignore();
                    getline(cin , sn);
                    cout<<"Enter Subject Code\n";
                    cin>>sc;
                    cout<<"Enter total Credit Hours for the Subject\n";
                    cin>>ch;
                    cout<<"Enter Total Marks of the Subject\n";
                    cin>>tm;
                    cout<<"Enter The marks Obtained\n";
                    cin>>om;
                    Subject sub(sn, sc, ch, tm, om);
                    subjects.push_back(sub);
                }
    }
    string serialize() const 
    {
    stringstream out;

    out << "--- STUDENT INFO ---\n";
    out << "Name: "       << name       << '\n';
    out << "Age: "        << age        << '\n';
    out << "Student ID: " << studentID  << '\n';
    out << "Department: " << department << '\n';
    out << "CGPA: "       << fixed << setprecision(2) << CGPA << '\n';
    out << "CNIC: "       << CNIC <<endl;
    out << "----------------------\n";

    return out.str();
    }
};

/*----Degree class----*/
class Degree {
    string degreeName;
    int    degreeCode;
    int    duration;
    int    totalSeats;
    int    reservedSeats;
    float  meritCriteria;
    vector<string> Subjects;
    vector<Admission> AdmittedStudents;
    Student s;

public:
    static int totaldegrees;
    Degree() : degreeName("Unknown"), degreeCode(0), duration(0),
               totalSeats(0), reservedSeats(0), meritCriteria(0.0f) {
                Degree::totaldegrees++;
                }

    Degree(string name, int code, int dur,
           int seats, int res, float merit)
        : degreeName(name), degreeCode(code), duration(dur),
          totalSeats(seats), reservedSeats(res), meritCriteria(merit) {
            Degree::totaldegrees++;
          }

    Degree(string name) : degreeName(name), degreeCode(0), duration(0),
                          totalSeats(0), reservedSeats(0), meritCriteria(0.0f) {}

    /* setters */
    void setDegreeName (string n)  { degreeName  = n;  }
    void setDegreeCode (int c)     { degreeCode  = c;  }
    void setDuration   (int d)     { duration    = d;  }
    void setTotalSeats (int t)     { totalSeats  = t;  }
    void setReservedSeats(int r)   { reservedSeats = r;}
    void setMeritCriteria(float m) { meritCriteria = m;}

    void setSubjects(int n)
    {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // clear leftover '\n'
        for (int i = 0; i < n; ++i)
        {
            std::string name;
            std::cout << "Enter the subject name:\n";
            std::getline(std::cin, name);
            Subjects.push_back(name);          // store the string
        }
    }

    /* getters */
    string getDegreeName () const { return degreeName; }
    int    getDegreeCode () const { return degreeCode; }
    int    getDuration   () const { return duration;   }
    int    getTotalSeats () const { return totalSeats; }
    int    getReservedSeats() const { return reservedSeats; }
    float  getMeritCriteria() const { return meritCriteria; }
    const vector<string>& getSubjects() const { return Subjects; }

    /* display helper */
    void display() const {
        cout << "Degree Name: "  << degreeName   << '\n'
             << "Degree Code: "  << degreeCode   << '\n'
             << "Duration: "     << duration     << " years\n"
             << "Total Seats: "  << totalSeats   << '\n'
             << "Reserved Seats: " << reservedSeats << '\n'
             << "Merit Criteria: " << meritCriteria << '\n';
    }

    void addAdmitted(const Admission& adm) {   
        AdmittedStudents.push_back(adm);
    }

    void addSubject(const string& s)      
    {
        Subjects.push_back(s);                 
    }
    void printAdmittedStudents() const;

};

int Degree::totaldegrees = 0;

/*----Admission Class----*/
class Admission {
    int    totalMatric, totalInter;
    int    gotMatric, gotInter;
    int    entryMarks, totalEntry;
    string admissionDate;
    string entryID;
    Degree* program;
    Student* student;
    bool   isAdmitted=false;
    float  merit;
    string Candidatename;
    string Degree;
    vector<Admission> newlyAdmittedStudents;

public:
    Admission() : totalMatric(0), totalInter(0), gotMatric(0), gotInter(0),
                entryMarks(0), 
                  isAdmitted(false), merit(0.0f) {}
    Admission(string n, string d, bool admit, float m) {
        Candidatename=n;
        Degree=d;
        merit=m;
        isAdmitted=admit;
    }
    /* simple setters/getters */
    void setStudent(Student* s) { student = s; }
    // void setProgram(Degree* p)  { program = p; }
    void setDegree(string d) {Degree=d; }
    void setCandidateName(string n ) {Candidatename =n;}
    bool  getIsAdmitted() const { return isAdmitted; }
    Student* getStudent() const { return student; }
    string getCandidateName() {return Candidatename;}
    string getDegree() {return Degree;}
    void setStudents (const vector<Admission>& v) { newlyAdmittedStudents = v; }

    /* merit calc */
    float meritCalculation(int tMat, int tInt, int maxE, int mMat, int mInt, int eMarks ) {
        totalMatric = tMat; 
        totalInter = tInt;
        gotMatric = mMat; 
        gotInter = mInt; 
        entryMarks = eMarks;
        totalEntry=maxE;
        if (totalMatric == 0 || totalInter == 0) return 0.0f;

        merit = (static_cast<float>(gotMatric)/totalMatric)*20 + (static_cast<float>(gotInter)/totalInter)*30 +(static_cast<float>(entryMarks)/totalEntry)*50;
        return merit;
    }

    float getMerit()
    {
        return merit;
    }
    
    /* admit routine */
    void admit(string s, string d, const string& testID, vector<Admission>& Admissionlist) {
        setCandidateName(s); 
        setDegree(d); 
        entryID = testID;

        float criteria;
        cout<<"What is the Merit Criteria for this Degree?\n";
        cin>>criteria;
        isAdmitted = merit >= criteria;   
            if (isAdmitted) {
            cout << getCandidateName() << " has been admitted to the University for our "<< getDegree() << " Degree Program." << endl;
            College::totaladmissions++;
            Admissionlist.push_back(*this);
            // Student s(Candidatename, Degree);
            // newlyAdmittedStudents.push_back(s);
        } else {
            cout << getCandidateName() << " We are really sorry to inform that we do not have a seat for you in our"<< getDegree()<<" Degree program.\n";
            cout<<"We wish you best of luck for your future endeavors.\n";
        }
    }
        static void admitMeritList(vector<Admission>& list)         
    {
        // 1. Sort descending on the merit / CGPA field
        sort(list.begin(),list.end(), [](Admission& a,Admission& b)
                {
                    return a.getMerit() > b.getMerit();  
                });

        // 2. Pretty‑print it
        cout << "\n   ---- Merit List ----\n"
                << "Rank | " << left << setw(20) << "Name"
                << " | Merit\n"
                << "------------------------------------------\n";

        int rank = 1;
        for (auto& st : list)
        {
            cout << right << rank++ << " | "
                    << left  << setw(20) << st.getCandidateName() << " | "
                    << fixed << setprecision(2) << st.getMerit() << '\n';
        }
    }
};

void Degree::printAdmittedStudents() const {
    if (AdmittedStudents.empty()) {
        cout << "No students admitted yet.\n";
        return;
    }
    cout << "Admitted students for " << degreeName << ":\n";
    for (const Admission& a : AdmittedStudents)
        if (a.getStudent()) cout << " - " << a.getStudent()->getName() << '\n';
}

/* ─────────── Admin (file I/O helpers) ─────────── */
class Admin {
    fstream StudentFile, DegreeFile;

public:
    /* student file helpers */
    void saveStudentFile(const vector<Student>& students) {
        StudentFile.open("Studentfile.txt", ios::out);

        for (const Student& s : students) {
            StudentFile << "--- STUDENT INFO ---\n";
            StudentFile << "Name: "       << s.getName()       << endl;
            StudentFile << "Age: "        << s.getAge()        << endl;
            StudentFile << "Student ID: " << s.getStudentID()  << endl;
            StudentFile << "Department: " << s.getDepartment() << endl;
            StudentFile << "CGPA: "       << s.getCGPA()       << '\n';
            StudentFile << "CNIC: "       << s.getCNIC()       << endl;
        }
        StudentFile<<"----------------------\n";
        StudentFile<<"Total Students: "<<College::totaladmissions<<endl;
        StudentFile.close();
    }
    void appendStudentFile(const Student& s) {
        StudentFile.open("Studentfile.txt", ios::app);
            StudentFile << "--- STUDENT INFO ---\n";
            StudentFile << "Name: "       << s.getName()       << endl;
            StudentFile << "Age: "        << s.getAge()        << endl;
            StudentFile << "Student ID: " << s.getStudentID()  << endl;
            StudentFile << "Department: " << s.getDepartment() << endl;
            StudentFile << "CGPA: "       << s.getCGPA()       << '\n';
            StudentFile << "CNIC: "       << s.getCNIC()       << endl;
            //StudentFile<<" Total Admissions: "<<College::totaladmissions<<endl; //removed ++
        StudentFile.close();
    }
    void loadStudentFile() {
        StudentFile.open("Studentfile.txt", ios::in);
        string line; while (getline(StudentFile, line)) cout << line << '\n';
        if(College::totaladmissions==0)
        {
            cout<<"No student data available.\n\n";
        }
        StudentFile.close();
    }

    /* degree file helpers */
void saveDegreeFile(const vector<Degree>& v) {
    DegreeFile.open("Degreefile.txt", ios::out);

    for (const Degree& d : v) {
        DegreeFile << "--- DEGREE INFO ---\n";
        DegreeFile << "Degree Name: "     << d.getDegreeName()     << endl;
        DegreeFile << "Degree Code: "     << d.getDegreeCode()     << endl;
        DegreeFile << "Duration: "        << d.getDuration()       << endl;
        DegreeFile << "Total Seats: "     << d.getTotalSeats()     << endl;
        DegreeFile << "Reserved Seats: "  << d.getReservedSeats()  << endl;
        DegreeFile << "Merit Criteria: "  << d.getMeritCriteria()  << endl;
        const vector<string>& subjects = d.getSubjects();
        for (const string& name : d.getSubjects()) {
        DegreeFile << "Subject: " << name << '\n';
}
    }
    DegreeFile.close();
    }

    //append degree
    void appendDegreeFile(const Degree& d) {
        DegreeFile.open("Degreefile.txt", ios::app);
        DegreeFile << "--- DEGREE INFO ---\n";
        DegreeFile << "Degree Name: "     << d.getDegreeName()     << endl;
        DegreeFile << "Degree Code: "     << d.getDegreeCode()     << endl;
        DegreeFile << "Duration: "        << d.getDuration()       << endl;
        DegreeFile << "Total Seats: "     << d.getTotalSeats()     << endl;
        DegreeFile << "Reserved Seats: "  << d.getReservedSeats()  << endl;
        DegreeFile << "Merit Criteria: "  << d.getMeritCriteria()  << endl;
        const vector<string>& subs = d.getSubjects();
        for (const string& name : subs)
        DegreeFile << "Subject: " << name << '\n';
        DegreeFile.close();
    }

    //load degree
    void loadDegreeFile() {
        DegreeFile.open("Degreefile.txt", ios::in);
        string line; while (getline(DegreeFile, line)) cout << line << '\n';
        if(Degree::totaldegrees == 0)
        {
            cout<<"No data for Degrees available."<<endl<<endl;
        }
        DegreeFile.close();
    }

    /* generic student search */
    //with name
void searchStudent(const vector<Student>& students, const string &name)
{
    cout<<"Searching by Student name...\n";
    bool found=false;
    for(Student s: students)
    {
        if(name==s.getName()) 
        {
            cout<<"Student with name: "<<name<<" found! "<<endl;
            s.displayStudentInfo();
            found= true;
            break;
        }
    }
        if(!found)
        cout<<"Student with name "<<name<<" not found!"<<endl;
}
//WITH CNIC
    void searchStudent(const vector <Student>& students, const char* cnic)
    {  
        cout<<"Searching by Student CNIC...\n";
        bool flag= false;
        string str = cnic;  // implicit constructor call
        for(Student s: students)
        {
            if(str==s.getCNIC())
            {
                cout<<"Student with CNIC: "<<str<<" found! "<<endl;
                s.displayStudentInfo();
                flag=true;
                break;
            }
        }
            if(!flag)
            {
            cout<<"Student with CNIC "<<str<<" not found! "<<endl;
            }
    }

//WITH ID
void searchStudent(const vector <Student>& students, const string& idn, int)
{  
    cout<<"Searching by Student ID...\n";
    bool flag= false;
   // string s_id = to_string(idn);
    for(Student s: students)
    {
        if(idn==s.getStudentID())
        {
            cout<<"Student with ID: "<<idn<<" found! "<<endl;
            s.displayStudentInfo();
            flag=true;
            break;
        }
    }
        if(!flag)
        {
        cout<<"Student with ID "<<idn<<" not found! "<<endl;
        }
}

//TO TRIM EXTRA SPACES
    string trim(const string& s)
    {
        size_t a = 0, b = s.size();
        while (a < b && isspace((unsigned char)s[a])) ++a;
        while (b > a && isspace((unsigned char)s[b - 1])) --b;
        return s.substr(a, b - a);
    }

vector<Student> readStudentsFromFile()
{
    vector<Student> list;
    ifstream file("Studentfile.txt");
    if (!file) {
        cout << "Studentfile.txt could not be opened\n";
        return list;
    }

    Student cur;                 // object we’re filling
    string  line;
    bool    collecting = false;  // true while inside a student block

    while (getline(file, line))
    {
        line = trim(line);
        if (line.empty()) continue;

        /* 1) Start of a block */
        if (line.find("STUDENT INFO") != string::npos) {
            if (!cur.getName().empty())            // flush previous
                list.push_back(cur);
            cur = Student();                       // reset
            collecting = true;
            continue;
        }

        /* 2) End‑of‑block: dashed line */
        if (line.front() == '-' && collecting) {
            if (!cur.getName().empty())            // push current
                list.push_back(cur);
            collecting = false;
            continue;
        }

        /* 3) Skip anything outside a block (e.g. "Total Students: 1") */
        if (!collecting) continue;

        /* 4) Parse  label : value  */
        size_t colon = line.find(':');
        if (colon == string::npos) continue;       // malformed

        string label = trim(line.substr(0, colon));
        string value = trim(line.substr(colon + 1));

        if      (label == "Name")        cur.setName(value);
        else if (label == "Age")         cur.setAge(stoi(value));
        else if (label == "Student ID")  cur.setStudentID(value);
        else if (label == "Department")  cur.setDepartment(value);
        else if (label == "CGPA")        cur.setCGPA(stod(value));
        else if (label == "CNIC")        cur.setCNIC(value);
        // CNIC or other labels can be added the same way
    }

    /* 5) Push last block if file ended without a dashed line */
    if (collecting && !cur.getName().empty())
        list.push_back(cur);

    return list;
}

//SAVE
void saveAdmittedStudentToFile( Admission& a)
{
    ofstream file("AdmittedStudents.txt", ios::app);
    if (!file) return;

    file << "--- ADMISSION INFO ---\n";
    file << "Name: "   << a.getCandidateName() << '\n';
    file << "Degree: " << a.getDegree()        << '\n';
    file << "Merit: "  << a.getMerit()         << '\n';
}

vector<Admission> readAdmittedStudentsFromFile() {
    vector<Admission> list;
    ifstream file("AdmittedStudents.txt");
    if (!file) {
        cout << "File not found.\n";
        return list;
    }

    string line, name, degree;
    float merit = 0;
    while (getline(file, line)) {
        if (line.find("Name:") == 0) {
            name = line.substr(6);
        } else if (line.find("Degree:") == 0) {
            degree = line.substr(8);
        } else if (line.find("Merit:") == 0) {
            merit = stof(line.substr(7));
            list.push_back(Admission(name, degree, true, merit));
        }
    }
    return list;
}
    bool deleteStudent(vector<Student>& students,
                          const string& id,
                          const string& file = "Studentfile.txt")
{
    auto old = students.size();
    students.erase(remove_if(students.begin(), students.end(),
                [&](const Student& s){ return s.getStudentID()==id; }),
                students.end());

    if (students.size() == old) {
        cout << "ID not found.\n";
        return false;
    }

    /* rewrite file */
    ofstream out(file, ios::trunc);
    for (const auto& st : students) out << st.serialize();  // your own format
    cout << "Student deleted \n";
    return true;
}
};

/*----MERIT LIST----*/
class MeritList {
    vector<Student> students;
    int   meritListId;
    int   seats;
    float meritCutoff;
    string degreeName;
    Student s;

public:
    MeritList() : meritListId(0), seats(0), meritCutoff(0.0f) {}

    MeritList(const vector<Student>& list, int id, int s, float cutoff, const string& degName)
        : students(list),
          meritListId(id),
          seats(s),
          meritCutoff(cutoff),
          degreeName(degName) {}

    /* setters */
    void setStudents (const vector<Student>& v) { students = v; }
    void setSeats    (int s)    { seats = s; }
    void setCutoff   (float c)  { meritCutoff = c; }

    /* simple CGPA‑based merit */
    static bool cmpCGPA(const Student& a, const Student& b)
    { return a.getCGPA() > b.getCGPA(); }


    //GENERATE MERIT LIST
    void generateMeritList() {
        sort(students.begin(), students.end(), cmpCGPA);
        if (seats && students.size() > size_t(seats))
            students.resize(seats);          // keep only top N
    }

    //DISPLAY MERIT LIST
    void displayMeritList() const {          // ← const because we just read
        cout << "\n---- Merit List (" << s.getDepartment() << ") ----\n";
        cout << "Rank | Name                 | CGPA\n";
        cout << "-------------------------------------\n";
        for (size_t i = 0; i < students.size(); ++i) {
            cout << setw(4)  << i + 1 << " | "
                 << setw(20) << left << students[i].getName().substr(0,20)
                 << " | " << students[i].getCGPA() << '\n';
        }
    }

    /* optional: write to file directly */
    void saveToFile(const string& filename = "MeritList.txt") const {
        ofstream out(filename, ios::out);
        if (!out) { cout << "Cannot open " << filename << '\n'; return; }

        out << "Merit List (" << degreeName << ")\n";
        out << "-------------------------------------\n";
        for (size_t i = 0; i < students.size(); ++i)
            out << i + 1 << ". "
                << students[i].getName()
                << "  CGPA: " << students[i].getCGPA() << '\n';
    }
};

/* ─────────── main test driver (menu) ─────────── */
int main() {
    int choice;
    string admin_name, ps="helloiamtheadmin",enterps;
    Admin admin;
    MeritList List;
    College::totaladmissions = 0;
    vector<Student> students;
    vector<Admission> newStudents;
    vector<Degree>  degrees;
    vector<Subject> subjects;

    //TO CLEAR FILES AFTER EVERY RUN
    ofstream clear1("Studentfile.txt", ios::trunc);
    clear1.close();

    ofstream clear2("Degreefile.txt", ios::trunc);
    clear2.close();

    ofstream clear3("MeritList.txt", ios::trunc);
    clear3.close();

    ofstream clear4("AdmittedStudents.txt", ios::trunc);
    clear4.close();

    //FOR ADMIN LOGIN
    cout<<"     ADMIN LOGIN\n";
    cout<<"Name: ";
    getline(cin, admin_name);
    cout<<"\nPassword: ";
    getline(cin, enterps);
    if(enterps==ps)
    {
    do{
    cout<<"\n\n                 GOOD MORNING "<<admin_name<<"!\n";
    cout<<"     Welcome to College Administration System\n\n";
    cout<<"     Press 0 to Create the Students' List.\n\n";
    cout<<"     Press 1 to View the List of Students.\n\n";
    cout<<"     Press 2 to Add a Student in the Students' List (If CGPA is Known).\n\n";
    cout<<"     Press 3 to Create a List of Degrees.\n\n";
    cout<<"     Press 4 to View the Degree List.\n\n";
    cout<<"     Press 5 to Add a Degree in the Degrees' List.\n\n";
    cout<<"     Press 6 to View the Merit List.\n\n";
    cout<<"     Press 7 to Add a Student in the Students' List (If CGPA is Unknown).\n\n";
    cout<<"     Press 8 to View the Admission Result of a Student.\n\n";
    cout<<"     Press 9 to Search a Student.\n\n";
    cout<<"     Press 10 to View the Merit List for the Newly Admitted Students.\n\n";
    cout<<"     Press 11 to Delete a Student from the List.\n\n";
    cout<<"     Press 12 test add students.\n\n";
    cout<<"     Press -1 to Exit College Administration System.\n\n";
    
    cin >> choice;
    switch (choice) {
        //CASES
        case 0: { //TO CREATE STUDENT LIST.
        int s;
        cout<<"How many Students do you want to Enter?\n";
        cin>>s;
        cin.ignore();
            for (int i = 0; i < s; ++i) {
                string n, id, dept, cnic; int age; double gpa;
                cout << "Enter the Name of the Student\n";   
                getline(cin, n);
                cout <<"Enter Age of the Student\n";    
                cin >> age;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Enter Department of the Student\n";  
                getline(cin,dept);
                cout <<"Enter Student ID\n";     
                getline(cin,id);
                cout <<"Enter The Current CGPA of the Student\n";   
                cin >> gpa;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout <<"Enter The Student's CNIC: ";  
                getline(cin,cnic);
                Student s(n, id, dept, gpa, age, cnic);
                students.push_back(s);
            }
            admin.saveStudentFile(students);
            break;
        }
        case 1: //TO DISPLAY STUDENT LIST.
            admin.loadStudentFile(); 
            cout<<" Total Admissions: "<<College::totaladmissions<<endl; 
            break;

        case 2:  //TO ADD A NEW STUDENT WITH KNOWN CGPA
        {
            string n, id, dept, cnic; int age; double gpa;
            cout << "Enter the Name of the Student\n";   
            cin.ignore();
            getline(cin, n);

            cout << "Enter Age of the Student\n";    
            cin >> age;
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // flush after cin

            cout << "Enter Department of the Student\n";  
            getline(cin, dept);

            cout << "Enter Student ID\n";     
            getline(cin, id);

            cout << "Enter The Current CGPA of the Student\n";   
            cin >> gpa;
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // flush after cin

            cout << "Enter The Student's CNIC: ";  
            getline(cin, cnic);
            Student s(n, id, dept, gpa, age, cnic);
            students.push_back(s);
            admin.appendStudentFile(s);   
            break;
        }

        case 3: //TO CREATE DEGREE LIST.
        {
            int d;
            string degreeName;
            int    degreeCode;
            int    duration;
            int    totalSeats;
            int    reservedSeats;
            float  meritCriteria;
            cout << "How many Degrees do you want to Enter?\n";
            cin >> d;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            for (int i = 0; i < d; i++) 
            {
                cout << "Enter Degree Name\n";
                getline(cin, degreeName);
                cout << "Enter Degree Code\n";
                cin >> degreeCode;
                cout << "Enter Duration (years)\n";
                cin >> duration;
                cout << "Enter Total Seats\n";
                cin >> totalSeats;
                cout << "Enter Reserved Seats\n";
                cin >> reservedSeats;
                cout << "Enter Merit Criteria\n";
                cin >> meritCriteria;  
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                int subs;
                cout<<"How many Subjects Does this Degree have?\n";
                cin>>subs;
                Degree degree(degreeName, degreeCode, duration, totalSeats, reservedSeats, meritCriteria);
                degree.setSubjects(subs);
                degrees.push_back(degree);
            }
        admin.saveDegreeFile(degrees);
        break;
        }

        case 4: //TO DISPLAY DEGREE LIST
            admin.loadDegreeFile();
            break;

        case 5: //TO ADD DEGREE
        {
            string degreeName;
            int    degreeCode;
            int    duration;
            int    totalSeats;
            int    reservedSeats;
            float  meritCriteria;
            cout << "Enter Degree Name\n";
            cin.ignore();
            getline(cin, degreeName);
            cout << "Enter Degree Code\n";
            cin >> degreeCode;
            cout << "Enter Duration (years)\n";
            cin >> duration;
            cout << "Enter Total Seats\n";
            cin >> totalSeats;
            cout << "Enter Reserved Seats\n";
            cin >> reservedSeats;
            cout << "Enter Merit Criteria\n";
            cin >> meritCriteria;  
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            int subs;
            cout<<"How many Subjects Does this Degree have?\n";
            cin>>subs;
            Degree d(degreeName, degreeCode, duration, totalSeats, reservedSeats, meritCriteria);
            d.setSubjects(subs);
            degrees.push_back(d);
            admin.appendDegreeFile(d);
            break;
        }

        case 6: //TO GENERATE MERIT LIST OF CURRENT STUDENTS
        {
                students = admin.readStudentsFromFile();
                    if (students.empty()) {                 // safety check
                        cout << "File empty.\n";
                        break;
                    }
            List.setStudents(students);
            List.generateMeritList();
            List.displayMeritList();
            List.saveToFile();
            break;
        }

        case 7: //TO ADD A STUDENT & CALCULATE IT'S CGPA
        {
            string n, id, dept, cnic; int age; double gpa;
                cout << "Enter the Name of the Student\n";   
                cin.ignore(); 
                getline(cin, n);
                cout <<"Enter Age of the Student\n";    
                cin >> age;
                cout << "Enter Department of the Student\n";  
                cin.ignore(); 
                getline(cin,dept);
                cout <<"Enter Student ID\n";     
                cin.ignore(); 
                getline(cin,id);
                cout <<"Enter The Student's CNIC: ";  
                cin.ignore(); 
                getline(cin,cnic);
                cout <<"Enter The Subjects and Obtained Marks to calculate Current CGPA of the Student\n";   
                int ns;
                cout<<"How many Subjects does the Student have?\n";
                cin>>ns;
            Student s(n, id, dept, gpa, age, cnic);
            s.setSubjects(ns);
            float calculated = s.calculateCGPA();  // calculates CGPA
            s.setCGPA(calculated);                 // stores it into the object
            cout<<"CGPA: "<<setprecision(3)<<calculated<<endl;
            admin.appendStudentFile(s);
                break;
            }

            case 8: //TO CALCULATE SCORE OF A NEW STUDENT.
            {
            string n, d, id;
            int matric, inter, entrym, mt, it, et;

            cout << "Enter the Name of the Student: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, n);

            cout << "Enter Degree Program applied to: ";
            getline(cin, d);

            cout << "Enter Entry Test ID: ";
            getline(cin, id);

            cout << "Enter Marks Obtained in Matriculation: ";
            cin >> matric;  cout << "Out of? "; cin >> mt;
            cout << "Enter Marks Obtained in Intermediate: ";
            cin >> inter;   cout << "Out of? "; cin >> it;
            cout << "Enter Marks Obtained in the Entry Test: ";
            cin >> entrym;  cout << "Out of? "; cin >> et;

            Admission a;                                    // fresh object
            a.meritCalculation(mt, it, et, matric, inter, entrym);
            a.admit(n, d, id, newStudents);
            if (a.getIsAdmitted()) {
                newStudents.push_back(a);               // push full record
                admin.saveAdmittedStudentToFile(a);  // Save immediately
            }
            break;
        }
                case 9: //TO SEARCH STUDENT BY NAME, CNIC, AND ID.
                {
                int searchoption;
                cout<<"Search by\n1 for Student name \n2 for Student ID \n3 for CNIC\n ";
                cin>>searchoption;
                cin.ignore();

                string search;
                vector<Student> list = admin.readStudentsFromFile();

                switch(searchoption)
                {
                    case 1:
                    {
                    cout<<"Enter name: ";
                    getline(cin, search);
                    admin.searchStudent(list, search);
                    }
                    break;
                    case 2:
                    {
                    cout<<"Enter ID: ";
                    getline(cin, search);
                    admin.searchStudent(list, search, 0);
                    }
                    break;
                    case 3:
                    {
                    cout<<"Enter CNIC: ";
                    getline(cin, search);
                    const char* cnicChars = search.c_str();
                    admin.searchStudent(list, cnicChars);
                    }
                    break;

                    default:
                    cout<<"Invalid search option.\n";
                }
                break;
            }

            case 10: //TO VIEW MERIT LIST OF NEWLY ADMITTED STUDENTS.
            {
            vector<Admission> fromFile = admin.readAdmittedStudentsFromFile();
            if (fromFile.empty()) {
                cout << "No admitted students yet.\n";
            } else {
                Admission::admitMeritList(fromFile);
            }
            break;
            }

            case 11: //TO DELETE STUDENT FROM FILE.
            {
            vector<Student> students = admin.readStudentsFromFile();   // get copy

            cout << "Loaded " << students.size() << " students.\n";
            if (students.empty()) break;

            string id;
            cout << "Enter Student ID to delete: ";
            cin >> id;

            admin.deleteStudent(students, id);  // updates file too
            break;
            }

            case 12: //TO ADD 3 TEST STUDENTS FOR SIMPLIFICATION.
            {
            cout << "Adding 3 test students...\n";
            students.push_back(Student("Laiba Zahid", "123", "Computer Science", 3.85, 18, "35202-1234567-1"));
            students.push_back(Student("Ali Raza", "456", "Electrical Engineering", 3.5, 20, "35201-2345678-2"));
            students.push_back(Student("Zara Khan", "789", "Business Administration", 3.9, 19, "35203-3456789-3"));

            for (const Student& s : students) {
                admin.appendStudentFile(s);
                }
            cout << "Test students added and saved.\n";
            break;
            }

            case -1:
            cout<<"Thank you for using College Administration System. Goodbye!\n\n";
            break;

            default: cout << "Invalid choice\n";
        }
        }
        while(choice!=-1);
    }
    else{
        cout<<"Wrong Password\n\n";
    }
        return 0;
    }

    /*GROUP NAMES:
    MAIDA MINHAS F24BSCS094
    LAIBA ZAHID F24BSCS029
    THE PASSWORD FOR ADMIN LOGIN IS helloiamtheadmin
    */