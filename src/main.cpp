// Language Vocabulary Revision Scheduler - CA1 + CA2 + CA3
// CA3 concepts: inheritance, function overriding, runtime polymorphism,
// virtual destructor, operator overloading, type conversion,
// dynamic memory allocation, and delete functionality.

#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <cstring>
#include <filesystem>
#include <cstdio>

using namespace std;

const int MAX_RECORDS = 20;
const string DATA_FILE = "data/vocabulary.dat";
const string TEMP_FILE = "data/vocabulary_temp.dat";

// Keep this structure unchanged so existing CA2 binary records remain compatible.
struct VocabularyFileRecord {
    int id;
    char word[100];
    char meaning[250];
    char language[60];
    char exampleSentence[250];
};

bool isBlank(const string& text) {
    return text.find_first_not_of(" \t") == string::npos;
}

class Vocabulary {
protected:
    int vocabularyId;
    string word;
    string meaning;
    string language;
    string exampleSentence;

    static int totalRecords;

public:
    // Default constructor
    Vocabulary() {
        vocabularyId = 0;
        word = "";
        meaning = "";
        language = "";
        exampleSentence = "";
    }

    // Parameterized constructor
    Vocabulary(int id, const string& w, const string& m,
               const string& lang, const string& sentence) {
        setDetails(id, w, m, lang, sentence);
    }

    // Copy constructor
    Vocabulary(const Vocabulary& other) {
        vocabularyId = other.vocabularyId;
        word = other.word;
        meaning = other.meaning;
        language = other.language;
        exampleSentence = other.exampleSentence;
    }

    // Virtual destructor: necessary when deleting derived objects through base pointers.
    virtual ~Vocabulary() = default;

    void setDetails(int id, const string& w, const string& m,
                    const string& lang, const string& sentence) {
        vocabularyId = id;
        word = w;
        meaning = m;
        language = lang;
        exampleSentence = sentence;
    }

    inline int getId() const {
        return vocabularyId;
    }

    // Virtual function for runtime polymorphism.
    virtual string getCategory() const {
        return "General Vocabulary";
    }

    // Virtual display function. Derived classes override it.
    virtual void display(ostream& out) const {
        out << "Vocabulary ID    : " << vocabularyId << '\n'
            << "Word             : " << word << '\n'
            << "Meaning          : " << meaning << '\n'
            << "Language         : " << language << '\n'
            << "Example Sentence : " << exampleSentence << '\n'
            << "Category         : " << getCategory() << '\n';
    }

    bool isValid() const {
        return vocabularyId > 0 &&
               !isBlank(word) && !isBlank(meaning) &&
               !isBlank(language) && !isBlank(exampleSentence) &&
               word.length() < 100 && meaning.length() < 250 &&
               language.length() < 60 && exampleSentence.length() < 250;
    }

    void makeFileRecord(VocabularyFileRecord& record) const {
        record = {};
        record.id = vocabularyId;

        strncpy(record.word, word.c_str(), sizeof(record.word) - 1);
        strncpy(record.meaning, meaning.c_str(), sizeof(record.meaning) - 1);
        strncpy(record.language, language.c_str(), sizeof(record.language) - 1);
        strncpy(record.exampleSentence, exampleSentence.c_str(),
                sizeof(record.exampleSentence) - 1);
    }

    static int getTotalRecords() {
        return totalRecords;
    }

    static void setTotalRecords(int count) {
        totalRecords = count;
    }

    static void incrementTotalRecords() {
        totalRecords++;
    }

    static void decrementTotalRecords() {
        if (totalRecords > 0) {
            totalRecords--;
        }
    }

    // Type conversion: converts a Vocabulary object into its ID.
    operator int() const {
        return vocabularyId;
    }

    // Operator overloading: compare records by ID.
    bool operator==(const Vocabulary& other) const {
        return vocabularyId == other.vocabularyId;
    }

    // Operator overloading: compare records alphabetically by word.
    bool operator<(const Vocabulary& other) const {
        return word < other.word;
    }

    // Additional overloaded operator.
    bool operator!=(const Vocabulary& other) const {
        return !(*this == other);
    }

    // Friend operators for input and output.
    friend ostream& operator<<(ostream& out, const Vocabulary& record);
    friend istream& operator>>(istream& in, Vocabulary& record);
};

int Vocabulary::totalRecords = 0;

// Derived class 1
class GeneralVocabulary : public Vocabulary {
public:
    GeneralVocabulary() : Vocabulary() {}

    GeneralVocabulary(int id, const string& w, const string& m,
                      const string& lang, const string& sentence)
        : Vocabulary(id, w, m, lang, sentence) {}

    string getCategory() const override {
        return "General Vocabulary";
    }

