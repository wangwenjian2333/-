#ifndef CALCULATOR_H
#define CALCULATOR_H

#ifdef __cplusplus
extern "C" {
#endif

/* V0: evaluate "a+b" where a,b are single digits */
int calc_v0_add(const char *expr);

/* V1: evaluate single-digit addition/subtraction chain, e.g. "1+2-3+4" */
int calc_v1_add_sub(const char *expr);

/* V2: evaluate single-digit multiplication/division chain, e.g. "2*3/2" */
int calc_v2_mul_div(const char *expr);

/* V3: evaluate single-digit expression with operator precedence */
float calc_v3_precedence(const char *expr);

/* V4 helper: parse a (possibly decimal) number from a string.
   Advances *pp past the parsed characters and writes the value to *out.
   Returns 0 on success, -1 on failure. */
int calc_get_operand(const char **pp, double *out);

/* V4: evaluate a full arithmetic expression with decimals and precedence,
   e.g. "1-2.5*4+10.2/5.1" */
double calc_v4_evaluate(const char *expr);

#ifdef __cplusplus
}
#endif

#endif /* CALCULATOR_H */
