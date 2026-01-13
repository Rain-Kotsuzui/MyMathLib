#include "AutoDiff.h"
#include <cmath>
#include <utility>

AutoDiff::AutoDiff(EvalFunc eval,
                   GradFunc derive_rule,
                   bool is_const,
                   double val,
                   bool is_var,
                   std::string name,
                   std::shared_ptr<double> value_ptr)
    : _eval(std::move(eval)),
      _derive_rule(std::move(derive_rule)),
      _is_const(is_const),
      _const_val(val),
      _is_variable(is_var),
      _name(std::move(name)),
      _value_ptr(std::move(value_ptr)) {}
AutoDiff AutoDiff::Zero()
{
    return AutoDiff(
        []()
        { return 0.0; },
        [](const std::string &)
        { return AutoDiff::Zero(); },
        true, 0.0, false, "", nullptr);
}

AutoDiff AutoDiff::One()
{
    return AutoDiff(
        []()
        { return 1.0; },
        [](const std::string &)
        { return AutoDiff::Zero(); },
        true, 1.0, false, "", nullptr);
}

AutoDiff::AutoDiff() : AutoDiff(0.0) {}

AutoDiff::AutoDiff(double c)
{
    if (std::abs(c) < 1e-9)
    {
        *this = Zero();
        return;
    }
    if (std::abs(c - 1.0) < 1e-9)
    {
        *this = One();
        return;
    }

    _eval = [c]()
    { return c; };
    _derive_rule = [](const std::string &)
    { return AutoDiff::Zero(); };
    _is_const = true;
    _const_val = c;
    _is_variable = false;
    _value_ptr = nullptr;
}

AutoDiff AutoDiff::CreateVar(double val, const std::string &name)
{
    auto value_ptr = std::make_shared<double>(val);
    return AutoDiff(
        [value_ptr]()
        { return *value_ptr; },
        [name](const std::string &wrt_name)
        {
            return wrt_name == name ? AutoDiff::One() : AutoDiff::Zero();
        },
        false, 0.0, true, name, value_ptr);
}

double AutoDiff::eval() const { return _eval(); }

AutoDiff AutoDiff::derive(const std::string &var_name) const { return _derive_rule(var_name); }
AutoDiff AutoDiff::derive(const AutoDiff &var) const
{
    if (!var.is_variable())
    {
        throw std::invalid_argument("Can only derive with respect to a variable.");
    }
    return derive(var.get_name());
}

bool AutoDiff::is_zero() const { return _is_const && std::abs(_const_val) < 1e-9; }
bool AutoDiff::is_one() const { return _is_const && std::abs(_const_val - 1.0) < 1e-9; }
bool AutoDiff::is_const() const { return _is_const; }
bool AutoDiff::is_variable() const { return _is_variable; }
double AutoDiff::get_const_val() const { return _const_val; }
std::string AutoDiff::get_name() const { return _name; }

double AutoDiff::get_value() const
{
    if (!_is_variable)
    {
        throw std::runtime_error("Cannot get value from a non-variable!");
    }
    return *_value_ptr;
}
void AutoDiff::set_value(double new_val)
{
    if (!_is_variable)
    {
        throw std::runtime_error("Cannot set value on a non-variable!");
    }
    *_value_ptr = new_val;
}

AutoDiff operator+(const AutoDiff &lhs, const AutoDiff &rhs)
{
    if (lhs.is_zero())
        return rhs;
    if (rhs.is_zero())
        return lhs;
    if (lhs.is_const() && rhs.is_const())
        return AutoDiff(lhs.get_const_val() + rhs.get_const_val());

    return AutoDiff(
        [=]()
        { return lhs.eval() + rhs.eval(); },
        [=](const std::string &var_name)
        { return lhs.derive(var_name) + rhs.derive(var_name); },
        false, 0.0, false, "", nullptr);
}

AutoDiff operator-(const AutoDiff &lhs, const AutoDiff &rhs)
{
    if (rhs.is_zero())
        return lhs;
    if (lhs.is_const() && rhs.is_const())
        return AutoDiff(lhs.get_const_val() - rhs.get_const_val());

    return AutoDiff(
        [=]()
        { return lhs.eval() - rhs.eval(); },
        [=](const std::string &var_name)
        { return lhs.derive(var_name) - rhs.derive(var_name); },
        false, 0.0, false, "", nullptr);
}

