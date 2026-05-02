/*
 * Copyright (C) Rida Bazzi, 2019
 *
 * Do not share this file with anyone
 */
#ifndef __PARSER_H__
#define __PARSER_H__

#include <string>
#include "lexer.h"
#include <unordered_set>

class Parser {
  public:
    void ConsumeAllInput();
    void parse_program();

  private:
    LexicalAnalyzer lexer;
    void syntax_error();
    Token expect(TokenType expected_type);
    bool task2;
    bool task3;
    bool task4;
    bool task5;
    struct Terms;
    struct Primary {
      int type;
      int index;
      struct Parser::Terms* expr;
    };
    struct Monomial {
      Primary* primary;
      int exponent;
    };
    struct Term {
      int coefficient;
      std::vector<Monomial*> monomials;
    };
    struct Terms {
      Term* term;
      int op;
      Terms* next;
    };
    struct Poly {
      std::string name;
      std::vector<std::string> params;
      Terms* body;
      int line_no;
    };
    struct Poly_Eval;
    struct Stmt {
      int type;
      int var;
      int lhs;
      Poly_Eval* poly;
      Stmt* next;
      int line_no;
    };
    struct Arg {
      int type;
      int index;
      int value;
      Poly_Eval* eval;
    };
    struct Poly_Eval {
      int index;
      std::vector<Arg> args;
    };
    std::vector<Poly> polynomials;
    std::vector<Token> tasks;
    std::vector<Token> nums;
    std::vector<Token> inputs;
    int inputIndex;
    std::vector<int> errors1;
    std::vector<int> errors2;
    std::vector<int> errors3;
    std::vector<int> errors4;
    std::vector<int> warnings1;
    std::vector<int> warnings2;
    Stmt * executeStmts;
    void print_errors1();
    void print_errors2();
    void print_errors3();
    void print_errors4();
    void get_poly_vars(Poly_Eval * poly, std::unordered_set<int>& current);
    void find_useless_assigns(Stmt * stmt);
    void print_warnings1();
    void print_warnings2();
    void parse_tasks_section();
    void parse_poly_section();
    void parse_execute_section();
    void parse_inputs_section();
    std::vector<Token> parse_num_list();
    void parse_poly_decl_list();
    Stmt * parse_statement_list();
    Poly parse_poly_decl();
    Poly parse_poly_header();
    Terms * parse_poly_body(std::vector<std::string>& params);
    Token parse_poly_name();
    std::vector<std::string> parse_id_list();
    Terms * parse_term_list(std::vector<std::string>& params);
    Term * parse_term(std::vector<std::string>& params);
    int parse_add_operator();
    std::vector<Monomial*> parse_monomial_list(std::vector<std::string>& params);
    int parse_coefficient();
    Monomial * parse_monomial(std::vector<std::string>& params);
    Primary * parse_primary(std::vector<std::string>& params);
    int parse_exponent();
    Stmt * parse_statement();
    Stmt * parse_input_statement();
    Stmt * parse_output_statement();
    Stmt * parse_assign_statement();
    Poly_Eval * parse_poly_evaluation();
    std::vector<Arg> parse_argument_list();
    Arg parse_argument();
    int eval_poly(Poly_Eval * poly_eval);
    int eval_term_list(Terms * terms, std::vector<int>& args);
    int eval_term(Term * term, std::vector<int>& args);
    int eval_monomial(Monomial * monomial, std::vector<int>& args);
    void execute_program(Stmt * start);
    int degree_term_list(Terms * terms);
    int degree_term(Term * term);
    int degree_monomial(Monomial * monomial);
    int degree_primary(Primary * primary);
    int degree_monomials(std::vector<Monomial*>& monomials);
};

#endif

