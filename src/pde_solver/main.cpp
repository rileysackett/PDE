#define _USE_MATH_DEFINES
#include <iostream>
#include <string>
#include <cmath>
#include <emscripten/emscripten.h>
#include "CrankNicolson1D.h"
#include "../linalg/exprtk.hpp"

using namespace std;

extern "C" {
    EMSCRIPTEN_KEEPALIVE
    int run_simulation(double alpha, double L, double T, int Nx, int Nt, 
                       const char* ic_cstr, const char* bc_left_cstr, const char* bc_right_cstr) {
        
        // 1. Convert C-strings from JavaScript into standard C++ strings
        string ic_str(ic_cstr);
        string bc_left_str(bc_left_cstr);
        string bc_right_str(bc_right_cstr);

        // 2. ExprTk Parsers
        double x_var, t_var;
        
        // Sets up table for 'x' (Spatial condition)
        exprtk::symbol_table<double> sym_table_x;
        sym_table_x.add_variable("x", x_var);
        sym_table_x.add_constants(); 

        // Sets up a table for 't' (Time conditions at boundaries)
        exprtk::symbol_table<double> sym_table_t;
        sym_table_t.add_variable("t", t_var);
        sym_table_t.add_constants();

        // Links the tables to expressions
        exprtk::expression<double> expr_ic, expr_bc_left, expr_bc_right;
        expr_ic.register_symbol_table(sym_table_x);
        expr_bc_left.register_symbol_table(sym_table_t);
        expr_bc_right.register_symbol_table(sym_table_t);

        // Compiles the strings into executable math
        exprtk::parser<double> parser;
        if (!parser.compile(ic_str, expr_ic) || 
            !parser.compile(bc_left_str, expr_bc_left) || 
            !parser.compile(bc_right_str, expr_bc_right)) {
            return 0;
        }

        // 3. Wrap in Lambda Functions
        // Passes in an 'x' or 't', then ExprTk variable is updated, and return the evaluated answer
        auto ic_func       = [&](double x) { x_var = x; return expr_ic.value(); };
        auto bc_left_func  = [&](double t) { t_var = t; return expr_bc_left.value(); };
        auto bc_right_func = [&](double t) { t_var = t; return expr_bc_right.value(); };

        // 4. Run solver
        CrankNicolson1D solver(alpha, L, T, Nx, Nt, ic_func, bc_left_func, bc_right_func);
        
        // File saved inside the browser's temporary vfs
        solver.solveAndSave("web_results.csv");

        return 1;
    }

}