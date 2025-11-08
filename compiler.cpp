#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <experimental/filesystem>

using namespace std;
namespace fs = std::filesystem;

class SimpleCompiler {
private:
    string outputDir = "compiled_files";
    
public:
    SimpleCompiler() {
        if (!fs::exists(outputDir)) {
            fs::create_directory(outputDir);
        }
    }
    
    void compile(const string& sourceCode, const string& filename) {
       
        vector<string> tokens = tokenize(sourceCode);
        
       
        bool isValid = checkSyntax(sourceCode);
        
       
        string outputFile = outputDir + "/" + filename + ".compiled";
        ofstream file(outputFile);
        
        file << "=== COMPILED FILE ===" << endl;
        file << "Filename: " << filename << endl;
        file << "Tokens: " << tokens.size() << endl;
        file << "Valid: " << (isValid ? "Yes" : "No") << endl;
        file << "Source Code:" << endl;
        file << sourceCode << endl;
        
        file.close();
        
        cout << "Compiled successfully: " << outputFile << endl;
        cout << "Tokens: " << tokens.size() << endl;
        cout << "Valid syntax: " << (isValid ? "Yes" : "No") << endl;
    }
    
    vector<string> tokenize(const string& code) {
        vector<string> tokens;
        string token = "";
        
        for (char c : code) {
            if (isspace(c)) {
                if (!token.empty()) {
                    tokens.push_back(token);
                    token = "";
                }
            } else {
                token += c;
            }
        }
        
        if (!token.empty()) {
            tokens.push_back(token);
        }
        
        return tokens;
    }
    
    bool checkSyntax(const string& code) {
        int braces = 0;
        int parens = 0;
        
        for (char c : code) {
            if (c == '{') braces++;
            if (c == '}') braces--;
            if (c == '(') parens++;
            if (c == ')') parens--;
        }
        
        return (braces == 0 && parens == 0 && code.find("main") != string::npos);
    }
    
    void listFiles() {
        cout << "\n=== Compiled Files ===" << endl;
        for (const auto& entry : fs::directory_iterator(outputDir)) {
            cout << entry.path().filename() << endl;
        }
    }
};

int main() {
    SimpleCompiler compiler;
    string choice, filename, code, line;
    
    while (true) {
        cout << "\n=== Simple Compiler ===" << endl;
        cout << "1. Compile code" << endl;
        cout << "2. List files" << endl;
        cout << "3. Exit" << endl;
        cout << "Choice: ";
        cin >> choice;
        cin.ignore();
        
        if (choice == "1") {
            cout << "Enter filename: ";
            getline(cin, filename);
            
            cout << "Enter code (type 'END' on new line to finish):" << endl;
            code = "";
            while (getline(cin, line) && line != "END") {
                code += line + "\n";
            }
            
            compiler.compile(code, filename);
            
        } else if (choice == "2") {
            compiler.listFiles();
            
        } else if (choice == "3") {
            break;
        }
    }
    
    return 0;
}
