#include "AutoDiff.h"
#include <cmath>

AutoDiff::AutoDiff(EvalFunc eval, GradFunc derive_rule, bool is_const, double val)
    : _eval(eval), _derive_rule(derive_rule), _is_const(is_const), _const_val(val) {}

AutoDiff AutoDiff::Zero() {
    return AutoDiff(
        [](double) { return 0.0; },
        []() { return AutoDiff::Zero(); },
        true, 0.0
    );
}

AutoDiff AutoDiff::One() {
    return AutoDiff(
        [](double) { return 1.0; },
        []() { return AutoDiff::Zero(); },
        true, 1.0
    );
}

AutoDiff::AutoDiff() : AutoDiff(0.0) {}

AutoDiff::AutoDiff(double c) {
    if (std::abs(c) < 1e-9) { *this = Zero(); return; }
    if (std::abs(c - 1.0) < 1e-9) { *this = One(); return; }

    _eval = [c](double) { return c; };
    _derive_rule = []() { return AutoDiff::Zero(); };
    _is_const = true;
    _const_val = c;
}

AutoDiff AutoDiff::Var() {
    return AutoDiff(
        [](double x) { return x; },
        []() { return AutoDiff::One(); },
        false, 0.0
    );
}

double AutoDiff::operator()(double x) const { return _eval(x); }
double AutoDiff::val(double x) const { return _eval(x); }

AutoDiff AutoDiff::derive() const { return _derive_rule(); }

AutoDiff AutoDiff::derive(int order) const {
    if (order == 0) return *this;
    if (is_zero()) return AutoDiff::Zero();
    return derive().derive(order - 1);
}

bool AutoDiff::is_zero() const { return _is_const && std::abs(_const_val) < 1e-9; }
bool AutoDiff::is_one() const { return _is_const && std::abs(_const_val - 1.0) < 1e-9; }
bool AutoDiff::is_const() const { return _is_const; }
double AutoDiff::get_const_val() const { return _const_val; }


AutoDiff operator+(const AutoDiff& lhs, const AutoDiff& rhs) {
    if (lhs.is_zero()) return rhs;
    if (rhs.is_zero()) return lhs;
    if (lhs.is_const() && rhs.is_const()) return AutoDiff(lhs.get_const_val() + rhs.get_const_val());

    return AutoDiff(
        [=](double x) { return lhs.val(x) + rhs.val(x); },
        [=]() { return lhs.derive() + rhs.derive(); },
        false, 0.0
    );
}

AutoDiff operator-(const AutoDiff& lhs, const AutoDiff& rhs) {
    if (rhs.is_zero()) return lhs;
    if (lhs.is_zero()) return AutoDiff(-1.0) * rhs;
    if (lhs.is_const() && rhs.is_const()) return AutoDiff(lhs.get_const_val() - rhs.get_const_val());

    return AutoDiff(
        [=](double x) { return lhs.val(x) - rhs.val(x); },
        [=]() { return lhs.derive() - rhs.derive(); },
        false, 0.0
    );
}

AutoDiff operator*(const AutoDiff& lhs, const AutoDiff& rhs) {
    if (lhs.is_zero() || rhs.is_zero()) return AutoDiff::Zero();
    if (lhs.is_one()) return rhs;
    if (rhs.is_one()) return lhs;
    if (lhs.is_const() && rhs.is_const()) return AutoDiff(lhs.get_const_val() * rhs.get_const_val());

    return AutoDiff(
        [=](double x) { return lhs.val(x) * rhs.val(x); },
        [=]() { return lhs.derive() * rhs + lhs * rhs.derive(); },
        false, 0.0
    );
}

AutoDiff operator/(const AutoDiff& lhs, const AutoDiff& rhs) {
    if (lhs.is_zero()) return AutoDiff::Zero();
    if (rhs.is_one()) return lhs;
    if (lhs.is_const() && rhs.is_const()) return AutoDiff(lhs.get_const_val() / rhs.get_const_val());

    return AutoDiff(
        [=](double x) { return lhs.val(x) / rhs.val(x); },
        [=]() { 
            // 导数逻辑：使用 quotient rule
            return (lhs.derive() * rhs - lhs * rhs.derive()) / (rhs * rhs); 
        },
        false, 0.0
    );
}


AutoDiff sin(const AutoDiff& u) {
    if (u.is_zero()) return AutoDiff::Zero();
    if (u.is_const()) return AutoDiff(std::sin(u.get_const_val()));

    return AutoDiff(
        [=](double x) { return std::sin(u.val(x)); },
        [=]() { return cos(u) * u.derive(); }, // chain rule
        false, 0.0
    );
}

AutoDiff cos(const AutoDiff& u) {
    if (u.is_zero()) return AutoDiff::One();
    if (u.is_const()) return AutoDiff(std::cos(u.get_const_val()));

    return AutoDiff(
        [=](double x) { return std::cos(u.val(x)); },
        [=]() { return AutoDiff::Zero() - sin(u) * u.derive(); },
        false, 0.0
    );
}

AutoDiff exp(const AutoDiff& u) {
    if (u.is_zero()) return AutoDiff::One();
    if (u.is_const()) return AutoDiff(std::exp(u.get_const_val()));

    return AutoDiff(
        [=](double x) { return std::exp(u.val(x)); },
        [=]() { return exp(u) * u.derive(); }, 
        false, 0.0
    );
}

AutoDiff log(const AutoDiff& u) {
    if (u.is_one()) return AutoDiff::Zero();
    if (u.is_const()) return AutoDiff(std::log(u.get_const_val()));

    return AutoDiff(
        [=](double x) { return std::log(u.val(x)); },
        [=]() { return u.derive() / u; },
        false, 0.0
    );
}

AutoDiff pow(const AutoDiff& base, double exponent) {
    if (exponent == 0.0) return AutoDiff::One();
    if (exponent == 1.0) return base;
    if (base.is_const()) return AutoDiff(std::pow(base.get_const_val(), exponent));

    return AutoDiff(
        [=](double x) { return std::pow(base.val(x), exponent); },
        [=]() { 
            return AutoDiff(exponent) * pow(base, exponent - 1.0) * base.derive(); 
        },
        false, 0.0
    );
}