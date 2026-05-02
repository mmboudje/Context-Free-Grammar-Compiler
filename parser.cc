/*
 * Copyright (C) Rida Bazzi, 2020
 *
 * Do not share this file with anyone
 *
 * Do not post this file or derivatives of
 * of this file online
 *
 */
#include <iostream>
#include <cstdlib>
#include "parser.h"
#include <algorithm>
#include <unordered_map>
#include <unordered_set>

using namespace std;

// Global variables for symbol table, memory, memory index, and initialized variables
unordered_map<string, int> symbols;
vector<int> memory;
int counter = 0;
unordered_set<string> initialized;

void Parser::syntax_error()
{
    cout << "SYNTAX ERROR !!!!!&%!!\n";
    exit(1);
}

// this function gets a token and checks if it is
// of the expected type. If it is, the token is
// returned, otherwise, synatx_error() is generated
// this function is particularly useful to match
// terminals in a right hand side of a rule.
// Written by Mohsen Zohrevandi
Token Parser::expect(TokenType expected_type)
{
    Token t = lexer.GetToken();
    if (t.token_type != expected_type)
        syntax_error();
    return t;
}

// Parsing

// This function is simply to illustrate the GetToken() function
// you will not need it for your project and you can delete it
// the function also illustrates the use of peek()
void Parser::ConsumeAllInput()
{
    Token token;
    int i = 1;

    token = lexer.peek(i);
    token.Print();
    while (token.token_type != END_OF_FILE)
    {
        i = i + 1;
        token = lexer.peek(i);
        token.Print();
    }

    token = lexer.GetToken();
    token.Print();
    while (token.token_type != END_OF_FILE)
    {
        token = lexer.GetToken();
        token.Print();
    }
}

// Print instances of semantic error code 1
void Parser::print_errors1() {
    if (!errors1.empty()) {
        cout << "Semantic Error Code 1:";
        for (auto e: errors1) {
            cout << " " << e;
        }
        exit(1);
    }
}

// Print instances of semantic error code 2
void Parser::print_errors2() {
    if (!errors2.empty()) {
        cout << "Semantic Error Code 2:";
        for (auto e: errors2) {
            cout << " " << e;
        }
        exit(1);
    }
}

// Print instances of semantic error code 3
void Parser::print_errors3() {
    if (!errors3.empty()) {
        cout << "Semantic Error Code 3:";
        for (auto e: errors3) {
            cout << " " << e;
        }
        exit(1);
    }
}

// Print instances of semantic error code 4
void Parser::print_errors4() {
    if (!errors4.empty()) {
        std::sort(errors4.begin(), errors4.end());
        cout << "Semantic Error Code 4:";
        for (auto e: errors4) {
            cout << " " << e;
        }
        exit(1);
    }
}

// Collect a polynomial evaluation's variables into the current set of live variables
void Parser::get_poly_vars(Parser::Poly_Eval * poly, unordered_set<int>& current) {
    for (auto& arg : poly->args) {
        // If the argument's a variable, get that variable
        if (arg.type == 0) {
            current.insert(arg.index);
        }
        // If it's a polynomial evaluation, get its variables
        else if (arg.type == 2) {
            get_poly_vars(arg.eval, current);
        }
    }
}

// Find useless assigns for task 4
void Parser::find_useless_assigns(Stmt* stmt) {
    // Represent the linked list as a vector and initialize the variables set
    vector<Stmt*> stmts;
    for (Stmt* s = stmt; s != nullptr; s = s->next) {
        stmts.push_back(s);
    }
    unordered_set<int> live;
    // Iterate backwards through the statements
    for (int i = stmts.size() - 1; i >= 0; i--) {
        Stmt* s = stmts[i];
        // If it's an output statement, add its variable
        if (s->type == OUTPUT) {
            live.insert(s->var);
        }
        // If it's an input statement, delete its variable
        else if (s->type == INPUT) {
            live.erase(s->var);
        }
        // If it's an assign statement and its variable isn't live, it's useless
        else if (s->type == 8) {
            int x = s->lhs;
            if (live.find(x) == live.end()) {
                warnings2.push_back(s->line_no);
            }
            // Delete the variable and get the evaluation's variables
            live.erase(x);
            get_poly_vars(s->poly, live);
        }
    }
}

