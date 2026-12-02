#include <algorithm>
#include <fstream>
#include <iterator>
#include <ranges>
#include <cctype>
#include <string>
#include "map_array.hpp"

#include "set_list.hpp"

using namespace std;

string to_lowercase(const string& str);
SetList<string> load_stopwords(istream& stopwords);
MapArray<string, int> count_words(istream& document, SetList<string>& stopwords);
void output_word_counts(MapArray<string, int>& word_counts, ostream& output);

int main() {
    ifstream stopwords_file{"stopwords.txt"};
    ifstream document{"sample_doc.txt"};
    ofstream output{"frequency.txt"};

    auto stopwords = load_stopwords(stopwords_file);
    auto word_counts = count_words(document, stopwords);
    output_word_counts(word_counts, output);
}

string to_lowercase(const string& str) {
    string result;
    transform(str.begin(), str.end(), back_inserter(result),
        [](unsigned char c) {
            return tolower(c);
        });
    return result;
}

SetList<string> load_stopwords(istream& stopwords) {
    SetList<string> S;

    for_each(
        istream_iterator<string>(stopwords),
        istream_iterator<string>(),
        [&](string word) {
            word = to_lowercase(word);
            S.insert(word);
        }
    );

    return S;
}

MapArray<string, int> count_words(istream& document, SetList<string>& stopwords) {
    MapArray<string, int> M;

    for_each(istream_iterator<string>(document),
             istream_iterator<string>(),
        [&](string word) {
            word = to_lowercase(word);

            if (!stopwords.contains(word)) {
                M[word]++;
            }
        });

    return M;
}

void output_word_counts(MapArray<string, int>& word_counts, ostream& output) {
    for (const auto& [word, count] : word_counts) {
        output << word << " " << count << '\n';
    }
}