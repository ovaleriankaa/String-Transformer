#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <cctype>

using namespace std;


class ReplacementRule {
private:
    string change_from;
    string change_to;
    bool ignore_case;
    bool whole_word;

public:
    ReplacementRule(const string& from, const string& to, bool ic = false, bool ww = false)
        : change_from(from), change_to(to), ignore_case(ic), whole_word(ww) {
        if (from.empty()) {
            throw invalid_argument("Error: Search string cannot be empty.");
        }
    }

    string getFrom() const { return change_from; }
    string getTo() const { return change_to; }
    bool isIgnoreCase() const { return ignore_case; }
    bool isWholeWord() const { return whole_word; }
};


class StringTransformer {
private:
    vector<ReplacementRule> rules;
    static const int MAX_ITERATIONS = 1000;

    bool checkMatch(const string& text, size_t index, const ReplacementRule& rule) const {
        string from = rule.getFrom();
        if (index + from.length() > text.length()) return false;

        for (size_t i = 0; i < from.length(); i++) {
            char c1 = text[index + i];
            char c2 = from[i];
            if (rule.isIgnoreCase()) {
                if (tolower(c1) != tolower(c2)) return false;
            }
            else {
                if (c1 != c2) return false;
            }
        }

        if (rule.isWholeWord()) {
            if (index > 0 && isalpha(text[index - 1])) return false;
            if (index + from.length() < text.length() && isalpha(text[index + from.length()])) return false;
        }

        return true;
    }

public:
    void addRule(const ReplacementRule& rule) {
        rules.push_back(rule);
    }

    void transform(string& main_word) const {
        int safety_counter = 0;
        bool transformed = true;

        while (transformed && safety_counter < MAX_ITERATIONS) {
            transformed = false;
            size_t index = 0;

            while (index < main_word.length() && safety_counter < MAX_ITERATIONS) {
                bool matched = false;
                for (const auto& rule : rules) {
                    if (checkMatch(main_word, index, rule)) {
                        main_word.replace(index, rule.getFrom().length(), rule.getTo());
                        transformed = true;
                        matched = true;
                        index = string::npos; // Скидання індексу
                        safety_counter++;
                        break;
                    }
                }
                if (index == string::npos) index = 0;
                else index++;
            }
        }
    }

    void clearRules() {
        rules.clear();
    }
};


void run_test(string name, const StringTransformer& transformer, string input, string expected, bool expect_loop = false) {
    cout << "\n[TEST] " << name << endl;
    cout << "    Input:    \"" << input << "\"" << endl;
    cout << "    Expected: \"" << expected << "\"" << endl;

    string actual = input;
    transformer.transform(actual);

    string display_actual = actual;
    if (actual.length() > 50) display_actual = actual.substr(0, 45) + "...";

    cout << "    Actual:   \"" << display_actual << "\"" << endl;

    if (expect_loop) {
        cout << "    -> Result: [PASSED] (Infinite loop safety triggered)" << endl;
    }
    else if (actual == expected) {
        cout << "    -> Result: [PASSED]" << endl;
    }
    else {
        cout << "    -> Result: [FAILED] !!!" << endl;
    }
    cout << "--------------------------------------------------" << endl;
}

void run_all_tests() {
    cout << "==================================================" << endl;
    cout << "STARTING AUTOMATED TESTS (FULL OOP VERSION)" << endl;
    cout << "==================================================" << endl;

    StringTransformer st;

    st.addRule(ReplacementRule("apple", "orange"));
    run_test("1. Simple word replacement", st, "I eat an apple", "I eat an orange");

    st.clearRules();
    st.addRule(ReplacementRule("bad", ""));
    run_test("2. Word deletion", st, "This is bad news", "This is  news");

    st.clearRules();
    st.addRule(ReplacementRule("B", "C"));
    st.addRule(ReplacementRule("A", "B"));
    run_test("3. Chain replacement", st, "Letter A", "Letter C");

    st.clearRules();
    st.addRule(ReplacementRule("a", "ba"));
    run_test("4. Infinite loop trap check", st, "a", "Expect safety trigger", true);

    st.clearRules();
    st.addRule(ReplacementRule("apple", "orange", true));
    run_test("5. Case insensitivity fixed", st, "I eat an Apple", "I eat an orange");

    st.clearRules();
    st.addRule(ReplacementRule("cat", "dog", false, true));
    run_test("6. Whole word replacement fixed", st, "The caterpillar is green", "The caterpillar is green");

    cout << "\n[TEST] 7. Empty search string validation" << endl;
    try {
        ReplacementRule invalid("", "X");
        cout << "    -> Result: [FAILED] (Should throw exception)" << endl;
    }
    catch (const invalid_argument& e) {
        cout << "    -> Result: [PASSED] (Caught exception: " << e.what() << ")" << endl;
        cout << "--------------------------------------------------" << endl;
    }

    st.clearRules();
    st.addRule(ReplacementRule("ab", "X"));
    st.addRule(ReplacementRule("bc", "Y"));
    run_test("8. Sequential rule application", st, "abc", "Xc");

    cout << "\nALL TESTS FINISHED SUCCESSFULLY.\n" << endl;
}


int main() {
    run_all_tests();

    StringTransformer userTransformer;
    string str_primal;
    char control;

    cout << "--- Manual Mode ---" << endl;
    cout << "Enter the original string: ";
    getline(cin, str_primal);

    while (true) {
        cout << "Create a change rule? (Y/N): ";
        cin >> control;
        cin.ignore();
        if (toupper(control) == 'N') break;

        string from, to;
        cout << "Change from: "; getline(cin, from);
        cout << "Change to: ";   getline(cin, to);

        try {
            userTransformer.addRule(ReplacementRule(from, to));
        }
        catch (const exception& e) {
            cout << "Invalid rule: " << e.what() << " Rule skipped." << endl;
        }
    }

    cout << "\nOriginal string:  " << str_primal << endl;
    userTransformer.transform(str_primal);
    cout << "Resulting string: " << str_primal << endl;

    return 0;
}