// Print warnings for task 3
void Parser::print_warnings1() {
    if (!warnings1.empty()) {
        cout << "Warning Code 1:";
        for (auto w: warnings1) {
            cout << " " << w;
        }
        cout << endl;
    }
}

// Print warnings for task 4
void Parser::print_warnings2() {
    if (!warnings2.empty()) {
        std::sort(warnings2.begin(), warnings2.end());
        cout << "Warning Code 2:";
        for (auto w: warnings2) {
            cout << " " << w;
        }
        cout << endl;
    }
}

// Look up a variable's location in memory
int lookup(std::string var) {
    if (symbols.count(var) == 0) {
        symbols[var] = counter++;
        memory.push_back(0);
    }
    return symbols[var];
}

void Parser::parse_program() {
    parse_tasks_section();
    parse_poly_section();
    parse_execute_section();
    parse_inputs_section();
    expect(END_OF_FILE);
    print_errors1();
    print_errors2();
    print_errors3();
    print_errors4();
    if (task2) {
        execute_program(executeStmts);
    }
    if (task3) {
        print_warnings1();
    }
    if (task4) {
        find_useless_assigns(executeStmts);
        print_warnings2();
    }
    if (task5) {
        // Print degrees for task 5
        for (auto& p: polynomials) {
            int degree = degree_term_list(p.body);
            cout << p.name << ": " << degree << endl;
        }
    }
}

void Parser::parse_tasks_section() {
    expect(TASKS);
    tasks = parse_num_list();
    for (auto t: tasks) {
        if (t.lexeme == "2") {
            task2 = true;
        }
        else if (t.lexeme == "3") {
            task3 = true;
        }
        else if (t.lexeme == "4") {
            task4 = true;
        }
        else if (t.lexeme == "5") {
            task5 = true;
        }
    }
}

void Parser::parse_poly_section() {
    expect(POLY);
    parse_poly_decl_list();
}

void Parser::parse_execute_section() {
    expect(EXECUTE);
    executeStmts = parse_statement_list();
}

void Parser::parse_inputs_section() {
    expect(INPUTS);
    nums.clear();
    inputs = parse_num_list();
}

vector<Token> Parser::parse_num_list() {
    Token num = expect(NUM);
    nums.push_back(num);
    Token t = lexer.peek(1);
    if (t.token_type == NUM) {
        parse_num_list();
    }
    return nums;
}

void Parser::parse_poly_decl_list() {
    while (true) {
        Poly dec = parse_poly_decl();
        // Check for duplicate declarations
        bool duplicate = false;
        for (auto p: polynomials) {
            if (p.name == dec.name) {
                errors1.push_back(dec.line_no);
                duplicate = true;
                break;
            }
        }
        if (!duplicate) {
            polynomials.push_back(dec);
        }
        Token t = lexer.peek(1);
        if (t.token_type != ID) {
            break;
        } 
    }
}

Parser::Poly Parser::parse_poly_decl() {
    Poly poly;
    poly = parse_poly_header();
    expect(EQUAL);
    poly.body = parse_poly_body(poly.params);
    expect(SEMICOLON);
    return poly;
}

Parser::Poly Parser::parse_poly_header() {
    Poly poly;
    Token name = parse_poly_name();
    poly.name = name.lexeme;
    poly.line_no = name.line_no;
    Token t = lexer.peek(1);
    if (t.token_type == LPAREN) {   
        expect(LPAREN);
        poly.params = parse_id_list();
        expect(RPAREN);
    }
    else {
        poly.params.push_back("x");
    }
    return poly;
}

Token Parser::parse_poly_name() {
    Token t = expect(ID);
    return t;
}

