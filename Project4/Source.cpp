#include <iostream>

class fractions {
private:
    int num = 1;
    int den = 1;
    int whole = 0;

    int normalize(fractions& f) {
        int n = f.get_number();

        if (f.get_numerator() == 0) {
            f.set_number(n + 1);
            f.set_denominator(0);
            return 0;
        }

        if (f.get_numerator() < f.get_denominator()) {
            if (f.get_numerator() < 0) {

                if (-f.get_numerator() < f.get_denominator())
                    return 0;

                if (f.get_denominator() < 0)
                    f.set_denominator(-f.get_denominator());

                f.set_numerator(f.get_numerator() + f.get_denominator());
                f.set_number(n - 1);

                return normalize(f);
            }
            return 0;
        }

        f.set_numerator(f.get_numerator() - f.get_denominator());
        f.set_number(n + 1);
        return normalize(f);
    }

    void simplify(fractions& f) {
        bool changed = true;

        while (changed) {
            changed = false;

            if (f.get_numerator() % 2 == 0 && f.get_denominator() % 2 == 0) {
                f.set_numerator(f.get_numerator() / 2);
                f.set_denominator(f.get_denominator() / 2);
                changed = true;
            }
            else if (f.get_numerator() % 3 == 0 && f.get_denominator() % 3 == 0) {
                f.set_numerator(f.get_numerator() / 3);
                f.set_denominator(f.get_denominator() / 3);
                changed = true;
            }
        }
    }

    void toImproper(fractions& f) {
        int w = f.get_number();

        if (w > 0) {
            f.set_numerator(f.get_denominator() * w + f.get_numerator());
            f.set_number(0);
        }
        else if (w < 0) {
            f.set_numerator(f.get_denominator() * w - f.get_numerator());
            f.set_number(0);
        }
    }

public:
    fractions() {}

    fractions(int n, int d) {
        num = n;
        den = d;
    }

    fractions(int w, int n, int d) {
        whole = w;
        num = n;
        den = d;
    }

    fractions(const fractions& f) {
        whole = f.whole;
        num = f.num;
        den = f.den;
    }

    void set_number(int v) { whole = v; }
    void set_numerator(int v) { num = v; }
    void set_denominator(int v) { den = v; }

    int get_number() { return whole; }
    int get_numerator() { return num; }
    int get_denominator() { return den; }

    void print() {
        if (whole != 0)
            std::cout << whole << " ";

        if (num != 0 && den != 0)
            std::cout << num << "\\" << den;
    }

    fractions add(fractions f) {
        fractions result;

        toImproper(*this);
        toImproper(f);

        if (den == f.get_denominator()) {
            result.set_numerator(num + f.get_numerator());
            result.set_denominator(den);
        }
        else {
            result.set_numerator(num * f.get_denominator() + f.get_numerator() * den);
            result.set_denominator(den * f.get_denominator());
        }

        simplify(result);

        if (result.get_numerator() >= result.get_denominator() || result.get_numerator() < 0)
            normalize(result);

        return result;
    }

    fractions sub(fractions f) {
        fractions result;

        toImproper(*this);
        toImproper(f);

        if (den == f.get_denominator()) {
            result.set_numerator(f.get_numerator() - num);
            result.set_denominator(den);
        }
        else {
            result.set_numerator(num * f.get_denominator() - f.get_numerator() * den);
            result.set_denominator(den * f.get_denominator());
        }

        simplify(result);

        if (result.get_numerator() >= result.get_denominator() || result.get_numerator() < 0)
            normalize(result);

        return result;
    }

    fractions mul(fractions f) {
        fractions result;

        toImproper(*this);
        toImproper(f);

        result.set_numerator(num * f.get_numerator());
        result.set_denominator(den * f.get_denominator());

        simplify(result);

        if (result.get_numerator() >= result.get_denominator() || result.get_numerator() < 0)
            normalize(result);

        return result;
    }

    fractions div(fractions f) {
        fractions result;

        toImproper(*this);
        toImproper(f);

        result.set_numerator(num * f.get_denominator());
        result.set_denominator(den * f.get_numerator());

        simplify(result);

        if (result.get_numerator() >= result.get_denominator() || result.get_numerator() < 0)
            normalize(result);

        return result;
    }

    void operator=(fractions f) {
        whole = f.whole;
        num = f.num;
        den = f.den;
    }

    fractions operator+(fractions f) { return add(f); }
    fractions operator-(fractions f) { return sub(f); }
    fractions operator*(fractions f) { return mul(f); }
    fractions operator/(fractions f) { return div(f); }

    bool operator==(fractions f) {
        return whole == f.whole && num == f.num && den == f.den;
    }

    bool operator!=(fractions f) {
        return !(*this == f);
    }

    bool operator>(fractions f) {
        fractions a = *this;
        fractions b = f;

        if (a.den != b.den) {
            a.num *= b.den;
            b.num *= a.den;
            a.den *= b.den;
            b.den *= a.den;
        }

        return a.whole >= b.whole && a.num > b.num;
    }

    bool operator<(fractions f) {
        return !(*this >= f);
    }

    bool operator>=(fractions f) {
        return (*this > f) || (*this == f);
    }

    bool operator<=(fractions f) {
        return (*this < f) || (*this == f);
    }
};

int main() {
    fractions a(1, 3), b(2, 4);
    return 0;
}