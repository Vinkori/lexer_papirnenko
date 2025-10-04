#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <regex>

using namespace std;

enum TokenType {
    NUMBER, FLOAT_NUM, HEX_NUM,
    STRING, CHAR,
    PREPROCESSOR, COMMENT,
    KEYWORD, OPERATOR, PUNCTUATION,
    IDENTIFIER, ERROR, UNKNOWN
};

struct Token {
    string value;
    TokenType type;
};

vector<string> keywords = {
    "using", "namespace", "class", "static", "void", "int", "double",
    "string", "char", "bool", "true", "false", "if", "else", "return",
    "for", "while", "do", "switch", "case", "break", "continue", "public",
    "private", "protected", "new", "null", "this"
};

vector<string> operators_list = {
    "+", "-", "*", "/", "%", "=", "==", "!=", "<", ">", "<=", ">=",
    "&&", "||", "!", "++", "--", "+="
};

vector<char> punctuation_list = {
    ';', ',', '.', '(', ')', '{', '}', '[', ']'
};

bool isKeyword(const string& s) {
    for (auto& k : keywords) if (s == k) return true;
    return false;
}

bool isOperator(const string& s) {
    for (auto& o : operators_list) if (s == o) return true;
    return false;
}

bool isPunctuation(char c) {
    for (auto p : punctuation_list) if (c == p) return true;
    return false;
}

TokenType classify(const string& word) {
    if (regex_match(word, regex("0x[0-9A-Fa-f]+"))) return HEX_NUM;
    if (regex_match(word, regex("[0-9]+\\.[0-9]+"))) return FLOAT_NUM;
    if (regex_match(word, regex("[0-9]+"))) return NUMBER;
    if (regex_match(word, regex("\".*\""))) return STRING;
    if (regex_match(word, regex("\'.\'"))) return CHAR;
    if (word[0] == '#' && word.size() > 1) return PREPROCESSOR;
    if (isKeyword(word)) return KEYWORD;
    if (isOperator(word)) return OPERATOR;
    return IDENTIFIER;
}

vector<Token> tokenize(const string& code) {
    vector<Token> tokens;

    regex token_regex(R"(#\w+|//.*?$|/\*[\s\S]*?\*/|0x[0-9A-Fa-f]+|\d+\.\d+|\d+|\".*?\"|\'.*?\'|==|!=|<=|>=|\+\+|--|\+=|&&|\|\||[;,.()\[\]{}<>+\-*/%=!]|[A-Za-z_]\w*)",
        regex::ECMAScript);

    regex comment_single("//.*");
    regex comment_multi("/\\*[\\s\\S]*?\\*/");

    auto begin = sregex_iterator(code.begin(), code.end(), token_regex);
    auto end = sregex_iterator();

    size_t lastPos = 0;

    for (auto it = begin; it != end; ++it) {
        string t = it->str();
        size_t startPos = it->position();

        // Перевірка на нерозпізнані символи між токенами
        if (startPos > lastPos) {
            string errorSegment = code.substr(lastPos, startPos - lastPos);
            for (char c : errorSegment) {
                if (!isspace((unsigned char)c)) {
                    tokens.push_back({ string(1, c), ERROR });
                }
            }
        }

        if (regex_match(t, comment_single) || regex_match(t, comment_multi)) {
            tokens.push_back({ t, COMMENT });
        }
        else if (isPunctuation(t[0]) && t.size() == 1) {
            tokens.push_back({ t, PUNCTUATION });
        }
        else {
            tokens.push_back({ t, classify(t) });
        }

        lastPos = startPos + t.size();
    }

    // Додатково перевірка після останнього токена
    if (lastPos < code.size()) {
        string errorSegment = code.substr(lastPos);
        for (char c : errorSegment) {
            if (!isspace((unsigned char)c)) {
                tokens.push_back({ string(1, c), ERROR });
            }
        }
    }

    return tokens;
}

string typeToString(TokenType t) {
    switch (t) {
    case NUMBER: return "NUMBER";
    case FLOAT_NUM: return "FLOAT";
    case HEX_NUM: return "HEX_NUMBER";
    case STRING: return "STRING";
    case CHAR: return "CHAR";
    case PREPROCESSOR: return "PREPROCESSOR";
    case COMMENT: return "COMMENT";
    case KEYWORD: return "KEYWORD";
    case OPERATOR: return "OPERATOR";
    case PUNCTUATION: return "PUNCTUATION";
    case IDENTIFIER: return "IDENTIFIER";
    case ERROR: return "ERROR";
    default: return "UNKNOWN";
    }
}

int main() {
    string filename;
    cout << "Write a path to a C# file or its name: ";
    getline(cin, filename);

    ifstream file(filename);
    if (!file) {
        cerr << "Could not find the file: " << filename << endl;
        return 1;
    }

    stringstream buffer;
    buffer << file.rdbuf();
    string code = buffer.str();

    vector<Token> tokens = tokenize(code);
    for (auto& token : tokens) {
        cout << "<" << token.value << ", " << typeToString(token.type) << ">" << endl;
    }

    return 0;
}