    void display(ostream& out) const override {
        out << "\n--- General Vocabulary Record ---\n";
        Vocabulary::display(out);
    }
};

// Derived class 2
class TechnicalVocabulary : public Vocabulary {
public:
    TechnicalVocabulary() : Vocabulary() {}

    TechnicalVocabulary(int id, const string& w, const string& m,
                        const string& lang, const string& sentence)
        : Vocabulary(id, w, m, lang, sentence) {}

    string getCategory() const override {
        return "Technical Vocabulary";
    }

    void display(ostream& out) const override {
        out << "\n--- Technical Vocabulary Record ---\n";
        Vocabulary::display(out);
    }
};

// Overloaded insertion operator (<<).
ostream& operator<<(ostream& out, const Vocabulary& record) {
    record.display(out); // Virtual call: runtime polymorphism.
    return out;
}

// Overloaded extraction operator (>>).
istream& operator>>(istream& in, Vocabulary& record) {
    cout << "Enter Vocabulary ID: ";
    if (!(in >> record.vocabularyId)) {
        return in;
    }

    in.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Word: ";
    getline(in, record.word);

    cout << "Enter Meaning: ";
    getline(in, record.meaning);

    cout << "Enter Language: ";
    getline(in, record.language);

    cout << "Enter Example Sentence: ";
    getline(in, record.exampleSentence);

    return in;
}

void showMenu() {
    cout << "\n===== Language Vocabulary Revision Scheduler =====\n";
    cout << "1. Add Vocabulary\n";
    cout << "2. Display All Vocabulary\n";
    cout << "3. Search Vocabulary by ID\n";
    cout << "4. Update Vocabulary\n";
    cout << "5. Delete Vocabulary\n";
    cout << "6. Compare Two Vocabulary Records\n";
    cout << "7. Exit\n";
    cout << "Enter your choice: ";
}

void loadRecords(Vocabulary records[]) {
    ifstream file(DATA_FILE, ios::binary);

    if (!file) {
        cout << "No saved records found. Starting with an empty list.\n";
        Vocabulary::setTotalRecords(0);
        return;
    }

    VocabularyFileRecord fileRecord{};
    int count = 0;

    while (file.read(reinterpret_cast<char*>(&fileRecord), sizeof(fileRecord))) {
        if (count >= MAX_RECORDS) {
            cout << "Maximum record limit reached. Extra records were not loaded.\n";
            break;
        }

        records[count].setDetails(fileRecord.id, fileRecord.word,
                                  fileRecord.meaning, fileRecord.language,
                                  fileRecord.exampleSentence);
        count++;
    }

    Vocabulary::setTotalRecords(count);
    cout << count << " record(s) loaded from the file.\n";
}

bool idExists(Vocabulary records[], int id) {
    for (int i = 0; i < Vocabulary::getTotalRecords(); i++) {
        // Uses overloaded == operator.
        Vocabulary temporary;
        temporary.setDetails(id, "", "", "", "");
        if (records[i] == temporary) {
            return true;
        }
    }
    return false;
}

bool validTextLengths(const string& word, const string& meaning,
                      const string& language, const string& sentence) {
    return !isBlank(word) && !isBlank(meaning) &&
           !isBlank(language) && !isBlank(sentence) &&
           word.length() < 100 && meaning.length() < 250 &&
           language.length() < 60 && sentence.length() < 250;
}

// Add a record using dynamic memory allocation and inheritance.
void addVocabulary(Vocabulary records[]) {
    if (Vocabulary::getTotalRecords() >= MAX_RECORDS) {
        cout << "The vocabulary list is full.\n";
        return;
    }

    int categoryChoice;
    cout << "\nChoose Vocabulary Type:\n";
    cout << "1. General Vocabulary\n";
    cout << "2. Technical Vocabulary\n";
    cout << "Enter choice: ";

    if (!(cin >> categoryChoice)) {
        cout << "Invalid choice.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (categoryChoice != 1 && categoryChoice != 2) {
        cout << "Please select 1 or 2.\n";
        return;
    }

    // Dynamic allocation: create the selected derived class at runtime.
    Vocabulary* newRecord = nullptr;

    if (categoryChoice == 1) {
        newRecord = new GeneralVocabulary();
    } else {
        newRecord = new TechnicalVocabulary();
    }

    cout << "\nEnter vocabulary details:\n";
    cin >> *newRecord;

    if (!cin) {
        cout << "Invalid input. Record was not added.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        delete newRecord;
        return;
    }

    if (!newRecord->isValid()) {
        cout << "Invalid details. Check empty fields and field length limits.\n";
        delete newRecord;
        return;
    }

    // Type conversion: convert the object to an integer ID.
    int enteredId = static_cast<int>(*newRecord);

    if (idExists(records, enteredId)) {
        cout << "This ID already exists. Please use a different ID.\n";
        delete newRecord;
        return;
    }

    cout << "\nRecord preview:\n";
    cout << *newRecord; // Calls the derived display function.

    VocabularyFileRecord fileRecord{};
    newRecord->makeFileRecord(fileRecord);

    ofstream file(DATA_FILE, ios::binary | ios::app);
    if (!file) {
        cout << "Unable to open the file for saving.\n";
        delete newRecord;
        return;
    }

    file.write(reinterpret_cast<char*>(&fileRecord), sizeof(fileRecord));
    file.close();

    if (!file) {
        cout << "There was a problem saving the record.\n";
        delete newRecord;
        return;
    }

    records[Vocabulary::getTotalRecords()].setDetails(
        enteredId, fileRecord.word, fileRecord.meaning,
        fileRecord.language, fileRecord.exampleSentence);

    Vocabulary::incrementTotalRecords();
    cout << "Vocabulary added and saved successfully.\n";

    // Virtual destructor ensures safe deletion through the base pointer.
    delete newRecord;
}

