#pragma once
#include <functional>
#include <iostream>

class AutoDiff {
public:
    using EvalFunc = std::function<double(double)>;
    using GradFunc = std::function<AutoDiff()>;

private:
    EvalFunc _eval;       
    GradFunc _derive_rule; 
    
    bool _is_const;
    double _const_val;

    AutoDiff(EvalFunc eval, GradFunc derive_rule, bool is_const, double val);

public:
    AutoDiff();                        
    AutoDiff(double c);               
    static AutoDiff Var();              
    static AutoDiff Zero();             
    static AutoDiff One();             

    double operator()(double x) const;  
    double val(double x) const;         
    AutoDiff derive() const;           
    AutoDiff derive(int order) const;   
    
    bool is_zero() const;
    bool is_one() const;
    bool is_const() const;
    double get_const_val() const;

    friend AutoDiff operator+(const AutoDiff& lhs, const AutoDiff& rhs);
    friend AutoDiff operator-(const AutoDiff& lhs, const AutoDiff& rhs);
    friend AutoDiff operator*(const AutoDiff& lhs, const AutoDiff& rhs);
    friend AutoDiff operator/(const AutoDiff& lhs, const AutoDiff& rhs);

    friend AutoDiff sin(const AutoDiff& x);
    friend AutoDiff cos(const AutoDiff& x);
    friend AutoDiff exp(const AutoDiff& x);  
    friend AutoDiff log(const AutoDiff& x);  
    friend AutoDiff pow(const AutoDiff& base, double exponent); 
};