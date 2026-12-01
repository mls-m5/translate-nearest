

#include "levenshtein_distance.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>

// A line typed on the page: Module.readLine() of the gallery's shell, or a
// prompt() dialog without it. Null when the input ends. Free the result.
EM_ASYNC_JS(char *, webReadLine, (), {
    var line = Module.readLine ? await Module.readLine() : prompt('');
    return line === null ? 0 : stringToNewUTF8(line);
});
#endif


using namespace std;


vector<string> loadWordlist() {
    vector<string> wordlist;
    ifstream file("wordlist.txt");
    string word;
    while (file) {
        file >> word;
        // cout << "loading word " << word << endl;
        wordlist.push_back(word);
    }
    return wordlist;
}


string toLower(string data) {
    std::transform(data.begin(), data.end(), data.begin(), ::tolower);
    return data;
}


class Wordlist {
public:
    vector<string> wl;

    Wordlist() {
        wl = loadWordlist();
    }

    string translateWord(string word) {
        auto min = 10000;
        string nearestWord;
        for (auto w: wl) {
            auto dist = edit_distance(w, toLower(word));
            if (dist < min) {
                min = dist;
                nearestWord = w;
            }
        }

        return nearestWord;
    }

    vector <string> translateSentense(vector<string> input) {
        vector <string> output;
        for (auto w: input) {
            output.push_back(translateWord(w));
        }
        return output;
    }
};


int main(int argc, char *argv[]) {
    vector <string> inputWords;

    // auto wordlist = loadWordlist();
    Wordlist wordlist;
#ifdef __EMSCRIPTEN__
    // In the browser each line is read from the page (Module.readLine of
    // the gallery's shell, or a prompt() dialog) and translated as soon as
    // it is read, until the input ends.
    while (true) {
        char *text = webReadLine();
        if (!text) {
            break;
        }
        string line = text;
        free(text);
        istringstream lineStream(line);
        vector <string> lineWords;
        string word;
        while (lineStream >> word) {
            lineWords.push_back(word);
        }
        for (auto w: wordlist.translateSentense(lineWords)) {
            cout << w << " ";
        }
        cout << endl;
    }
    return 0;
#endif
    if (argc < 2) {
        // cout << "please input a word" << endl;
        while (cin && !cin.eof()) {
            string word;
            cin >> word;
            if (word.empty()) {
                continue;
            }
            inputWords.push_back(word);
        }
    }
    else {
        for (int i = 1; i < argc; ++i) {
            string word = argv[i];
            inputWords.push_back(word);
        }
    }

    // cout << "input: ";
    // for (auto w: inputWords) {
    //     cout << w << " ";
    // }
    // cout << endl;

    auto outputWords = wordlist.translateSentense(inputWords);


    // cout << "output: ";
    for (auto w: outputWords) {
        cout << w << " ";
    }
    cout << endl;
}