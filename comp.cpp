#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <comp.cpp:7:21: error: 'filesystem' is not a namespace-name; did you mean 'system'?
using namespace std;

vector<string> tokenize(const string &code) {
    vector<string> tokens;
    string t;
    for (char c : code) {
        if (isspace(c)) {
            if (!t.empty()) {
                tokens.push_back(t);
                t.clear();
            }
        } else {
            t += c;
        }
    }
    if (!t.empty()) tokens.push_back(t);
    return tokens;
}

bool checkSyntax(const string &code) {
    int braces=0, parens=0;
    for (char c : code) {
        if (c=='{') braces++;
        else if (c=='}') braces--;
        else if (c=='(') parens++;
        else if (c==')') parens--;
    }
    return braces==0 && parens==0 && code.find("main")!=string::npos;
}

int main() {
    string outDir = "compiled_files";
    if (!fs::exists(outDir)) {
        fs::create_directory(outDir);
    }

    while (true) {
        cout << "\n1. Compile\n2. List files\n3. Exit\nChoice: ";
        int ch;
        cin >> ch;
        cin.ignore();

        if (ch == 1) {
            string fname, code, line;
            cout << "Filename: ";
            getline(cin, fname);

            cout << "Enter code (type END on its own line to stop):\n";
            while (getline(cin, line) && line != "END") {
                code += line + "\n";
            }

            auto tokens = tokenize(code);
            bool ok = checkSyntax(code);

            string outFile = outDir + "/" + fname + ".compiled";
            ofstream fout(outFile);
            fout << "Compiled file: " << fname << "\n";
            fout << "Tokens: " << tokens.size() << "\n";
            fout << "Valid: " << (ok ? "yes" : "no") << "\n\n";
            fout << code << "\n";
            fout.close();

            cout << "Saved -> " << outFile << "\n";

        } else if (ch == 2) {
            cout << "\nCompiled files:\n";
            for (auto &p : fs::directory_iterator(outDir)) {
                cout << "- " << p.path().filename().string() << "\n";
            }
        } else {
            break;
        }
    }
}