AutoDiff operator*(const AutoDiff &lhs, const AutoDiff &rhs)
{
    if (lhs.is_zero() || rhs.is_zero())
        return AutoDiff::Zero();
    if (lhs.is_one())
        return rhs;
    if (rhs.is_one())
        return lhs;
    if (lhs.is_const() && rhs.is_const())
        return AutoDiff(lhs.get_const_val() * rhs.get_const_val());

    return AutoDiff(
        [=]()
        { return lhs.eval() * rhs.eval(); },
        [=](const std::string &var_name)
        { return lhs.derive(var_name) * rhs + lhs * rhs.derive(var_name); },
        false, 0.0, false, "", nullptr);
}

AutoDiff operator/(const AutoDiff &lhs, const AutoDiff &rhs)
{
    if (rhs.is_one())
        return lhs;
    if (lhs.is_const() && rhs.is_const())
    {
        if (std::abs(rhs.get_const_val()) < 1e-9)
        {
            throw std::runtime_error("Division by zero in constant expression!");
        }
        return AutoDiff(lhs.get_const_val() / rhs.get_const_val());
    }

    return AutoDiff(
        [=]()
        {
            double rhs_val = rhs.eval();
            if (std::abs(rhs_val) < 1e-9)
            {
                throw std::runtime_error("Runtime division by zero.");
            }
            return lhs.eval() / rhs_val;
        },
        [=](const std::string &var_name)
        {
            return (lhs.derive(var_name) * rhs - lhs * rhs.derive(var_name)) / (rhs * rhs);
        },
        false, 0.0, false, "", nullptr);
}



AutoDiff sin(const AutoDiff &u)
{
    if (u.is_const())
        return AutoDiff(std::sin(u.get_const_val()));

    return AutoDiff(
        [=]()
        { return std::sin(u.eval()); },
        [=](const std::string &var_name)
        { return cos(u) * u.derive(var_name); },
        false, 0.0, false, "", nullptr);
}
AutoDiff sinh(const AutoDiff &u)
{
    if (u.is_const())
        return AutoDiff(std::sinh(u.get_const_val()));

    return AutoDiff(
        [=]()
        { return std::sinh(u.eval()); },
        [=](const std::string &var_name)
        { return cosh(u) * u.derive(var_name); },
        false, 0.0, false, "", nullptr);
}


AutoDiff cos(const AutoDiff &u)
{
    if (u.is_const())
        return AutoDiff(std::cos(u.get_const_val()));

    return AutoDiff(
        [=]()
        { return std::cos(u.eval()); },
        [=](const std::string &var_name)
        { return AutoDiff(-1.0) * sin(u) * u.derive(var_name); },
        false, 0.0, false, "", nullptr);
}
AutoDiff cosh(const AutoDiff &u)
{
    if (u.is_const())
        return AutoDiff(std::cosh(u.get_const_val()));

    return AutoDiff(
        [=]()
        { return std::cosh(u.eval()); },
        [=](const std::string &var_name)
        { return sinh(u) * u.derive(var_name); },
        false, 0.0, false, "", nullptr);
}


AutoDiff exp(const AutoDiff &u)
{
    if (u.is_const())
        return AutoDiff(std::exp(u.get_const_val()));

    return AutoDiff(
        [=]()
        { return std::exp(u.eval()); },
        [=](const std::string &var_name)
        { return exp(u) * u.derive(var_name); },
        false, 0.0, false, "", nullptr);
}

AutoDiff log(const AutoDiff &u)
{
    if (u.is_const())
    {
        if (u.get_const_val() <= 0.0)
            throw std::runtime_error("Logarithm of non-positive number in constexpr!");
        return AutoDiff(std::log(u.get_const_val()));
    }
    double val = u.eval();
    if (val <= 0.0)
        throw std::runtime_error("Logarithm of non-positive number!");
    return AutoDiff(
        [=]()
        { return std::log(val); },
        [=](const std::string &var_name)
        { return u.derive(var_name) / u; },
        false, 0.0, false, "", nullptr);
}

AutoDiff pow(const AutoDiff &base, double exponent)
{
    if (exponent == 0.0)
        return AutoDiff::One();
    if (exponent == 1.0)
        return base;
    if (base.is_const())
        return AutoDiff(std::pow(base.get_const_val(), exponent));

    return AutoDiff(
        [=]()
        { return std::pow(base.eval(), exponent); },
        [=](const std::string &var_name)
        {
            return AutoDiff(exponent) * pow(base, exponent - 1.0) * base.derive(var_name);
        },
        false, 0.0, false, "", nullptr);
}