vector<string> Parser::parse_id_list() {
    vector<string> ids;
    Token add = expect(ID);
    ids.push_back(add.lexeme);
    Token t = lexer.peek(1);
    while (t.token_type == COMMA) {
        expect(COMMA);
        add = expect(ID);
        ids.push_back(add.lexeme);
        t = lexer.peek(1);
    }
    return ids;
}

Parser::Terms * Parser::parse_poly_body(vector<string>& params) {
    Terms * body = parse_term_list(params);
    return body;
}

Parser::Terms * Parser::parse_term_list(vector<string>& params) {
    Terms * terms = new Terms;
    terms->term = parse_term(params);
    Token t = lexer.peek(1);
    if (t.token_type == PLUS || t.token_type == MINUS) {
        terms->op = parse_add_operator();
        terms->next = parse_term_list(params);
    }
    else {
        terms->op = -1;
        terms->next = NULL;
    }
    return terms;
}

Parser::Term * Parser::parse_term(vector<string>& params) {
    Term * term = new Term;
    Token t = lexer.peek(1);
    if (t.token_type == ID || t.token_type == LPAREN) {
        term->coefficient = 1;
        term->monomials = parse_monomial_list(params);
    }
    else if (t.token_type == NUM) {
        term->coefficient = parse_coefficient();
        Token t = lexer.peek(1);
        if (t.token_type == ID || t.token_type == LPAREN) {
            term->monomials = parse_monomial_list(params);
        }
        else {
            term->monomials.clear();
        }
    }
    else {
        syntax_error();
    }
    return term;
}

int Parser::parse_add_operator() {
    int opr;
    Token t = lexer.peek(1);
    if (t.token_type == PLUS) {
        expect(PLUS);
        opr = PLUS;
    }
    else if (t.token_type == MINUS) {
        expect(MINUS);
        opr = MINUS;
    }
    else {
        syntax_error();
    }
    return opr;
}

vector<Parser::Monomial*> Parser::parse_monomial_list(vector<string>& params) {
    vector<Monomial*> monomials;
    monomials.push_back(parse_monomial(params));
    Token t = lexer.peek(1);
    while (t.token_type == ID || t.token_type == LPAREN) {
        monomials.push_back(parse_monomial(params));
        t = lexer.peek(1);
    }
    return monomials;
}

int Parser::parse_coefficient() {
    Token t = expect(NUM);
    return atoi(t.lexeme.c_str());
}

Parser::Monomial * Parser::parse_monomial(vector<string>& params) {
    Monomial * mono = new Monomial;
    mono->primary = parse_primary(params);
    mono->exponent = 1;
    Token t = lexer.peek(1);
    if (t.token_type == POWER) {
        mono->exponent = parse_exponent();
    }
    return mono;
}

Parser::Primary * Parser::parse_primary(vector<string>& params) {
    Primary * pr = new Primary;
    Token t = lexer.peek(1);
    // If it's an ID, check if it's in the parameters of its monomial
    if (t.token_type == ID) {
        Token id = expect(ID);
        int var = -1;
        for (int i = 0; i < params.size(); i++) {
            if (params[i] == id.lexeme) {
                var = i;
                break;
            }
        }
        if (var == -1) {
            errors2.push_back(id.line_no);
        }
        pr->type = 0;
        pr->index = var;
        pr->expr = nullptr;
    }
    else if (t.token_type == LPAREN) {
        expect(LPAREN);
        pr->type = 1;
        pr->expr = parse_term_list(params);
        expect(RPAREN);
    }
    else {
        syntax_error();
    }
    return pr;
}

int Parser::parse_exponent() {
    expect(POWER);
    Token e = expect(NUM);
    return atoi(e.lexeme.c_str());
}

Parser::Stmt * Parser::parse_statement_list() {
    Stmt * stmt = parse_statement();
    Stmt * current = stmt;
    Token t = lexer.peek(1);
    while (t.token_type == INPUT || t.token_type == OUTPUT || t.token_type == ID) {
        current->next = parse_statement();
        current = current->next;
        t = lexer.peek(1);
    }
    return stmt;
}

