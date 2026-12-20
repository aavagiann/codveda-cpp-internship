#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>

using namespace std;

struct SegmentMeta {
    string label;
    string payload;
    string openedAt;
    string updatedAt;

    size_t spanBytes() const {
        return payload.size();
    }
};

class VaultEngine {
private:
    vector<SegmentMeta> segmentPool;
    string backingFile;

    static string nowStamp() {
        time_t rawEpoch = time(nullptr);
        tm clockParts{};
#if defined(_WIN32)
        localtime_s(&clockParts, &rawEpoch);
#else
        localtime_r(&rawEpoch, &clockParts);
#endif
        char textBuf[32];
        strftime(textBuf, sizeof(textBuf), "%Y-%m-%d %H:%M:%S", &clockParts);
        return string(textBuf);
    }

    int findEntrySlot(const string& label) const {
        for (size_t idx = 0; idx < segmentPool.size(); ++idx) {
            if (segmentPool[idx].label == label) {
                return static_cast<int>(idx);
            }
        }
        return -1;
    }

    static string encodeEscapes(const string& rawText) {
        string encoded;
        encoded.reserve(rawText.size());
        for (char ch : rawText) {
            if (ch == '\\') {
                encoded += "\\\\";
            }
            else if (ch == '\n') {
                encoded += "\\n";
            }
            else {
                encoded += ch;
            }
        }
        return encoded;
    }

    static string decodeEscapes(const string& encoded) {
        string decoded;
        decoded.reserve(encoded.size());
        for (size_t pos = 0; pos < encoded.size(); ++pos) {
            if (encoded[pos] == '\\' && pos + 1 < encoded.size()) {
                if (encoded[pos + 1] == 'n') {
                    decoded += '\n';
                    ++pos;
                    continue;
                }
                if (encoded[pos + 1] == '\\') {
                    decoded += '\\';
                    ++pos;
                    continue;
                }
            }
            decoded += encoded[pos];
        }
        return decoded;
    }

public:
    explicit VaultEngine(const string& filePath) : backingFile(filePath) {
        loadPool();
    }

    void savePool() const {
        ofstream outStream(backingFile, ios::trunc);
        if (!outStream.is_open()) {
            cout << "Error: Unable to write backing store.\n";
            return;
        }

        for (const auto& segmentRec : segmentPool) {
            outStream << segmentRec.label << "\t"
                << segmentRec.openedAt << "\t"
                << segmentRec.updatedAt << "\t"
                << encodeEscapes(segmentRec.payload) << "\n";
        }
    }

    void loadPool() {
        ifstream inStream(backingFile);
        if (!inStream.is_open()) {
            return;
        }

        segmentPool.clear();
        string lineText;
        while (getline(inStream, lineText)) {
            if (lineText.empty()) {
                continue;
            }

            stringstream lineReader(lineText);
            SegmentMeta unitItem;
            string encodedBody;

            if (!getline(lineReader, unitItem.label, '\t')) continue;
            if (!getline(lineReader, unitItem.openedAt, '\t')) continue;
            if (!getline(lineReader, unitItem.updatedAt, '\t')) continue;
            getline(lineReader, encodedBody);

            unitItem.payload = decodeEscapes(encodedBody);
            segmentPool.push_back(unitItem);
        }
    }

    bool allocUnit(const string& label, const string& seedBody) {
        if (label.empty()) {
            cout << "Error: Unit name cannot be empty.\n";
            return false;
        }
        if (label.find('\t') != string::npos) {
            cout << "Error: Unit name cannot contain tab characters.\n";
            return false;
        }
        if (findEntrySlot(label) != -1) {
            cout << "Error: Unit '" << label << "' already exists.\n";
            return false;
        }

        string stamp = nowStamp();
        SegmentMeta unitItem{ label, seedBody, stamp, stamp };
        segmentPool.push_back(unitItem);
        savePool();
        cout << "Allocated '" << label << "' (" << unitItem.spanBytes() << " bytes).\n";
        return true;
    }

