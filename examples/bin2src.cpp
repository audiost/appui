// Creates binary_res.cpp and binary_res.h files from
// the supplied list of files, for example:
//
// bin2src font.ttf image.png

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cctype>

using namespace std;

string getFileName(const string & path) {
    size_t pos = path.find_last_of("/\\");
    return (pos == string::npos) ? path : path.substr(pos + 1);
}

string changeFileExtension(const string& fileName, const string& newExtension) {
    size_t pos = fileName.find_last_of('.');
    return (pos == string::npos) ? fileName + newExtension : fileName.substr(0, pos) + newExtension;
}

string makeIdentifier(const string& name) {
    string identifier;
    for (int c : name) {
        c = tolower(c);
        if (isalnum(c)) {
            identifier += c;
        }
        else {
            identifier += '_';
        }
    }
    return identifier;
}

void output(const char* file, ofstream& outputFile, bool header);

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Usage: " << getFileName(argv[0]) << " <binary_file> {<binary_file>}" << endl;
        return 1;
    }

    string headerFileName = "binary_res.h";
    string cppFileName = "binary_res.cpp";

    ofstream h(headerFileName);
    if (!h) {
        cerr << "\nError while creating header file: " << headerFileName << endl;
        return 1;
    }

    h << "#pragma once\n";
    h << "#include <appui/resources.h>\n";

    for (int f = 1; f < argc; f++)
    {
        output(argv[f], h, true);
    }
    h.close();

    // .CPP
    ofstream cpp(cppFileName);
    if (!cpp) {
        cerr << "\nError while creating cpp file: " << cppFileName << endl;
        return 1;
    }

    cpp << "#include \"binary_res.h\"\n\n";

    for (int f = 1; f < argc; f++)
    {
        output(argv[f], cpp, false);
    }

    cpp.close();
    
    cout << "\nSee the binary_res.h for resource identifiers.\n";
    return 0;
}

void output(const char* file, ofstream& outputFile, bool header)
{
    ifstream inputFile(file, ios::binary | ios::ate);
    if (!inputFile) {
        cerr << "\nError opening file: " << file << endl;
        return;
    }

    streamsize fileSize = inputFile.tellg();
    inputFile.seekg(0, ios::beg);

    vector<unsigned char> buffer(fileSize + 1);
    if (!inputFile.read(reinterpret_cast<char*>(buffer.data()), fileSize)) {
        cerr << "\nError reading file: " << file << endl;
        return;
    }
    buffer[fileSize] = '\0';
    inputFile.close();

    string identifier = makeIdentifier(getFileName(file));

    if (header)
    {
        outputFile << "// " << file << endl;
        outputFile << "extern const ui::BinRes " << identifier << ";\n\n";
        return;
    }
    else
    {
        cout << file;
        outputFile << "static const unsigned char " << identifier << "_d[] = { " << endl;
    }

    for (size_t i = 0; i < buffer.size(); ++i) {
        outputFile << "0x" << hex << static_cast<int>(buffer[i]);
        if (i < buffer.size() - 1) {
            outputFile << ",";
        }
    }
    outputFile << "};\n";

    outputFile << "constexpr ui::BinRes " << identifier << " { ";
    outputFile << identifier << "_d, " << dec << fileSize << " };\n\n";
    
    cout << " OK\n";
}
