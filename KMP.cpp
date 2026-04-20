#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Function to compute the LPS array
vector<int> computeLPSArray(const std::string& pat) {
    int m = pat.length();
    vector<int> lps(m);
    
    // Length of the previous longest prefix suffix
    int len = 0; 
    // LPS[0] is always 0
    lps[0] = 0;  
    int i = 1;

    // calculates lps[i] for i = 1 to m-1
    while (i < m) {
        if (pat[i] == pat[len]) {
            len++;
            lps[i] = len;
            i++;
        } else {
            // Mismatch after len matches
            if (len != 0) {
                // This is the "rollback" step
                len = lps[len - 1];
                // Note: we do not increment i here
            } else {
                // If len is 0, no prefix matches, so lps[i] = 0
                lps[i] = 0;
                i++;
            }
        }
    }
    return lps;
}

vector<int> kmpSearch(const std::string& text, const std::string& pat, const std::vector<int>& lps) {
    vector<int> matches;
    int n = text.length();
    int m = pat.length();
    // index for text
    int i = 0; 
    // index for pattern
    int j = 0; 

    while (i < n) {
        if (text[i] == pat[j]) {
            i++;
            j++;
            if (j == m) {
                matches.push_back(i - j);
                j = lps[j - 1];
            }
        } else {
            if (j != 0) {
                j = lps[j - 1];
            } else {
                i++;
            }
        }
    }
    return matches;
}

int main() {
    
    string text = "ABABDABACDABABCABAB";
    string pattern = "ABABCABAB";
    vector<int> lps = computeLPSArray(pattern);

  
    cout << "Text:    \"" << text << "\"\n";
    cout << "Pattern: \"" << pattern << "\"\n";
    cout << "LPS:     ";
    for (size_t i = 0; i < lps.size(); i++) {
        cout << lps[i] << " ";
    }
    cout << endl;

    vector<int> matches = kmpSearch(text, pattern, lps);
    if (!matches.empty()) {
        cout << "Pattern found at index: ";
        for (int idx : matches) {
            cout << idx << " ";
        }
        cout << endl;
    } else {
        cout << "Pattern not found in text." << endl;
    }

    return 0;
}