Parser::Stmt * Parser::parse_statement() {
    Token t = lexer.peek(1);
    if (t.token_type == INPUT) {
        return parse_input_statement();
    }
    else if (t.token_type == OUTPUT) {
        return parse_output_statement();
    }
    else if (t.token_type == ID) {
        return parse_assign_statement();
    }
    else {
        syntax_error();
    }
}

Parser::Stmt * Parser::parse_input_statement() {
    Stmt * st = new Stmt;
    expect(INPUT);
    Token t = expect(ID);
    // Keep track of the initialization
    initialized.insert(t.lexeme);
    expect(SEMICOLON);
    int loc = lookup(t.lexeme);
    st->type = INPUT;
    st->var = loc;
    st->lhs = -1;
    st->poly = nullptr;
    st->next = nullptr;
    st->line_no = t.line_no;
    return st;
}

Parser::Stmt * Parser::parse_output_statement() {
    Stmt * st = new Stmt;
    expect(OUTPUT);
    Token t = expect(ID);
    expect(SEMICOLON);
    int loc = lookup(t.lexeme);
    st->type = OUTPUT;
    st->var = loc;
    st->lhs = -1;
    st->poly = nullptr;
    st->next = nullptr;
    st->line_no = t.line_no;
    return st;
}

Parser::Stmt * Parser::parse_assign_statement() {
    Stmt * st = new Stmt;
    Token t = expect(ID);
    expect(EQUAL);
    Poly_Eval * poly = parse_poly_evaluation();
    expect(SEMICOLON);
    int loc = lookup(t.lexeme);
    st->type = 8;
    st->var = -1;
    st->lhs = loc;
    st->poly = poly;
    st->next = nullptr;
    st->line_no = t.line_no;
    // Keep track of the initialization
    initialized.insert(t.lexeme);
    return st;
}

Parser::Poly_Eval * Parser::parse_poly_evaluation() {
    Poly_Eval * eval = new Poly_Eval;
    Token name = parse_poly_name();
    // Check if the polynomial has been declared first
    int index = -1;
    for (int i = 0; i < polynomials.size(); i++) {
        if (polynomials[i].name == name.lexeme) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        errors3.push_back(name.line_no);
    }
    eval->index = index;
    expect(LPAREN);
    vector<Arg> args = parse_argument_list();
    eval->args = args;
    // Check if it has the right number of arguments
    if (index != -1) {
        if (polynomials[index].params.size() != args.size()) {
            errors4.push_back(name.line_no);
        }
    }
    expect(RPAREN);
    return eval;
}

vector<Parser::Arg> Parser::parse_argument_list() {
    vector<Arg> args;
    args.push_back(parse_argument());
    Token t = lexer.peek(1);
    if (t.token_type == COMMA) {
        expect(COMMA);
        vector<Arg> moreArgs = parse_argument_list();
        args.insert(args.end(), moreArgs.begin(), moreArgs.end());
    }
    return args;
}

Parser::Arg Parser::parse_argument() {
    Arg arg;
    arg.eval = nullptr;
    arg.index = -1;
    arg.value = 0;
    Token t = lexer.peek(1);
    Token t2 = lexer.peek(2);
    if (t.token_type == ID && t2.token_type == LPAREN) {
        arg.type = 2;
        arg.eval = parse_poly_evaluation();
    }
    else if (t.token_type == ID) {
        Token id = expect(ID);
        arg.type = 0;
        arg.index = lookup(id.lexeme);
        // Check if the variable has been initialized first
        if (initialized.find(id.lexeme) == initialized.end()) {
            warnings1.push_back(id.line_no);
        }
    }
    else if (t.token_type == NUM) {
        Token num = expect(NUM);
        arg.type = 1;
        arg.value = atoi(num.lexeme.c_str());
    }
    else {
        syntax_error();
    }
    return arg;
}