    bool readUnit(const string& label) const {
        int entrySlot = findEntrySlot(label);
        if (entrySlot == -1) {
            cout << "Error: Unit '" << label << "' not found.\n";
            return false;
        }

        const SegmentMeta& segmentRec = segmentPool[entrySlot];
        cout << "\n--- Content of '" << segmentRec.label << "' ---\n";
        cout << segmentRec.payload << "\n";
        cout << "----------------------------------------\n";
        return true;
    }

    bool appendUnit(const string& label, const string& extraBody) {
        int entrySlot = findEntrySlot(label);
        if (entrySlot == -1) {
            cout << "Error: Unit '" << label << "' not found.\n";
            return false;
        }

        SegmentMeta& segmentRec = segmentPool[entrySlot];
        if (!segmentRec.payload.empty()) {
            segmentRec.payload += "\n";
        }
        segmentRec.payload += extraBody;
        segmentRec.updatedAt = nowStamp();
        savePool();
        cout << "Appended to '" << label << "' (" << segmentRec.spanBytes() << " bytes).\n";
        return true;
    }

    bool purgeUnit(const string& label) {
        int entrySlot = findEntrySlot(label);
        if (entrySlot == -1) {
            cout << "Error: Unit '" << label << "' not found.\n";
            return false;
        }

        segmentPool.erase(segmentPool.begin() + entrySlot);
        savePool();
        cout << "Purged '" << label << "'.\n";
        return true;
    }

    void listUnits() const {
        if (segmentPool.empty()) {
            cout << "Vault is empty.\n";
            return;
        }

        cout << "\n" << left
            << setw(24) << "Unit"
            << setw(10) << "Bytes"
            << setw(22) << "Updated"
            << "Opened\n";
        cout << string(78, '-') << "\n";

        size_t sumBytes = 0;
        for (const auto& segmentRec : segmentPool) {
            sumBytes += segmentRec.spanBytes();
            cout << left
                << setw(24) << segmentRec.label
                << setw(10) << segmentRec.spanBytes()
                << setw(22) << segmentRec.updatedAt
                << segmentRec.openedAt << "\n";
        }

        cout << "Total units: " << segmentPool.size()
            << " | Total bytes: " << sumBytes << "\n";
    }
};

void discardInputLine() {
    cin.clear();
    cin.ignore(10000, '\n');
}

int main() {
    VaultEngine engine("unit_vault.dat");
    int command = 0;

    while (true) {
        cout << "\n=== Segment Vault Console ===\n";
        cout << "1. Allocate unit\n";
        cout << "2. Read unit\n";
        cout << "3. Append unit\n";
        cout << "4. Purge unit\n";
        cout << "5. List units\n";
        cout << "6. Exit\n";
        cout << "Select: ";

        if (!(cin >> command)) {
            discardInputLine();
            cout << "Error: Please enter a valid number.\n";
            continue;
        }
        discardInputLine();

        if (command == 6) {
            engine.savePool();
            break;
        }

        string unitName;
        string bodyText;

        switch (command) {
        case 1:
            cout << "Unit name: ";
            getline(cin, unitName);
            cout << "Initial data: ";
            getline(cin, bodyText);
            engine.allocUnit(unitName, bodyText);
            break;
        case 2:
            cout << "Unit name to read: ";
            getline(cin, unitName);
            engine.readUnit(unitName);
            break;
        case 3:
            cout << "Unit name to append: ";
            getline(cin, unitName);
            cout << "Data to append: ";
            getline(cin, bodyText);
            engine.appendUnit(unitName, bodyText);
            break;
        case 4:
            cout << "Unit name to purge: ";
            getline(cin, unitName);
            engine.purgeUnit(unitName);
            break;
        case 5:
            engine.listUnits();
            break;
        default:
            cout << "Error: Unknown option.\n";
            break;
        }
    }

    return 0;
}
