#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

// gcd function
long long gcd(long long a, long long b) {
    while (b != 0) {
        long long t = b;
        b = a % b;
        a = t;
    }
    return a < 0 ? -a : a;
}

// convert string in base `base` to integer
long long baseToInt(string s, int base) {
    long long val = 0;
    for (char c : s) {
        int digit;
        if (c >= '0' && c <= '9') digit = c - '0';
        else if (c >= 'a' && c <= 'z') digit = 10 + (c - 'a');
        else if (c >= 'A' && c <= 'Z') digit = 10 + (c - 'A');
        else digit = 0;
        val = val * base + digit;
    }
    return val;
}

// Lagrange interpolation at x=0 (exact)
long long lagrangeAtZero(long long x[], long long y[], int k) {
    long long num = 0, den = 1;
    for (int i = 0; i < k; i++) {
        long long term_num = y[i];
        long long term_den = 1;

        for (int j = 0; j < k; j++) {
            if (i == j) continue;
            term_num *= -x[j];
            term_den *= (x[i] - x[j]);
            long long g = gcd(term_num, term_den);
            if (g != 0) {
                term_num /= g;
                term_den /= g;
            }
        }

        num = num * term_den + term_num * den;
        den = den * term_den;
        long long g = gcd(num, den);
        if (g != 0) {
            num /= g;
            den /= g;
        }
    }
    return num / den;
}

// Wrong key (float)
double lagrangeAtZeroFloat(long long x[], long long y[], int k) {
    double secret = 0.0;
    for (int i = 0; i < k; i++) {
        double term = (double)y[i];
        for (int j = 0; j < k; j++) {
            if (i == j) continue;
            term *= (- (double)x[j]) / ((double)x[i] - (double)x[j]);
        }
        secret += term;
    }
    return secret;
}

int main() {

      string json = R"({
        "keys": {
            "n": 4,
            "k": 3
        },
        "1": {
            "base": "10",
            "value": "4"
        },
        "2": {
            "base": "2",
            "value": "111"
        },
        "3": {
            "base": "10",
            "value": "12"
        },
        "6": {
            "base": "4",
            "value": "213"
        }
    })";

    // Extract n and k
    int n = 0, k = 0;
    size_t pos_n = json.find("\"n\"");
    if (pos_n != string::npos) {
        sscanf(json.c_str() + pos_n, "\"n\": %d", &n);
    }
    size_t pos_k = json.find("\"k\"");
    if (pos_k != string::npos) {
        sscanf(json.c_str() + pos_k, "\"k\": %d", &k);
    }

    long long x[100], y[100];
    int count = 0;

    // Extract shares manually
   // Extract shares manually
for (size_t pos = 0; pos < json.size(); ) {
    pos = json.find("\"", pos);
    if (pos == string::npos) break;
    size_t end = json.find("\"", pos + 1);
    if (end == string::npos) break;
    string key = json.substr(pos + 1, end - pos - 1);

    if (isdigit(key[0])) {
        int xi = stoi(key);

        size_t bpos = json.find("\"base\"", end);
        size_t bq1 = json.find("\"", bpos + 6);
        size_t bq2 = json.find("\"", bq1 + 1);
        string baseStr = json.substr(bq1 + 1, bq2 - bq1 - 1);
        int base = stoi(baseStr);

        size_t vpos = json.find("\"value\"", bq2);
        size_t vq1 = json.find("\"", vpos + 7);
        size_t vq2 = json.find("\"", vq1 + 1);
        string value = json.substr(vq1 + 1, vq2 - vq1 - 1);

        x[count] = xi;
        y[count] = baseToInt(value, base);
        count++;
        pos = vq2;
    } else {
        pos = end + 1;
    }
}


    // Take first k shares
    double wrongKey = lagrangeAtZeroFloat(x, y, k);
    long long secretKey = lagrangeAtZero(x, y, k);

    cout << "Wrong key (float): " << wrongKey << "\n";
    cout << "Secret key (int): " << secretKey << "\n";

    return 0;
} 