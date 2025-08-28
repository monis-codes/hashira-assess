#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <cmath>
#include <stdexcept>
#include <fstream>
#include "json.hpp"

using json = nlohmann::json;
using namespace std;

long long string_to_decimal(const string& s, int base) {
    if (base < 2 || base > 16) {
        throw invalid_argument("Base must be between 2 and 16.");
    }
    long long decimal_value = 0;
    long long power = 1;

    for (int i = s.length() - 1; i >= 0; --i) {
        int digit;
        char c = s[i];
        if (c >= '0' && c <= '9') {
            digit = c - '0';
        } else if (c >= 'a' && c <= 'f') {
            digit = c - 'a' + 10;
        } else if (c >= 'A' && c <= 'F') {
            digit = c - 'A' + 10;
        } else {
            throw invalid_argument("Invalid character in value string.");
        }

        if (digit >= base) {
            throw invalid_argument("Digit value exceeds base.");
        }

        decimal_value += digit * power;
        power *= base;
    }
    return decimal_value;
}

vector<pair<int, long long>> get_coordinates(const json& j) {
    int n = j["keys"]["n"];
    vector<pair<int, long long>> points;

    for (int i = 1; i <= n; ++i) {
        string key_str = to_string(i);
        int base = stoi(j[key_str]["base"].get<string>());
        string value_str = j[key_str]["value"].get<string>();

        try {
            long long y = string_to_decimal(value_str, base);
            points.push_back({i, y});
            cout << "Point " << i << ": x = " << i << ", y = " << y << endl;
        } catch (const std::exception& e) {
            cerr << "Error converting value for key " << i << ": " << e.what() << endl;
            // Depending on the problem specification, you might want to return an empty vector or exit here
        }
    }
    return points;
}

long double lagrange_interpolation(const vector<pair<int, long long>>& points, int k) {
    long double C = 0.0;

    for (int j = 0; j < k; ++j) {
        long double y_j = (long double)points[j].second;
        long double product_term = 1.0;

        for (int i = 0; i < k; ++i) {
            if (i == j) {
                continue;
            }
            long double x_i = (long double)points[i].first;
            long double x_j = (long double)points[j].first;

            product_term *= (-x_i) / (x_j - x_i);
        }

        C += y_j * product_term;
    }
    return C;
}

int main() {
    string json_data = R"(
    {
        "keys": {
            "n": 10,
            "k": 7
        },
        "1": {
            "base": "6",
            "value": "13444211440455345511"
        },
        "2": {
            "base": "15",
            "value": "aed7015a346d63"
        },
        "3": {
            "base": "15",
            "value": "6aeeb69631c227c"
        },
        "4": {
            "base": "16",
            "value": "e1b5e05623d881f"
        },
        "5": {
            "base": "8",
            "value": "316034514573652620673"
        },
        "6": {
            "base": "3",
            "value": "2122212201122002221120200210011020220200"
        },
        "7": {
            "base": "3",
            "value": "20120221122211000100210021102001201112121"
        },
        "8": {
            "base": "6",
            "value": "20220554335330240002224253"
        },
        "9": {
            "base": "12",
            "value": "45153788322a1255483"
        },
        "10": {
            "base": "7",
            "value": "1101613130313526312514143"
        }
    })";

    json j;
    ifstream json_file("data.json");
    if (json_file.is_open()) {
        try {
            json_file >> j;
            cout << "Successfully loaded data from 'data.json'." << endl;
        } catch (const json::parse_error& e) {
            cerr << "Error parsing 'data.json': " << e.what() << endl;
            cerr << "Falling back to hardcoded test case." << endl;
            j = json::parse(json_data);
        }
    } else {
        cerr << "Could not open 'data.json'. Falling back to hardcoded test case." << endl;
        j = json::parse(json_data);
    }

    int k = j["keys"]["k"];
    cout << "Minimum required (k): " << k << endl;

    vector<pair<int, long long>> points = get_coordinates(j);

    long double C = lagrange_interpolation(points, k);

    cout << "\nCalculated constant C (P(0)): " << fixed << C << endl;

    return 0;
}
