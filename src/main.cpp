#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

const char* s = NULL;
int p = 0;

double get_g();
double get_e();
double get_t();
double get_d();
double get_p();
double get_parens();
double get_trig();
double get_n();

double get_n() {
    double val = 0;
    int old_p = p;
    while ('0' <= s[p] && s[p] <= '9') {
        val = val * 10 + s[p] - '0';
        p++;
    }

    if (s[p] == ',') {
        p++;
        int ten_deg = 10;
        while ('0' <= s[p] && s[p] <= '9') {
            val = val + (double)(s[p] - '0') / ten_deg;
            ten_deg *= 10;
            p++;
        }
    }

    assert(old_p != p);

    return val;
}

double get_trig() {
    double val = 0;
    if (strncmp(&s[p], "sin", 3) == 0) {
        p += 3;
        val = sin(get_p());
    } else if (strncmp(&s[p], "cos", 3) == 0) {
        p += 3;
        val = cos(get_p());
    } else if (strncmp(&s[p], "tan", 3) == 0) {
        p += 3;
        val = tan(get_p());
    } else if (strncmp(&s[p], "cot", 3) == 0) {
        p += 3;
        val = 1.0 / tan(get_p());
    } else if (strncmp(&s[p], "asin", 4) == 0) {
        p += 4;
        val = asin(get_p());
    } else if (strncmp(&s[p], "acos", 4) == 0) {
        p += 4;
        val = acos(get_p());
    } else if (strncmp(&s[p], "atan", 4) == 0) {
        p += 4;
        val = atan(get_p());
    } else if (strncmp(&s[p], "acot", 4) == 0) {
        p += 4;
        val = atan2(1.0, get_p());
    } else if (strncmp(&s[p], "sh", 2) == 0) {
        p += 2;
        val = sinh(get_p());
    } else if (strncmp(&s[p], "ch", 2) == 0) {
        p += 2;
        val = cosh(get_p());
    } else if (strncmp(&s[p], "th", 2) == 0) {
        p += 2;
        val = tanh(get_p());
    } else if (strncmp(&s[p], "cth", 3) == 0) {
        p += 3;
        p += 4;
        val = acos(get_p());
    } else if (strncmp(&s[p], "atan", 4) == 0) {
        p += 4;
        val = atan(get_p());
    } else if (strncmp(&s[p], "acot", 4) == 0) {
        p += 4;
        val = atan2(1.0, get_p());
    } else if (strncmp(&s[p], "sh", 2) == 0) {
        p += 2;
        val = sinh(get_p());
    } else if (strncmp(&s[p], "ch", 2) == 0) {
        p += 2;
        val = cosh(get_p());
    } else if (strncmp(&s[p], "th", 2) == 0) {
        p += 2;
        val = tanh(get_p());
    } else if (strncmp(&s[p], "cth", 3) == 0) {
        val = 1.0 / tanh(get_p());
    } else if (strncmp(&s[p], "ash", 3) == 0) {
        p += 3;
        val = asinh(get_p());
    } else if (strncmp(&s[p], "ach", 3) == 0) {
        p += 3;
        val = acosh(get_p());
    } else if (strncmp(&s[p], "ath", 3) == 0) {
        p += 3;
        val = atanh(get_p());
    } else if (strncmp(&s[p], "acth", 4) == 0) {
        p += 4;
        val = atanh(1.0 / get_p());
    } else if (strncmp(&s[p], "ln", 2) == 0) {
        p += 2;
        val = log(get_p());
    } else if (strncmp(&s[p], "log", 3) == 0) {
        p += 3;
        double base = get_parens();
        val = log(get_p()) / log(base);
    }

    return val;
}

double get_parens() {
    assert(s[p] == '(');
    p++;
    double val = get_e();
    assert(s[p] == ')');
    p++;

    return val;
}

double get_p() {
    double val = 0;

    bool neg_flag = false;
    if (s[p] == '-') {
        neg_flag = true;
        p++;
    }

    if (s[p] == '(') {
        val = get_parens();
    } else if ('a' <= s[p] && s[p] <= 'z') {
        val = get_trig();
    } else {
        val = get_n();
    }

    if (neg_flag)
        val *= -1;

    return val;
}

double get_d() {
    double val = get_p();
    while (s[p] == '^') {
        p++;
        double val2 = get_p();
        val = pow(val, val2);
    }
    return val;
}

double get_t() {
    double val = get_d();
    while (s[p] == '*' || s[p] == '/') {
        char op = s[p];
        p++;
        double val2 = get_d();
        if (op == '*')
            val *= val2;
        else
            val /= val2;
    }

    return val;
}

double get_e() {
    double val = get_t();
    while (s[p] == '+' || s[p] == '-') {
        char op = s[p];
        p++;
        double val2 = get_t();
        if (op == '+')
            val += val2;
        else
            val -= val2;
    }

    return val;
}

double get_g(const char* str) {
    s = str;
    p = 0;
    double val = get_e();
    assert(s[p] == '$');

    return val;
}

int main() {
    const char* a = "sin(3,14159265/2)$";
    printf("%g\n", get_g(a));
}