int Parser::eval_poly(Poly_Eval * poly_eval) {
    // Get the polynomial and initialize a list of arguments
    Poly& poly = polynomials[poly_eval->index];
    vector<int> args;
    for (auto& a : poly_eval->args) {
        // If the argument's a variable, get its value from memory
        if (a.type == 0) {
            args.push_back(memory[a.index]);
        }
        // If the argument's a number, get its value
        else if (a.type == 1) {
            args.push_back(a.value);
        }
        // If the argument's a polynomial evaluation, evaluate it
        else {
            args.push_back(eval_poly(a.eval));
        }
    }
    // Evaluate the polynomial's terms with the arguments
    return eval_term_list(poly.body, args);
}

int Parser::eval_term_list(Terms * terms, vector<int>& args) {
    // Evaluate the first term
    int answer = eval_term(terms->term, args);
    // If there's more terms, add or subtract them according to the operator
    if (terms->next != nullptr) {
        if (terms->op == PLUS) {
            answer += eval_term_list(terms->next, args);
        }
        else {
            answer -= eval_term_list(terms->next, args);
        }
    }
    return answer;
}

int Parser::eval_term(Term * term, vector<int>& args) {
    // Multiply the term's coefficient by its monomials
    int answer = term->coefficient;
    for (auto m : term->monomials) {
        answer *= eval_monomial(m, args);
    }
    return answer;
}

int Parser::eval_monomial(Monomial * monomial, vector<int>& args) {
    int start;
    // If the primary is a variable, get its value from the arguments
    if (monomial->primary->type == 0) {
        start = args[monomial->primary->index];
    } 
    // Otherwise, evaluate the primary's terms
    else {
        start = eval_term_list(monomial->primary->expr, args);
    }
    // Raise the primary to the power of the monomial's exponent
    int answer = 1;
    for (int i = 0; i < monomial->exponent; i++) {
        answer *= start;
    }
    return answer;
}

void Parser::execute_program(Stmt * start) {
    // Start from the first statement
    Stmt * stmt = start;
    while (stmt != nullptr) {
        // If it's an input statement, get the next input
        if (stmt->type == INPUT) {
            memory[stmt->var] = stoi(inputs[inputIndex++].lexeme);
        }
        // If it's an output statement, print the variable's value
        else if (stmt->type == OUTPUT) {
            cout << memory[stmt->var] << endl;
        }
        // If it's an assign statement, evaluate the polynomial and assign it to the variable
        else {
            int val = eval_poly(stmt->poly);
            memory[stmt->lhs] = val;
        }
        // Go to the next statement
        stmt = stmt->next;
    }
}

int Parser::degree_term_list(Terms * terms) {
    // The term with the highest degree decides a term list's degree
    int degree = degree_term(terms->term);
    if (terms->next != nullptr) {
        int moreDegrees = degree_term_list(terms->next);
        return max(degree, moreDegrees);
    }
    return degree;
}

int Parser::degree_term(Term * term) {
    // If a term is a coefficient, its degree is 0. Otherwise, it's the degree of its monomials
    if (term->monomials.empty()) {
        return 0;
    }
    return degree_monomials(term->monomials);
}

int Parser::degree_monomials(vector<Monomial*>& monomials) {
    // A monomial list's degree is the sum of its monomials' degrees
    int degree = 0;
    for (auto m : monomials) {
        degree += degree_monomial(m);
    }
    return degree;
}

int Parser::degree_monomial(Monomial * monomial) {
    // A monomial's degree is the degree of its primary times its exponent
    int degree = degree_primary(monomial->primary);
    return degree * monomial->exponent;
}

int Parser::degree_primary(Primary * primary) {
    // If the primary is an ID, its degree is 1. Otherwise, it's the degree of its terms
    if (primary->type == 0) {
        return 1;
    }
    else {
        return degree_term_list(primary->expr);
    }
}

int main()
{
    // note: the parser class has a lexer object instantiated in it. You should not be declaring
    // a separate lexer object. You can access the lexer object in the parser functions as shown in the
    // example method Parser::ConsumeAllInput
    // If you declare another lexer object, lexical analysis will not work correctly
    Parser parser;

    parser.parse_program();
}
