#include <iostream>
#include <map>
#include <set>
#include <queue>
#include <vector>
#include <string>

// Splits 's' on every occurrence of 'delim' and returns the tokens.
// split("A B C", " ")     ->  {"A", "B", "C"}
// split("HI / THERE", " / ")  ->  {"HI", "THERE"}
std::vector<std::string> split(const std::string& s, const std::string& delim) {
    std::vector<std::string> tokens;
    size_t pos = 0, found;
    while ((found = s.find(delim, pos)) != std::string::npos) {
        tokens.push_back(s.substr(pos, found - pos));
        pos = found + delim.size();
    }
    tokens.push_back(s.substr(pos));
    return tokens;
}

// returns an uppercase version of this string,
// and all unknown characters kept
std::string normalize(const std::string& word) {
    std::string result;
    for (char c : word) {
        if (std::isalpha(c)) {
            result += std::toupper(c);
        }
        else {
            result += c;
        }
    }
    return result;
}

// Builds and returns the decode map by reversing the encode map.
// Every (letter -> code) entry becomes a (code -> letter) entry.
std::map<std::string, char> buildDecodeMap(const std::map<char, std::string>& encode) {
    std::map<std::string, char> decode;
    for (const auto& entry : encode) {
        decode[entry.second] = entry.first;
    }
    return decode;
}

// Encodes a plaintext string into Cybol.
std::string encodeMessage(const std::string& text,
                          const std::map<char, std::string>& encode) {
    std::string result;
    for (const char c: text) {
        // if this letter is ' ', append " "
        if (c == ' ') {
            result += " ";
        }
        // if this letter has another code, append it
        if (encode.count(c) > 0) {
            result += encode.at(c);
        }
        // if this char has no code, append itself
        else {
            result += c;
        }
    }
    return result;
}

// Decodes a Cybol word back into plaintext.
// assumptions: letters are max 4 length
// may misinterpret letter on first run
// symbol might not be in symbol set at all: passes through
std::string decodeWord(const std::string& cybol,
                          const std::map<std::string, char>& decode) {
    std::set <char> symbols;
    symbols.insert('\'');   symbols.insert('/'); symbols.insert('\\');
    symbols.insert('_');    symbols.insert('-'); symbols.insert('|');
    symbols.insert(',');    symbols.insert('='); symbols.insert('(');
    symbols.insert('<');    symbols.insert('['); symbols.insert('L');
    symbols.insert(')');    symbols.insert('.'); symbols.insert('*');
    symbols.insert(';');    symbols.insert('"'); symbols.insert('>');
    bool firstletter = true;
    char temp;
    std::string result = "";
    std::string thisletter = "";
    std::string prevletter = "";
    std::queue <char> correction;
    bool correctionHit = false;

    for (size_t i = 0; i < cybol.length(); i++) {
        const char c = cybol[i];
        if (symbols.count(c) > 0) {
            // have new valid char c
            // add to thisletter
            // is it all a letter yet?
            // check thisletter length. 
            // if isn't a letter yet and length is over 4, start correction
            thisletter += c;
            if (decode.count(thisletter) > 0) {
                // yes letter,
                // if not first letter, give temps to result
                // give to temp and prev
                // reset thisletter
                if (!firstletter) {
                    result += temp;
                }
                firstletter = false;
                temp = decode.at(thisletter);
                prevletter = thisletter;
                thisletter = "";
            }
            else if (thisletter.length() > 4) {
                // invalid case, give all thischars to correction
                // revert thisletter to prevletter
                // add again to thisletter until find at least one letter
                // and until correction is empty
                for (const char t : thisletter) {
                    correction.push(t);
                }
                thisletter = prevletter;
                while (!correction.empty()) {
                    thisletter += correction.front();
                    correction.pop();
                    if (decode.count(thisletter) > 0) {
                        // yes letter
                        // if another hit occurred in this correction, give temp to result
                        if (correctionHit) {
                            result += temp;
                        }
                        // overwrite temp and prev
                        // reset thisletter
                        // flip correctionHit to accept more chars after correction empty
                        temp = decode.at(thisletter);
                        prevletter = thisletter;
                        thisletter = "";
                        correctionHit = true;
                    }
                }
                // done with correction. if we didn't get anywhere, report corruption
                if (!correctionHit) {
                    return "corrupted input  :(";
                }
                correctionHit = false;
            }
        }
        // else if (c == ' ') {
        //     // catch hanging characters: update temp if final piece added is valid letter
        //     if (thisletter.length() != 0) {
        //         if (decode.count(prevletter + thisletter) > 0) {
        //             temp = decode.at(prevletter + thisletter);
        //         }
        //     }

        //     // catch hanging temp
        //     result += temp;

        //     // add that bad boy
        //     result += " ";
        // }
        else {
            result += c;
        }
    }

    // catch hanging characters: update temp if final piece added is valid letter
    if (thisletter.length() != 0) {
        if (decode.count(prevletter + thisletter) > 0) {
            temp = decode.at(prevletter + thisletter);
        }
    }

    // catch hanging temp
    result += temp;

    return result;
}