void displayAllVocabulary(Vocabulary records[]) {
    int count = Vocabulary::getTotalRecords();

    if (count == 0) {
        cout << "No vocabulary records to display.\n";
        return;
    }

    for (int i = 0; i < count; i++) {
        cout << "\nRecord " << i + 1 << '\n';
        cout << records[i];
    }
}

int searchRecord(int id, VocabularyFileRecord& foundRecord) {
    ifstream file(DATA_FILE, ios::binary);
    if (!file) {
        return -1;
    }

    int position = 0;
    VocabularyFileRecord currentRecord{};

    while (file.read(reinterpret_cast<char*>(&currentRecord),
                     sizeof(currentRecord))) {
        if (currentRecord.id == id) {
            foundRecord = currentRecord;
            return position;
        }
        position++;
    }

    return -1;
}

void searchVocabulary() {
    int id;
    cout << "Enter ID to search: ";

    if (!(cin >> id)) {
        cout << "Please enter a valid number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    VocabularyFileRecord foundRecord{};
    int position = searchRecord(id, foundRecord);

    if (position == -1) {
        cout << "Vocabulary record not found.\n";
        return;
    }

    Vocabulary result(foundRecord.id, foundRecord.word, foundRecord.meaning,
                      foundRecord.language, foundRecord.exampleSentence);

    // Uses the type-conversion operator.
    int convertedId = result;
    cout << "\nRecord found (ID " << convertedId << "):\n";
    cout << result;
}

void updateVocabulary(Vocabulary records[]) {
    int id;
    cout << "Enter ID of the record to update: ";

    if (!(cin >> id)) {
        cout << "Please enter a valid number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    VocabularyFileRecord oldRecord{};
    int position = searchRecord(id, oldRecord);

    if (position == -1 || position >= Vocabulary::getTotalRecords()) {
        cout << "Record not found. Nothing to update.\n";
        return;
    }

    Vocabulary updatedRecord(records[position]);

    cout << "Enter the new details below. The ID will stay the same.\n";

    string word, meaning, language, sentence;

    cout << "Enter new Word: ";
    getline(cin, word);
    cout << "Enter new Meaning: ";
    getline(cin, meaning);
    cout << "Enter new Language: ";
    getline(cin, language);
    cout << "Enter new Example Sentence: ";
    getline(cin, sentence);

    if (!validTextLengths(word, meaning, language, sentence)) {
        cout << "Invalid or empty details. Record was not updated.\n";
        return;
    }

    updatedRecord.setDetails(id, word, meaning, language, sentence);

    VocabularyFileRecord newFileRecord{};
    updatedRecord.makeFileRecord(newFileRecord);

    fstream file(DATA_FILE, ios::in | ios::out | ios::binary);
    if (!file) {
        cout << "Unable to open the file for updating.\n";
        return;
    }

    file.seekp(static_cast<streamoff>(position) *
               static_cast<streamoff>(sizeof(VocabularyFileRecord)), ios::beg);
    file.write(reinterpret_cast<char*>(&newFileRecord), sizeof(newFileRecord));
    file.close();

    if (!file) {
        cout << "There was a problem updating the record.\n";
        return;
    }

    records[position].setDetails(id, word, meaning, language, sentence);
    cout << "Vocabulary record updated successfully.\n";
}

// Delete a record from both the array and the binary file.
void deleteVocabulary(Vocabulary records[]) {
    if (Vocabulary::getTotalRecords() == 0) {
        cout << "There are no records to delete.\n";
        return;
    }

    int id;
    cout << "Enter ID of the vocabulary record to delete: ";

    if (!(cin >> id)) {
        cout << "Please enter a valid number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    int position = -1;
    for (int i = 0; i < Vocabulary::getTotalRecords(); i++) {
        if (records[i].getId() == id) {
            position = i;
            break;
        }
    }

    if (position == -1) {
        cout << "Record not found. Nothing was deleted.\n";
        return;
    }

    cout << "\nRecord selected for deletion:\n";
    cout << records[position];

    char confirmation;
    cout << "Are you sure you want to delete this record? (y/n): ";
    cin >> confirmation;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (confirmation != 'y' && confirmation != 'Y') {
        cout << "Deletion cancelled.\n";
        return;
    }

    ifstream inputFile(DATA_FILE, ios::binary);
    if (!inputFile) {
        cout << "Unable to open the data file.\n";
        return;
    }

    ofstream tempFile(TEMP_FILE, ios::binary | ios::trunc);
    if (!tempFile) {
        cout << "Unable to create temporary file.\n";
        return;
    }

    VocabularyFileRecord currentRecord{};
    bool writeError = false;

    while (inputFile.read(reinterpret_cast<char*>(&currentRecord),
                          sizeof(currentRecord))) {
        if (currentRecord.id != id) {
            tempFile.write(reinterpret_cast<char*>(&currentRecord),
                           sizeof(currentRecord));
            if (!tempFile) {
                writeError = true;
                break;
            }
        }
    }

    inputFile.close();
    tempFile.close();

    if (writeError) {
        filesystem::remove(TEMP_FILE);
        cout << "Error writing temporary file. Original data was not changed.\n";
        return;
    }

    // Replace the original file with the updated temporary file.
    error_code ec;
    filesystem::remove(DATA_FILE, ec);
    ec.clear();
    filesystem::rename(TEMP_FILE, DATA_FILE, ec);

    if (ec) {
        cout << "Could not replace the original data file: " << ec.message() << '\n';
        cout << "The temporary file is available at " << TEMP_FILE << '\n';
        return;
    }

    // Remove the deleted object from the in-memory array.
    int count = Vocabulary::getTotalRecords();
    for (int i = position; i < count - 1; i++) {
        records[i] = records[i + 1];
    }

    Vocabulary::decrementTotalRecords();
    cout << "Vocabulary record deleted successfully.\n";
}

// Demonstrates overloaded ==, != and < operators.
void compareVocabulary(Vocabulary records[]) {
    if (Vocabulary::getTotalRecords() < 2) {
        cout << "At least two records are required for comparison.\n";
        return;
    }

    int firstId, secondId;
    cout << "Enter first vocabulary ID: ";
    if (!(cin >> firstId)) {
        cout << "Invalid ID.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cout << "Enter second vocabulary ID: ";
    if (!(cin >> secondId)) {
        cout << "Invalid ID.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    int firstPosition = -1;
    int secondPosition = -1;

    for (int i = 0; i < Vocabulary::getTotalRecords(); i++) {
        if (records[i].getId() == firstId) firstPosition = i;
        if (records[i].getId() == secondId) secondPosition = i;
    }

    if (firstPosition == -1 || secondPosition == -1) {
        cout << "One or both records were not found.\n";
        return;
    }

    Vocabulary& first = records[firstPosition];
    Vocabulary& second = records[secondPosition];

    if (first == second) {
        cout << "Both records have the same ID.\n";
    } else if (first != second) {
        cout << "The records have different IDs.\n";
    }

    if (first < second) {
        cout << '"' << first << "\" comes before \"" << second
             << "\" alphabetically by word.\n";
    } else {
        cout << "The first word does not come before the second alphabetically.\n";
    }
}

int main() {
    // Create the data directory if it does not exist.
    filesystem::create_directories("data");

    // Existing CA1 array of objects and pointer are retained.
    Vocabulary records[MAX_RECORDS];
    Vocabulary* recordPointer = records;

    // Load existing CA2 records.
    loadRecords(recordPointer);

    int choice = 0;

    do {
        showMenu();

        if (!(cin >> choice)) {
            cout << "Please enter a number from 1 to 7.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                addVocabulary(recordPointer);
                break;
            case 2:
                displayAllVocabulary(recordPointer);
                break;
            case 3:
                searchVocabulary();
                break;
            case 4:
                updateVocabulary(recordPointer);
                break;
            case 5:
                deleteVocabulary(recordPointer);
                break;
            case 6:
                compareVocabulary(recordPointer);
                break;
            case 7:
                cout << "Your records are saved. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please select from 1 to 7.\n";
        }

    } while (choice != 7);

    return 0;
}
