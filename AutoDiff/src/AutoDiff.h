#pragma once

#include <functional>
#include <iostream>
#include <string>
#include <memory>
#include <stdexcept>

#define Var(name, initial_value) AutoDiff name = AutoDiff::CreateVar(initial_value, #name)

class AutoDiff {
public:
    using EvalFunc = std::function<double()>;
    using GradFunc = std::function<AutoDiff(const std::string&)>;

private:
    EvalFunc _eval;
    GradFunc _derive_rule;

    bool _is_const;
    double _const_val;

    bool _is_variable;
    std::string _name;
    std::shared_ptr<double> _value_ptr; 

    AutoDiff(EvalFunc eval, GradFunc derive_rule, bool is_const, double val, bool is_var, std::string name, std::shared_ptr<double> value_ptr);

public:
    AutoDiff();
    AutoDiff(double c);

    static AutoDiff CreateVar(double val, const std::string& name);
    static AutoDiff Zero();
    static AutoDiff One();

    double eval() const;

    AutoDiff derive(const std::string& var_name) const;
    AutoDiff derive(const AutoDiff& var) const; 
    template<typename... Vars>
    AutoDiff derive(const AutoDiff& first_var, const Vars&... rest_vars) const;
    
    AutoDiff derive() const;
    template<typename... Args>
    AutoDiff derive(const AutoDiff& var, int order, const Args&... rest) const;
   
    bool is_zero() const;
    bool is_one() const;
    bool is_const() const;
    bool is_variable() const;
    double get_const_val() const;
    std::string get_name() const;
    double get_value() const;
    void set_value(double new_val); 

    friend AutoDiff operator+(const AutoDiff& lhs, const AutoDiff& rhs);
    friend AutoDiff operator-(const AutoDiff& lhs, const AutoDiff& rhs);
    friend AutoDiff operator*(const AutoDiff& lhs, const AutoDiff& rhs);
    friend AutoDiff operator/(const AutoDiff& lhs, const AutoDiff& rhs);

    friend AutoDiff sin(const AutoDiff& x);
    friend AutoDiff cos(const AutoDiff& x);
    friend AutoDiff exp(const AutoDiff& x);
    friend AutoDiff log(const AutoDiff& x);
    friend AutoDiff pow(const AutoDiff& base, double exponent);
    
    friend AutoDiff sinh(const AutoDiff& x);
    friend AutoDiff cosh(const AutoDiff& x);

};

template<typename... Vars>
AutoDiff AutoDiff::derive(const AutoDiff& first_var, const Vars&... rest_vars) const {
    return this->derive(first_var, 1).derive(rest_vars...);
}

inline AutoDiff AutoDiff::derive() const {
    return *this;
}

template<typename... Args>
AutoDiff AutoDiff::derive(const AutoDiff& var, int order, const Args&... rest) const {
    static_assert(sizeof...(rest) % 2 == 0, "Arguments to derive must be (variable, order) pairs.");

    if (order < 0) {
        throw std::invalid_argument("Derivative order cannot be negative.");
    }

    AutoDiff current_derivative = *this;
    for (int i = 0; i < order; i++)
        current_derivative = current_derivative.derive(var);
    return current_derivative.derive(rest...);
}