// wilhe@BlackBerry:...$ echo "sor new" | ./cybol encode | ./cybol decode
// corrupted input  :( NEW
// wilhe@BlackBerry:...$ echo "sot new" | ./cybol encode | ./cybol decode
// PC NEW
// wilhe@BlackBerry:...$ echo "sotto new" | ./cybol encode | ./cybol decode
// corrupted input  :( NEW
// wilhe@BlackBerry:...$ echo "voce" | ./cybol encode | ./cybol decode
// VOCE
// wilhe@BlackBerry:...$ echo "crispy" | ./cybol encode | ./cybol decode
// CRISPY
// wilhe@BlackBerry:...$ echo "wisp" | ./cybol encode | ./cybol decode
// WIP
// wilhe@BlackBerry:...$ echo "wisps" | ./cybol encode | ./cybol decode
// WISPS
// wilhe@BlackBerry:...$ echo "sk" | ./cybol encode | ./cybol decode
// P
// wilhe@BlackBerry:...$ echo "sc" | ./cybol encode | ./cybol decode
// P
// wilhe@BlackBerry:...$ echo "sd" | ./cybol encode | ./cybol decode
// P
// ................

// Decodes a Cybol string using decodeWord
std::string decodeMessage(const std::string& cybol,
                            const std::map<std::string, char>& decode) {
    // brrr
    // split Cybol by " " to get words. 
    // decode each word
    // reapply spaces after
    std::string result;
    std::vector<std::string> words;
    words = split(cybol, " ");
    // int ughcounter = 0;
    // for (const std::string& w : words) {
    //     std::cout << ughcounter;
    //     std::cout << ": " << w << "\n";
    //     ughcounter++;
    // }
    bool firstWord = true;

    for (const std::string& w : words) {
        if (!firstWord && w != "") {
            result += " ";
        }
        firstWord = false;
        if (w != "") {
            result += decodeWord(w, decode);
        }
    }

    return result;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " encode|decode\n";
        return 1;
    }

    std::map<char, std::string> encode;
    encode['A'] = "'/";   encode['B'] = "'\\_"; encode['C'] = "-|";
    encode['D'] = "-_";  encode['E'] = ",=";    encode['F'] = "(";
    encode['G'] = "<'";  encode['H'] = "['-"; encode['I'] = "L'";
    encode['J'] = "-)"; encode['K'] = "-/";  encode['L'] = "/_'";
    encode['M'] = "|..'";   encode['N'] = "_'|";   encode['O'] = "|-*";
    encode['P'] = "[."; encode['Q'] = ";-"; encode['R'] = "*-|";
    encode['S'] = "[,-";  encode['T'] = "|'";    encode['U'] = "_|";
    encode['V'] = "|-'"; encode['W'] = "<-";  encode['X'] = "*(";
    encode['Y'] = "\"/,"; encode['Z'] = ">.";

    std::map<std::string, char> decode = buildDecodeMap(encode);

    std::string line;
    std::getline(std::cin, line);

    // normalize input
    line = normalize(line);

    std::string mode = argv[1];
    if (mode == "encode") {
        std::cout << encodeMessage(line, encode) << "\n";
    } else if (mode == "decode") {
        std::cout << decodeMessage(line, decode) << "\n";
    } else {
        std::cerr << "Unknown mode: " << mode << "\n";
        return 1;
    }
    return 0;
}