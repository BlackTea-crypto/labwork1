#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <set>

using namespace std;

bool splitRule(const string& rule, string& left, string& right) {
    size_t pos = rule.find("->");
    if (pos == string::npos) {
        return false;
    }
    left = rule.substr(0, pos);
    right = rule.substr(pos + 2);
    left.erase(remove(left.begin(), left.end(), ' '), left.end());
    right.erase(remove(right.begin(), right.end(), ' '), right.end());
    return true;
}

bool isNonTerminal(char ch) {
    return isupper(ch) || ch == 'S' || ch == 'A' || ch == 'B' || ch == 'X' || ch == 'Y'; // можно расширить
}

int determineGrammarType(const vector<string>& rules) {
    bool isType3 = true;
    bool isType2 = true;
    bool isType1 = true;

    bool rightLinear = false;
    bool leftLinear = false;

    for (const string& rule : rules) {
        string left, right;
        if (!splitRule(rule, left, right)) {
            cerr << "Ошибка в правиле: " << rule << endl;
            return -1;
        }

        if (left.length() != 1 || !isNonTerminal(left[0])) {
            isType2 = false;
            isType3 = false;
        }

        if (isType3) {
            if (right.length() == 0) {
                isType3 = false;
            } else if (right.length() == 1) {
                if (isNonTerminal(right[0])) {
                    isType3 = false;
                } else {
                }
            } else if (right.length() == 2) {
                bool case1 = (!isNonTerminal(right[0]) && isNonTerminal(right[1]));
                bool case2 = (isNonTerminal(right[0]) && !isNonTerminal(right[1]));
                if (case1) {
                    rightLinear = true;
                } else if (case2) {
                    leftLinear = true;
                } else {
                    isType3 = false;
                }
            } else {
                isType3 = false;
            }
        }

        if (isType1) {
            if (right == "ε" || right.empty()) {
                if (left != "S") {
                    isType1 = false;
                }
            } else if (left.length() > right.length()) {
                isType1 = false;
            }
            bool hasNonTerminal = false;
            for (char ch : left) {
                if (isNonTerminal(ch)) {
                    hasNonTerminal = true;
                    break;
                }
            }
            if (!hasNonTerminal) {
                isType1 = false;
            }
        }
    }

    if (isType3 && rightLinear && leftLinear) {
        isType3 = false;
    }

    if (isType1) {
        bool hasEpsilonS = false;
        for (const string& rule : rules) {
            string left, right;
            splitRule(rule, left, right);
            if (left == "S" && (right == "ε" || right.empty())) {
                hasEpsilonS = true;
                break;
            }
        }
        if (hasEpsilonS) {
            for (const string& rule : rules) {
                string left, right;
                splitRule(rule, left, right);
                if (right.find('S') != string::npos) {
                    isType1 = false;
                    break;
                }
            }
        }
    }

    if (isType3) {
        return 3;
    } else if (isType2) {
        return 2;
    } else if (isType1) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    cout << "Введите количество правил грамматики: ";
    int n;
    cin >> n;
    cin.ignore();

    vector<string> rules;
    cout << "Введите правила в формате A->abc (используйте 'ε' для пустой строки):" << endl;
    for (int i = 0; i < n; ++i) {
        string rule;
        getline(cin, rule);
        rules.push_back(rule);
    }

    int type = determineGrammarType(rules);
    switch (type) {
        case 3:
            cout << "Грамматика регулярная." << endl;
            break;
        case 2:
            cout << "Грамматика контекстно-свободная." << endl;
            break;
        case 1:
            cout << "Грамматика контекстно-зависимая." << endl;
            break;
        case 0:
            cout << "Грамматика неограниченная." << endl;
            break;
        default:
            cout << "Ошибка при определении типа." << endl;
    }

    return 0;
}
